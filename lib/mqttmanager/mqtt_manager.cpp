#include <WiFi.h>
#include <PubSubClient.h>
#include "mqtt_manager.h"
#include "config.h" // Chứa IP, SSID...
#include "discord_notify.h"

// Đưa 2 dòng này từ config.h sang đây
static WiFiClient espClient; 
static PubSubClient client(espClient);

void mqtt_setup() {
    client.setServer(MQTT_SERVER, MQTT_PORT);
    // Ở đây bạn có thể thêm hàm callback nếu muốn nhận lệnh từ Discord
}

void mqtt_reconnect() {
    // Vòng lặp cho đến khi kết nối được
    while (!client.connected()) {
        Serial.print("Đang kết nối MQTT...");
        // Tạo ID ngẫu nhiên cho ESP32
        String clientId = "ESP32S3-Client-" + String(random(0xffff), HEX);
        
        if (client.connect(clientId.c_str())) {
            Serial.println("Đã kết nối MQTT!");
        } else {
            Serial.print("Lỗi, rc=");
            Serial.print(client.state());
            Serial.println(" Thử lại sau 5 giây...");
            delay(5000);
        }
    }
}

void mqtt_loop() {
    if (!client.connected()) {
        mqtt_reconnect();
    }
    client.loop(); // Duy trì "hơi thở" cho MQTT
}

void mqtt_publish_temp(float temp) {
    char buffer[10];
    // Chuyển số float thành chuỗi char để gửi đi
    dtostrf(temp, 1, 2, buffer); 
    client.publish(TOPIC_TEMP, buffer);
}

void mqtt_publish_humi(float humi) {
    char buffer[10];
    dtostrf(humi, 1, 2, buffer);
    client.publish(TOPIC_HUMI, buffer);
}