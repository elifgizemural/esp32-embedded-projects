#include <DHT.h>

#define DHTPIN 4        // Soldaki DHT11 -> D4
#define DHTTYPE DHT11

#define LED_MAVI 27     // e6 -> D27
#define LED_YESIL 25    // e8 -> D25
#define LED_KIRMIZI 32  // e10 -> D32

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LED_MAVI, OUTPUT);
  pinMode(LED_YESIL, OUTPUT);
  pinMode(LED_KIRMIZI, OUTPUT);
}

void loop() {
  delay(2000); // DHT11 için ideal 2 saniyelik okuma aralığı

  float sicaklik = dht.readTemperature();

  // Sensör okuma hatası kontrolü
  if (isnan(sicaklik)) {
    Serial.println("DHT11 sensorunden veri okunamadi!");
    return;
  }

  // Sıcaklık değerini Serial Monitor'de göster
  Serial.print("Sicaklik: ");
  Serial.print(sicaklik);
  Serial.println(" °C");

  // Sıcaklık aralıklarına göre LED kontrolü
  if (sicaklik >= 20.0 && sicaklik < 22.0) {
    // 20 - 22 (22 dahil değil): Sadece Mavi
    digitalWrite(LED_MAVI, HIGH);
    digitalWrite(LED_YESIL, LOW);
    digitalWrite(LED_KIRMIZI, LOW);
  } 
  else if (sicaklik >= 22.0 && sicaklik < 24.0) {
    // 22 - 24 (22 dahil, 24 dahil değil): Mavi + Yeşil
    digitalWrite(LED_MAVI, HIGH);
    digitalWrite(LED_YESIL, HIGH);
    digitalWrite(LED_KIRMIZI, LOW);
  } 
  else if (sicaklik >= 24.0) {
    // 24 ve üzeri (24 dahil): Mavi + Yeşil + Kırmızı
    digitalWrite(LED_MAVI, HIGH);
    digitalWrite(LED_YESIL, HIGH);
    digitalWrite(LED_KIRMIZI, HIGH);
  } 
  else {
    // 20 derecenin altı: Hepsi kapalı
    digitalWrite(LED_MAVI, LOW);
    digitalWrite(LED_YESIL, LOW);
    digitalWrite(LED_KIRMIZI, LOW);
  }
}