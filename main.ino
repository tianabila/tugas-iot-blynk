#define BLYNK_TEMPLATE_ID   "TMPL6UyXMQVSe"
#define BLYNK_TEMPLATE_NAME "Latihan IoT Blynk"
#define BLYNK_AUTH_TOKEN    "YourAuthTokenHere"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

#define LED_PIN 2
#define DHT_PIN 15
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);
BlynkTimer timer;

BLYNK_WRITE(V0) {
  int pinValue = param.asInt();
  digitalWrite(LED_PIN, pinValue);
  Serial.print("Status LED (V0): ");
  Serial.println(pinValue == 1 ? "ON" : "OFF");
}

void kirimDataSensor() {
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();

  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("Gagal membaca sensor DHT!");
    return;
  }

  Blynk.virtualWrite(V1, suhu);
  Blynk.virtualWrite(V2, kelembapan);

  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" °C | Kelembapan: ");
  Serial.print(kelembapan);
  Serial.println(" %");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(2000L, kirimDataSensor);
}

void loop() {
  Blynk.run();
  timer.run();
}