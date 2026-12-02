#define BLYNK_TEMPLATE_ID "TMPL2MF5wcTH1"
#define BLYNK_TEMPLATE_NAME "New Template"
#define BLYNK_AUTH_TOKEN "Bui1leMYm-OfH6ojI3Abvdv9pcF7Y9D7"
#define BOTtoken "9089287029:AAGl4HjovxyXwOp6r13o6ePOkYno0EKdbqE"
#define TELEGRAM_CHAT_ID "9126265184"

#include "DHT.h"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <TM1637Display.h>

#define CLK 22
#define DIO 21
#define DHTPIN 14
#define DHTTYPE DHT11

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

const char* ssid = "Internet privado que es privado";
const char* password = "pizza1234";

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

void setup() {
  Serial.begin(115200);
  display.setBrightness(0x0f); //Brillo máximo
  Serial.println(F("DHTxx Prueba..."));

  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password); //Conexión a Blynk
  client.setCACert(TELEGRAM_CERTIFICATE_ROOT); //Verificación necesaria


  WiFi.mode(WIFI_STA);  //Configuración modo Wifi
  WiFi.begin(ssid, password); //Inicio de coneción Wifi

  Serial.println("Comprobando conexión a internet...");
  while (WiFi.status() != WL_CONNECTED){ //Pruena WiFi
    delay(500);
    Serial.println(".");
  }

  Serial.println("\nConectado");

  timer.setInterval(2000L, enviarTemperatura); //Subida datos a Blynk
}

void loop() {
  delay(2000);

  Blynk.run();
  timer.run();
  
}

void enviarTemperatura(){
  float h = dht.readHumidity(); //Leer humedad
  float t = dht.readTemperature();//Leer temperatura en Celcius
  float f = dht.readTemperature(true);//Leer temperatura en Farenheit

  if(isnan(h) || isnan(t) || isnan(f)){
    Serial.println(F("Falla leyendo temperatura del sesnor DHT..."));
    uint8_t err[] = {
      SEG_A | SEG_D | SEG_E | SEG_F | SEG_G, // E
      SEG_E | SEG_G,                         // r
      SEG_E | SEG_G,                         // r
      0x00
    };
    display.setSegments(err);
    return;
  }

  float hif = dht.computeHeatIndex(f, h);//Calcular indice de temperatura en Fahrenheit
  float hic = dht.computeHeatIndex(t, h, false);//Calcular indice de temperatura en Celcius
  
  Serial.println("=========================================================");
  Serial.print(F("Humedad: "));Serial.print(h);Serial.println("%");
  Serial.print(F("Temperatura en Celcius: "));Serial.print(t);Serial.println("°C");
  Serial.print(F("Temperatura en Fahrenheit: "));Serial.print(f);Serial.println("°F");
  Serial.println("=========================================================");
  Serial.print(F("Indice de calor Celcius: ")); Serial.print(hic);Serial.println(F("°C"));
  Serial.print(F("Indice de calor Fahrenheit: ")); Serial.print(hif);Serial.println(F("°"));
  Serial.println("=========================================================");

  int tempEntera = round(t);
  display.showNumberDec(tempEntera, false, 2, 0);
  display.setSegments(GRADOS_C, 2, 2);

  Blynk.virtualWrite(V0, t);
  Blynk.virtualWrite(V1, f);
  Blynk.virtualWrite(V2, h);
  Blynk.virtualWrite(V3, hic);
  Blynk.virtualWrite(V4, hif);

  if(t>=28){
    bot.sendMessage(TELEGRAM_CHAT_ID, "La temperatura es alta al promedio. Recuerda llevar agua contigo.", "");
  }else if(t<28 && t>=17){
    bot.sendMessage(TELEGRAM_CHAT_ID, "Temperatura Estandar. Revisa constantemente si puede haber lluvia.", "");
  }else{
    bot.sendMessage(TELEGRAM_CHAT_ID, "La temperatura es muy baja, ve abrigado.", "");
  }
}
