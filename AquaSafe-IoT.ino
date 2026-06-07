#define BLYNK_TEMPLATE_ID "TMPL2FAVJBUNj"
#define BLYNK_TEMPLATE_NAME "AquaSafe IoT"
#define BLYNK_AUTH_TOKEN "TOKEN"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>

//====================
// WiFi
//====================

char ssid[] = "SSID";
char pass[] = "PASSWORD";

//====================
// DHT22
//====================

#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

//====================
// LDR y Turbidez
//====================

#define LDR_PIN 34
#define TURBIDEZ_PIN 35

//====================
// DS18B20
//====================

#define ONE_WIRE_BUS 19
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);

//====================
// Timer Blynk
//====================

BlynkTimer timer;

//====================
// Envío de datos
//====================

void enviarDatos() {

  // DHT22
  float tempAmb = dht.readTemperature();
  float humedad = dht.readHumidity();

  // LDR
  int luminosidad = analogRead(LDR_PIN);

  // Turbidez
  int turbidez = analogRead(TURBIDEZ_PIN);

  // DS18B20
  ds18b20.requestTemperatures();
  float tempAgua = ds18b20.getTempCByIndex(0);

  //====================
  // Monitor Serie
  //====================

  Serial.println("=================================");

  Serial.print("Temp Agua: ");
  Serial.print(tempAgua);
  Serial.println(" °C");

  Serial.print("Temp Ambiente: ");
  Serial.print(tempAmb);
  Serial.println(" °C");

  Serial.print("Humedad: ");
  Serial.print(humedad);
  Serial.println(" %");

  Serial.print("Luminosidad: ");
  Serial.println(luminosidad);

  Serial.print("Turbidez: ");
  Serial.println(turbidez);

  //====================
  // Blynk
  //====================

  Blynk.virtualWrite(V0, tempAgua);
  Blynk.virtualWrite(V1, tempAmb);
  Blynk.virtualWrite(V2, humedad);
  Blynk.virtualWrite(V5, turbidez);
  Blynk.virtualWrite(V6, luminosidad);

  Serial.println("Datos enviados a Blynk");
  Serial.println();
}

void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  dht.begin();
  ds18b20.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(10000L, enviarDatos);

  Serial.println("AquaSafe IoT iniciado");
}

void loop() {

  Blynk.run();
  timer.run();
}