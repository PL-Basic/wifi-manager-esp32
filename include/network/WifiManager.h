#pragma once

#include <Arduino.h>
#include <WiFi.h>

namespace wifi_manager
{
    //wifi的启动配置
    void begin();
    // 保证一直处于连接状态
    void ensureConnected();

    // 让ESP32连接上WiFi
    bool connectStation();
    // ESP32的SoftAP的启动
    bool startSoftAP();
    // 启用基础NAT
    bool enableNapt();

    // 判断wifi的连接情况
    bool isStationConnected();
    // 获取esp32的局域网ip
    String stationIp();
    // 获取esp32AP模式下的局域网ip
    String softApIp();
    // 获取当前连接的客户端量
    int currentClients();

    // 转换WIFI的状态为可读的文本
    const char *statusName(wl_status_t status);
}