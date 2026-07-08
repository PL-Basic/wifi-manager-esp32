#pragma once

namespace app_config
{
    //波特率
    constexpr unsigned long SERIAL_BAUD = 9600;
    // WIFI连接的时间戳
    static constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 20000;
    // 状态信息发布时间戳
    static constexpr unsigned long STATUS_PUBLISH_INTERVAL_MS = 5000;

    // MQTT 话题的拼接部分
    //话题头部
    constexpr const char *TOPIC_PREFIX =  "wifi/device/";
    //需要执行的下派任务部分
    constexpr const char *STATUS_EVENT_SUFFIX = "/event/status";
    //上传的信息部分
    constexpr const char *COMMAND_SUFFIX = "/cmd/";
}