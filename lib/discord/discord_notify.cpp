#include "discord_notify.h"
#include "config.h"
#include <WiFi.h>
#include <HTTPClient.h> // Bắt buộc phải có để gọi API Discord

// Hàm core xử lý việc gửi POST request
void sendToDiscord(const char* webhook, String message) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(webhook);
        http.addHeader("Content-Type", "application/json");

        // Format lại nội dung theo chuẩn JSON của Discord
        String payload = "{\"content\": \"" + message + "\"}";

        int httpResponseCode = http.POST(payload);
        
        if (httpResponseCode > 0) {
            Serial.printf("Discord gửi thành công: Code %d\n", httpResponseCode);
        } else {
            Serial.printf("Discord gửi thất bại: %s\n", http.errorToString(httpResponseCode).c_str());
        }
        http.end();
    }
}

void sendSystemOnline() {
    String message = "🚀 **Hệ thống giám sát ESP32 đã sẵn sàng!**\\n";
    message += "📍 IP: " + WiFi.localIP().toString();
    sendToDiscord(WEBHOOK_SYS, message);
}

void sendSensorLog(float t, float h) {
    String message = "📊 **Log Cảm biến:** Nhiệt độ: " + String(t) + "°C, Độ ẩm: " + String(h) + "%";
    sendToDiscord(WEBHOOK_LOG, message);
}

void checkCriticalAlert(float temp) {
    if (temp > 45.0) {
        String message = "🔥 **CẢNH BÁO:** Nhiệt độ vượt mức an toàn! Hiện tại: " + String(temp) + "°C";
        sendToDiscord(WEBHOOK_CRI, message);
    }
}