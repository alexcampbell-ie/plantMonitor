#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID           "TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME         "plantMonitor"
#define BLYNK_AUTH_TOKEN            "AUTH_TOKEN"


#include <SPI.h>
#include <WiFi.h>
#include <BlynkSimpleWifi.h>
#include <ArduinoHttpClient.h>
WiFiClient wifi;
HttpClient http(wifi, "fra1.blynk.cloud", 80);

// WiFi Credentials
char ssid[] = "SSID";
char pass[] = "PASSWORD";

const int waterLevel = A0; //Water level sensor connected to A0
const int LDR = A1; //LDR sensor connected to A1
const int tempSen = A2; //Temperature sensor connected to A2


void setup()
{
  Serial.begin(9600);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Blynk.virtualWrite({VIRTUAL_PIN_NUMBER}, {SAMPLE_INPUT});
}

void loop()
{
  Blynk.run();


  double tempRaw = analogRead(tempSen);
  double tempValue = tempRaw * (5.0/1024.0);
  double tempC = (tempValue - 0.5) * 100.0;
  Blynk.virtualWrite(V4, tempC);
  Serial.println("Temperature: " + String(tempC));

  double LDRValue = analogRead(LDR);
  Blynk.virtualWrite(V5, LDRValue);
  Serial.println("LDR Value:" + String(LDRValue));

  double moistureValue = analogRead(waterLevel);
  Blynk.virtualWrite(V6, moistureValue);
  Serial.println("Moisture Level: " + String(moistureValue));

/* Uncomment this section and remove/comment the above section if it doesn't successfully send updates via Blynk Library. This will default to HTTP. For HTTPS change port in line 12 from 80 to 443.
  http.get("/external/api/update?token={TOKEN}&V4=" + String(tempC));
  http.responseStatusCode();
  http.stop();

  http.get("/external/api/update?token={TOKEN}&V5=" + String(LDRValue));
  http.responseStatusCode();
  http.stop();

  http.get("/external/api/update?token={TOKEN}&V6=" + String(moistureValue));
  http.responseStatusCode();
  http.stop();
*/
  Serial.println("New update sent.");
  delay(2000); // So as to not use up all free credits immediately.
}
