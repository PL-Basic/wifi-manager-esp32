#pragma once

#include <Arduino.h>

namespace command_handler
{
    // MQTT信息回调，处理MQTT发送消息
    void handleMessage(char *topic, byte *payload, unsigned int length);
}