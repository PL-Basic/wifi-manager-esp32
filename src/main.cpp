#include <Arduino.h>

#include "config/AppConfig.h"
#include "network/WifiManager.h"
#include "mqtt/MqttManager.h"
#include "status/StatusReporter.h"
#include "commands/CommandHandler.h"

//在启动之后执行一次
void setup()
{
    Serial.begin(app_config::SERIAL_BAUD);
    delay(1000);

    wifi_manager::begin();

    mqtt_manager::begin(command_handler::handleMessage);

    if (mqtt_manager::connect())
    {
        status_reporter::publishNow();
    }
}

//在执行完setup后一直执行
void loop()
{
    wifi_manager::ensureConnected();

    mqtt_manager::ensureConnected();
    mqtt_manager::loop();

    status_reporter::publishIfDue();
}






