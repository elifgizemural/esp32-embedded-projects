#include <DHT.h>

#define DHTPIN 2       // Sensörün bağlı olduğu dijital pin
#define DHTTYPE DHT11  // Sensör tipi (DHT11)

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  delay(2000); // DHT11 okumaları arasında en az 2 saniye beklenmelidir

  float nem = dht.readHumidity();
  float sicaklik = dht.readTemperature();

  if (isnan(nem) || isnan(sicaklik)) {
    Serial.println("DHT11 sensöründen veri okunamıyor!");
    return;
  }

  Serial.print("Nem: %");
  Serial.print(nem);
  Serial.print("  |  Sıcaklık: ");
  Serial.print(sicaklik);
  Serial.println(" °C");
}
