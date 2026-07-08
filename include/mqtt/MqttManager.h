#pragma once

#include <Arduino.h>

namespace mqtt_manager
{
    using MessageCallback = void (*)(char *, byte *, unsigned int);

    // 设置服务段信息，并回调
    void begin(MessageCallback callback);
    // 连接MQTT
    bool connect();
    // 保证能够一直保持连接态
    void ensureConnected();
    // 类似main中的loop，确保必须要保持快速循环的内容保持循环。
    void loop();

    // 判断mqtt是否保持着连接态
    bool isConnected();
    // 发布函数
    bool publish(const String &topic, const String &payload);
}