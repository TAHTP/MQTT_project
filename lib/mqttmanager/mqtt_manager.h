#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

// 1. Khởi tạo (Cài đặt server, port)
void mqtt_setup();

// 2. Duy trì kết nối (Kiểm tra và kết nối lại nếu rớt mạng)
void mqtt_loop();

// 3. Gửi dữ liệu nhiệt độ
void mqtt_publish_temp(float temp);

// 4. Gửi dữ liệu độ ẩm
void mqtt_publish_humi(float humi);
#endif