#include <Arduino.h>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#elif defined(ESP32)
#include <WiFi.h>
#include <NTPClient.h>
#endif
//Wifi credentials
const char *ssid     = "LO";
const char *password = "12345678";
unsigned long prevPrint = 0;
unsigned long currentTime2 = 0;
uint16_t intervalTime = 1000;
uint16_t intervalTime2 = 500;
const int led = 2;
bool ledstate = 0;
bool sudahNyalaHariIni = false;


void setup(){
  Serial.begin(115200);

  pinMode(led, OUTPUT);
  digitalWrite(led, 0);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay (500);
    Serial.print (".");
  }

  configTime(25200, 0, "pool.ntp.org", "time.nist.gov");
}

void loop() {
  struct tm waktu;
 if (!getLocalTime(&waktu))
  {
    Serial.println("Gagal membaca waktu");
    return;
  }
  uint8_t jam = waktu.tm_hour;
  uint8_t menit = waktu.tm_min;
  uint8_t detik = waktu.tm_sec;
  unsigned long TimeMillis = millis();
   if (millis() - prevPrint >= 1000) {
    prevPrint = millis();
    Serial.printf("TIME: %02d:%02d:%02d\n", jam, menit,detik);
  }
  if (millis() - currentTime2 >= 100) {
  if ( jam == 23 && menit == 30) {
    currentTime2 = millis();
     ledstate = !ledstate;
    digitalWrite(led, ledstate);
  }
  else 
  {
  digitalWrite(led, 0);

  }
  }
  if (millis() - currentTime2 >= 1000) {
  if ( jam == 23 && menit == 30) {
    currentTime2 = millis();
    Serial.println("LED NYALA");
}
  }
}
