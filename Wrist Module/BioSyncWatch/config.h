#ifndef CONFIG_H
#define CONFIG_H

// OLED
#define OLED_SDA 8
#define OLED_SCL 9

// GPS
#define GPS_RX 18
#define GPS_TX 19

// Buzzer
#define BUZZER_PIN 20

// Vibration Motor
#define MOTOR_PIN 21

// Battery Monitoring pin
#define WATCH_BATTERY_PIN 5

// UUIDs for BLE Client

#define SERVICE_UUID \
"12345678-1234-1234-1234-1234567890ab"

#define CHARACTERISTIC_UUID \
"abcdefab-1234-5678-1234-abcdefabcdef"

// UUIDs for BLE Server
#define PHONE_SERVICE_UUID \
"98765432-1111-2222-3333-444455556666"

#define PHONE_CHARACTERISTIC_UUID \
"98765432-7777-8888-9999-000011112222"

// OLED

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define FALL_ACCEL_THRESHOLD 2.5f
#define FALL_STILLNESS_TIME 5000

#endif