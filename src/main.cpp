#include <Arduino.h>
#include <WiFi.h>
#include <DHT.h>
#include "config.h"
#include "mqtt_manager.h"
#include "discord_notify.h"

#define DHTPIN 4 
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

void setup_wifi() {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("Đang kết nối WiFi");
    while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
    Serial.println("\nWiFi OK! IP: " + WiFi.localIP().toString());
}

void setup() {
    Serial.begin(115200);
    setup_wifi();
    mqtt_setup();
    dht.begin();
    
    // Báo cáo hệ thống online lên Discord
    sendSystemOnline(); 
}

void loop() {
    mqtt_loop();

    static unsigned long lastUpdate = 0;
    if (millis() - lastUpdate > 5000) { // Đọc mỗi 5 giây
        lastUpdate = millis();

        float t = dht.readTemperature();
        float h = dht.readHumidity();

        if (!isnan(t) && !isnan(h)) {
            // 1. Publish MQTT 
            mqtt_publish_temp(t);
            mqtt_publish_humi(h);

            // 2. Kiểm tra nhiệt độ và bắn cảnh báo Discord nếu > 45 độ
            checkCriticalAlert(t);

            // 3. Log (Lưu ý: Discord có Rate Limit, hạn chế spam webhook mỗi 5s)
            // sendSensorLog(t, h); 

            Serial.printf("T: %.2f - H: %.2f\n", t, h);
        } else {
            Serial.println("Lỗi: Không thể đọc dữ liệu từ cảm biến DHT!");
        }
    }
}