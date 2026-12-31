#include <WiFi.h>
#include <HTTPClient.h>
const char* SSID="YOUR_WIFI"; const char* PASS="YOUR_PASSWORD";
const char* WRITE_KEY="YOUR_THINGSPEAK_WRITE_KEY";
const int PIN=34;                 // sensor analog output
const int DRY=3200, WET=1400;     // calibrate: raw value in air, then in water

void setup(){ Serial.begin(115200); WiFi.begin(SSID,PASS); }

void loop(){
  if(WiFi.status()==WL_CONNECTED){
    int raw=analogRead(PIN);
    int pct=constrain(map(raw,DRY,WET,0,100),0,100);
    HTTPClient http;
    http.begin(String("https://api.thingspeak.com/update?api_key=")+WRITE_KEY+"&field1="+pct);
    Serial.printf("raw=%d moisture=%d%% http=%d\n",raw,pct,http.GET());
    http.end();
  } else WiFi.reconnect();
  delay(20000);
}
