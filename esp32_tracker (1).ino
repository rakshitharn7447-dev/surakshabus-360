// Optional hardware tracker: ESP32 + NEO-6M GPS. GPS TX->GPIO16, GPS RX->GPIO17, SOS button GPIO4 to GND.
// Alcohol sensor MQ-3 AO -> GPIO34 (dashboard flags values above 2000).
// Library needed: TinyGPSPlus (Arduino Library Manager). Bus needs WiFi/mobile hotspot.
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <TinyGPSPlus.h>
const char* SSID="YOUR_WIFI"; const char* PASS="YOUR_PASSWORD";
const char* URL="https://YOUR-PROJECT-default-rtdb.firebaseio.com/bus1.json";
TinyGPSPlus gps; unsigned long lastSend=0;
void setup(){
  Serial.begin(115200); Serial2.begin(9600,SERIAL_8N1,16,17); pinMode(4,INPUT_PULLUP);
  WiFi.begin(SSID,PASS); while(WiFi.status()!=WL_CONNECTED) delay(500);
}
void loop(){
  while(Serial2.available()) gps.encode(Serial2.read());
  if(millis()-lastSend>5000 && gps.location.isValid()){
    lastSend=millis();
    WiFiClientSecure c; c.setInsecure(); HTTPClient h; h.begin(c,URL);
    String j="{\"lat\":"+String(gps.location.lat(),6)+",\"lng\":"+String(gps.location.lng(),6)
      +",\"speed\":"+String((int)gps.speed.kmph())+",\"alc\":"+String(analogRead(34))+",\"sos\":"+(digitalRead(4)==LOW?"true":"false")
      +",\"t\":{\".sv\":\"timestamp\"}}";
    int code=h.sendRequest("PATCH",j); Serial.println(code); h.end();
  }
}
