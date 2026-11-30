#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <TelegramCertificate.h>
#include <NewPing.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Konfigurasi Telegram Bot
#define BOTtoken "YOUR_TELEGRAM_BOT_TOKEN"
#define CHAT_ID  "YOUR_TELEGRAM_CHAT_ID"

X509List cert(TELEGRAM_CERTIFICATE_ROOT);
WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

// Konfigurasi sensor HC-SR04
#define TRIGGER_PIN  5 // Pin D1 pada NodeMCU
#define ECHO_PIN     4 // Pin D2 pada NodeMCU
#define MAX_DISTANCE 200 // Jarak maksimum yang diukur (dalam cm)

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

void setup() {
  Serial.begin(115200);

  // Koneksi ke WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi terhubung");

  // Konfigurasi waktu
  configTime(0, 0, "pool.ntp.org");
  client.setTrustAnchors(&cert);
}

void loop() {
  delay(50);  // Tunggu 50ms antara pengukuran

  unsigned int distance = sonar.ping_cm();

  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= 150) {
    String message = "Terdeteksi halangan pada jarak " + String(distance) + " cm!";
    bot.sendMessage(CHAT_ID, message, "");
    Serial.println("Notifikasi terkirim ke Telegram");
    delay(1000);  // Tunggu 1 detik sebelum mendeteksi lagi
  }
}
