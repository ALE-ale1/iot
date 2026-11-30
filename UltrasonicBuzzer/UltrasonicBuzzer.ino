#include <NewPing.h>

const int pinBuzzer = 11;  // Pin buzzer
const int pinEcho = 2;     // Pin Echo sensor ultrasonik
const int pinTrig = 3;     // Pin Trig sensor ultrasonik
const int jarakMaksimalSensor = 400;  // Jarak maksimal yang dapat diukur oleh sensor (dalam cm)
const int jarakMaksimalBuzzerBerbunyi = 150;  // Jarak maksimal untuk membuat buzzer berbunyi (dalam cm)
int jarak;  // Variabel untuk menyimpan hasil pengukuran jarak

NewPing sonar(pinTrig, pinEcho, jarakMaksimalSensor);  // Objek NewPing untuk sensor ultrasonik

void setup() {
  pinMode(pinBuzzer, OUTPUT);  // Mengatur pin buzzer sebagai output
}

void loop() {
  jarak = sonar.ping_cm();  // Mengukur jarak dalam centimeter dengan sensor ultrasonik

  if (jarak < jarakMaksimalBuzzerBerbunyi) {
    digitalWrite(pinBuzzer, HIGH);  // Menyalakan buzzer
    delay(jarak * 2);  // Delay sesuai dengan jarak untuk membuat bunyi buzzer lebih lama jika jarak lebih dekat
    digitalWrite(pinBuzzer, LOW);  // Mematikan buzzer
    delay(jarak * 2);  // Delay sebelum mengulang proses
  }
}
