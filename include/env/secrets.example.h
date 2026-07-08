#pragma once

#include <cstdint>

namespace secrets
{
    // wifi配置
    static constexpr const char *WIFI_SSID = "your_wifi_ssid";
    static constexpr const char *WIFI_PASSWORD = "your_wifi_password";

    // MQTT配置
    static constexpr const char *MQTT_HOST = "192.168.137.1";
    static constexpr uint16_t MQTT_PORT = 1883;

    // 设备信息
    static constexpr const char *DEVICE_CODE = "esp32-d9a0";
    static constexpr const char *FIRMWARE_VERSION = "0.1.0";

    // SoftAP配置
    static constexpr const char *AP_SSID = "WifiManager-ESP32";
    static constexpr const char *AP_PASSWORD = "your_wifi_password";
}