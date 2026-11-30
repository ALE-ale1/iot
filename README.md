# Proyek Sensor Ultrasonik

Repo ini berisi dua sketch Arduino untuk sensor ultrasonik HC-SR04:

- [UltrasonicBuzzer](./UltrasonicBuzzer/UltrasonicBuzzer.ino) — membunyikan buzzer berdasarkan hasil pengukuran jarak.
- [TelegramObstacleAlert](./TelegramObstacleAlert/TelegramObstacleAlert.ino) — mengirim notifikasi Telegram saat ada halangan dalam jarak 150 cm.

## Dokumentasi

Contoh prototipe dan notifikasi Telegram:

![Prototipe sensor ultrasonik dan contoh notifikasi Telegram](./images/prototype-documentation.png)

## Komponen

- Board Arduino yang kompatibel untuk sketch buzzer, atau ESP8266 NodeMCU untuk sketch Telegram
- Sensor ultrasonik HC-SR04
- Buzzer untuk sketch `UltrasonicBuzzer`
- Koneksi Wi-Fi dan bot Telegram untuk sketch `TelegramObstacleAlert`

## Koneksi

### UltrasonicBuzzer

| Komponen | Pin sketch |
| --- | --- |
| Buzzer | 11 |
| Echo HC-SR04 | 2 |
| Trig HC-SR04 | 3 |

Sketch ini memakai `NewPing`. Buzzer dikendalikan saat hasil jarak kurang dari 150 cm.

### TelegramObstacleAlert (ESP8266 NodeMCU)

| HC-SR04 | NodeMCU |
| --- | --- |
| Trig | D1 (GPIO5) |
| Echo | D2 (GPIO4) |

Pastikan pin Echo tidak menerima tegangan 5 V secara langsung: gunakan pembagi tegangan atau level shifter untuk menyesuaikan sinyal ke level 3,3 V ESP8266.

## Persiapan

1. Pasang dukungan board ESP8266 jika akan memakai `TelegramObstacleAlert`.
2. Pasang library `NewPing` untuk kedua sketch dan `UniversalTelegramBot` untuk sketch Telegram. Pastikan juga header `TelegramCertificate.h` tersedia, lalu ikuti dependensi library yang diminta Arduino IDE.
3. Buka sketch yang sesuai di Arduino IDE, pilih board dan port yang benar, lalu unggah.
4. Untuk sketch Telegram, ganti `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, `YOUR_TELEGRAM_BOT_TOKEN`, dan `YOUR_TELEGRAM_CHAT_ID` dengan nilai lokal milik Anda.

Jangan unggah atau commit kredensial Wi-Fi maupun token bot ke GitHub. Jika token pernah terpublikasi, cabut dan buat token baru melalui BotFather.
