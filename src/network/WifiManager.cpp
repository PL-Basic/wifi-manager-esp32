extern "C"
{
#include "lwip/opt.h"
#include "lwip/lwip_napt.h"
}

#include "network/WifiManager.h"
#include "config/AppConfig.h"
#include "env/secrets.h"

namespace wifi_manager
{
    //wifi的启动配置
    void begin()
    {
        // ESP32启用的连接模式
        WiFi.mode(WIFI_AP_STA);
        // 关闭周期性休眠，确保WIFI的稳定性降低延时（功耗会增加）
        WiFi.setSleep(false);

        startSoftAP();

        // 获取WiFi连接情况,尝试启动NAT
        if (connectStation())
        {
            enableNapt();
        }
    }

    //保证一直处于连接状态
    void ensureConnected()
    {
        // 判断WiFi的连接状态，如果WiFi没有连接成功，那么进行WiFi连接
        if (!isStationConnected()) {
            connectStation();
        }
    }

    // ESP32的SoftAP的启动
    bool startSoftAP()
    {
        // 打印出启动后所使用的SSID
        Serial.print("Starting SoftAP: ");
        Serial.print(secrets::AP_SSID);

        // 以该AP配置启动AP
        bool flag = WiFi.softAP(secrets::AP_SSID, secrets::AP_PASSWORD);

        // 如果启动失败
        if (!flag)
        {
            Serial.println("SoftAP start failed");
            return false;
        }

        // 打印出ESP32启动AP的IP地址
        Serial.println("SoftAP started");
        Serial.print("SoftAP IP: ");
        Serial.println(WiFi.softAPIP());

        return true;
    }

    // 让ESP32连接上WiFi
    bool connectStation()
    {
        // 连接WiFi的SSID的提示
        Serial.print("Connecting to WiFi: ");
        Serial.println(secrets::WIFI_SSID);

        // ESP32连接上的WIFI的具体步骤，填入WIFI的ssid和password。WIFI连接的初始化
        WiFi.begin(secrets::WIFI_SSID, secrets::WIFI_PASSWORD);

        // 获取当前时间作为开始时间
        unsigned long startAt = millis();

        // 循环判断WIFI的连接状态，如果WIFI没连接上也就是状态不是：WL_CONNECTED，那么就继续循环。
        // 后一个判断的作用是，确保没连上不会一直卡在这一步等待
        while (WiFi.status() != WL_CONNECTED &&
               millis() - startAt < app_config::WIFI_CONNECT_TIMEOUT_MS)
        {
            delay(500);
            Serial.print(".");
        }

        // 打印出当前的WIFI状态
        Serial.println(statusName(WiFi.status()));

        // 判断WIFI当前的状态，如果不是WIFI已经连接那么返回错误状态
        if (WiFi.status() != WL_CONNECTED)
        {
            Serial.print("WiFi connect failed, status=");
            Serial.println(statusName(WiFi.status()));
            return false;
        }

        // 返回连接后的状态以及局域网IP
        Serial.println("WIFI connected");
        Serial.print("ESP32 IP:");
        Serial.println(WiFi.localIP());

        return true;
    }

    // 启用基础NAT
    bool enableNapt()
    {
    #if IP_NAPT
        ip_napt_enable((uint32_t)WiFi.softAPIP(), 1);
        Serial.println("NAPT enableed");
        return true;
    #else
        Serial.println("NAPT is not enabled in this framework");
        return false;
    #endif
    }

    //判断wifi的连接情况
    bool isStationConnected()
    {
        return WiFi.status() == WL_CONNECTED;
    }

    //获取esp32的局域网ip
    String stationIp()
    {
        return WiFi.localIP().toString();
    }

    //获取esp32AP模式下的局域网ip
    String softApIp()
    {
        return WiFi.softAPIP().toString();
    }

    //获取当前连接的客户端量
    int currentClients()
    {
        return WiFi.softAPgetStationNum();
    }

    // 转换WIFI的状态为可读的文本
    const char *statusName(wl_status_t status)
    {
        switch (status)
        {
        // WIFI连接正常
        case WL_CONNECTED:
            return "CONNECTED";
        // WIFI连接中没查询到SSID/频度不对
        case WL_NO_SSID_AVAIL:
            return "NO_SSID_AVAILABLE";
        // WIFI连接失败，导致WIFI连接失败的各种问题：密码错误等等
        case WL_CONNECT_FAILED:
            return "CONNECT_FAILED";
        // WIFI连接丢失，可能是连接不稳定以及热点断开等因素
        case WL_CONNECTION_LOST:
            return "CONNECTION_LOST";
        // WIFI已经断开连接
        case WL_DISCONNECTED:
            return "DISCONNECTED";

        // 不属于以上的任何一种情况：未知因素
        default:
            return "UNKNOWN";
        }
    }
}