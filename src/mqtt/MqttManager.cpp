#include <WiFi.h>
#include <PubSubClient.h>

#include "mqtt/MqttManager.h"
#include "network/WifiManager.h"
#include "config/AppConfig.h"
#include "env/secrets.h"

namespace mqtt_manager
{
    // MQTT 客户端设置
    static WiFiClient wiFiClient;               // 底层TCP通道
    static PubSubClient mqttClient(wiFiClient); // MQTT协议层

    // 订阅命令话题
    static void subscribeCommandTopics()
    {
        //拼接话题底座
        String baseTopic = String(app_config::TOPIC_PREFIX) +
                           secrets::DEVICE_CODE +
                           app_config::COMMAND_SUFFIX;

        // 拼接具体话题,其中的.c_str()的作用是将c++转c
        mqttClient.subscribe((baseTopic + "allow").c_str());
        mqttClient.subscribe((baseTopic + "kick").c_str());
        mqttClient.subscribe((baseTopic + "disconnect-mac").c_str());
        mqttClient.subscribe((baseTopic + "block-traffic").c_str());

        Serial.println("MQTT command topics subscribed");
    }

    // 设置服务段信息，并回调
    void begin(MessageCallback callback)
    {
        // 设置服务段信息，并回调
        mqttClient.setServer(secrets::MQTT_HOST, secrets::MQTT_PORT);
        mqttClient.setCallback(callback);
    }

    // 连接MQTT
    bool connect()
    {
        // 判断是否真的有WiFi连接
        if (!wifi_manager::isStationConnected())
        {
            Serial.println("MQTT skipped: WiFi is not connected");
            return false;
        }

        // 打印所连接MQTT的地址和端口
        Serial.print("Connecting to MQTT: ");
        Serial.print(secrets::MQTT_HOST);
        Serial.print(":");
        Serial.println(secrets::MQTT_PORT);

        String clientId = secrets::DEVICE_CODE;

        // 判断MQTT是否成功连接上
        if (!mqttClient.connect(clientId.c_str()))
        {
            Serial.print("MQTT connect failed,state=");
            Serial.println(mqttClient.state());
            return false;
        }

        // 打印连接成功后开始订阅话题
        Serial.println("MQTT connected");
        subscribeCommandTopics();

        return true;
    }

    //保证能够一直保持连接态
    void ensureConnected()
    {
        // 在WiFi连接的情况下并且，MQTT没连接，则进行MQTT的连接
        if (wifi_manager::isStationConnected() && !mqttClient.connected())
        {
            connect();
        }
    }

    //类似main中的loop，确保必须要保持快速循环的内容保持循环。
    void loop()
    {
        // 接收消息、保持心跳、重发未确认消息
        mqttClient.loop();
    }

    //判断mqtt是否保持着连接态
    bool isConnected()
    {
        return mqttClient.connected();
    }

    //发布函数
    bool publish(const String &topic, const String &payload)
    {
        if (!mqttClient.connected())
        {
            return false;
        }

        return mqttClient.publish(topic.c_str(), payload.c_str());
    }
}