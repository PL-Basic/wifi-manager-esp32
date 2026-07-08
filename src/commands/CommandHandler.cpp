#include "commands/CommandHandler.h"

namespace command_handler
{
    // MQTT信息回调，处理MQTT发送消息
    void handleMessage(char *topic, byte *payload, unsigned int length)
    {
        // 直接打印发送消息的话题
        Serial.print("MQTT message topic: ");
        Serial.println(topic);

        // 打印出该话题发送的消息的内容
        Serial.print("MQTT message payload: ");
        for (unsigned int i = 0; i < length; i++)
        {
            Serial.print((char)payload[i]);
        }

        Serial.println();
    }
} 
