#ifndef CONFIG_H
#define CONFIG_H

// WiFi
#define WIFI_SSID "PTIT_B5"
#define WIFI_PASS ""

// MQTT (Cấu hình Server Public)
#define MQTT_SERVER "broker.hivemq.com" 
#define MQTT_PORT 1883
#define TOPIC_TEMP "sensor/temperature"
#define TOPIC_HUMI "sensor/humidity"
// Discord Webhooks
#define WEBHOOK_SYS "https://discord.com/api/webhooks/1480808670877974612/-8tQ47uPlKRVr8yXooA0oNOzr-ZoauhIYYnNA5x2wuTrcJ5fwl1e0U7SjuUy5kps7cIj"
#define WEBHOOK_LOG "https://discord.com/api/webhooks/1483832581278404808/g6SvOGmOuxgWsop3bbPXS_aIGrMbR_sGNQ10OJmDj891EOIyIvRoj077cmJ3YZJdcqk7"
#define WEBHOOK_CRI "https://discord.com/api/webhooks/1483832696756240445/UDu0Yx_WNelOHp32ISulwLBv1EUrBCODkyyQ7NqUYN4gxq9mjzmdUQDfBmMv_fdsx41d"

#endif