# ESP32 Embedded Systems & Sensor Projects

A collection of embedded systems and microcontroller prototypes built with **ESP32** in the Arduino IDE (C/C++), focusing on sensor interfacing, actuator control, analog-to-digital mapping, and I2C display communication.

## Projects Included

- **`dht11deneme/` — Temperature & Humidity Monitoring (DHT11)**
  Reads ambient temperature and humidity data from a DHT11 sensor and triggers threshold-based LED indicators.
- **`hc-sr04mesafeled/` — Ultrasonic Distance Measurement (HC-SR04)**
  Measures object distance using an HC-SR04 ultrasonic sensor and provides real-time visual feedback via LEDs.
- **`servo_led_pot/` — Potentiometer-Controlled Servo Motor & LEDs**
  Reads analog input from a potentiometer, maps the value to servo angles using `ESP32Servo`, and controls directional forward/reverse LED indicators with serial logging.
- **`oled_animasyon/` — SSD1306 OLED Animation (I2C)**
  Drives a 128x64 SSD1306 OLED display over I2C to render sequential bitmap frame animations.

## Tech Stack & Hardware

- **Microcontroller:** ESP32
- **Languages & Tools:** C/C++, Arduino IDE
- **Sensors & Actuators:** DHT11, HC-SR04, Servo Motor, Potentiometer, LEDs
- **Communication & Display:** I2C (`SSD1306` 128x64 OLED), Serial Monitor