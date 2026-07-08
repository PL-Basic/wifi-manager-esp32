#include <Arduino.h>

#include "status/StatusReporter.h"
#include "network/WifiManager.h"
#include "mqtt/MqttManager.h"
#include "config/AppConfig.h"
#include "env/secrets.h"

namespace status_reporter
{
    // 最后一次发送状态信息的时间戳
    static unsigned long lastStatusPublishAt = 0;

    //组装话题
    static String buildTopic()
    {
        return String(app_config::TOPIC_PREFIX) +
               secrets::DEVICE_CODE +
               app_config::STATUS_EVENT_SUFFIX;
    }

    //组装payload
    static String buildPayload()
    {
        return String("{\"deviceCode\":\"") + secrets::DEVICE_CODE +
               "\",\"ip\":\"" + wifi_manager::stationIp() +
               "\",\"firmwareVersion\":\"" + secrets::FIRMWARE_VERSION +
               "\",\"status\":1,\"currentClients\":" +
               String(wifi_manager::currentClients()) + "}";
    }

    // 设备状态的发布
    void publishNow()
    {
        // 判断WiFi的状态，确认是否能够进行发布任务
        if (!wifi_manager::isStationConnected())
        {
            Serial.println("Status skipped: WiFi is not connected");
            return;
        }

        // 判断MQTT的状态，确认是否能够进行发布任务
        if (!mqtt_manager::isConnected())
        {
            Serial.println("Status skipped: MQTT is not connected");
            return;
        }

        String topic = buildTopic();
        String payload = buildPayload();

        bool flag = mqtt_manager::publish(topic,payload);

        // 判断是否发送成功，如果发送成功那么打印payload，如果发送失败那么打印失败
        if (flag)
        {
            Serial.print("Status published: ");
            Serial.println(payload);
            // 状态发布的最早时间
            lastStatusPublishAt = millis();
        }
        else
        {
            Serial.println("Status publish failed");
        }
    }

    //让发布时间维持在范围内
    void publishIfDue()
    {
        if (millis() - lastStatusPublishAt >= app_config::STATUS_PUBLISH_INTERVAL_MS)
        {
            publishNow();
        }
    }
}