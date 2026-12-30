#include <ESP32Servo.h> // Servo kütüphanesini ekle

Servo servo_motor; // Servo motor nesnesi

const int servoPin = 19; // Servo sinyal pini
const int potPin = 34; // Potansiyometre giriş pini
const int ledIleri = 17; // İleri hareket LED'i
const int ledGeri = 16; // Geri hareket LED'i

int mevcutAci = 0; // Servonun bulunduğu açı

// LED'lerin durumunu yöneten fonksiyon
void ledDurumGuncelle(bool ileri, bool geri) {
  digitalWrite(ledIleri, ileri ? HIGH : LOW);
  digitalWrite(ledGeri, geri ? HIGH : LOW);
}

// Servo + LED + Serial kontrol fonksiyonu
void servoVeLedKontrol() {
  int potDeger = analogRead(potPin); // Pot değerini oku (0-1023)
  int hedefAci = map(potDeger, 0, 1023, 0, 180); // Açıya dönüştür

  Serial.print("Pot: ");
  Serial.print(potDeger);
  Serial.print(" | Hedef Aci: ");
  Serial.print(hedefAci);
  Serial.print(" | Mevcut Aci: ");
  Serial.println(mevcutAci);

  int tolerans = 1; // Gürültüyü yok etmek için tolerans

  if (hedefAci > mevcutAci + tolerans) {
    mevcutAci++;
    servo_motor.write(mevcutAci); // İleri yönde artır
    ledDurumGuncelle(true, false); // İleri LED yanar
  }
  else if (hedefAci < mevcutAci - tolerans) {
    mevcutAci--;
    servo_motor.write(mevcutAci); // Geri yönde azalt
    ledDurumGuncelle(false, true); // Geri LED yanar
  }
  else {
    ledDurumGuncelle(false, false); // Durdu → LED'ler kapalı
  }

  delay(15); // Servo hareket gecikmesi
}

void setup() {
  Serial.begin(9600); // Serial başlat
  servo_motor.attach(servoPin); // Servo pinini bağla

  pinMode(potPin, INPUT);
  pinMode(ledIleri, OUTPUT);
  pinMode(ledGeri, OUTPUT);

  servo_motor.write(mevcutAci); // Başlangıç açısı
  ledDurumGuncelle(false, false); // LED'ler kapalı
}

void loop() {
  servoVeLedKontrol(); // Tüm kontrol fonksiyonu
}

