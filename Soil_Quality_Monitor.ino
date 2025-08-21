#define BLYNK_TEMPLATE_ID "TMPL6bgSKJozx"
#define BLYNK_TEMPLATE_NAME "soil quaily monitor"
#define BLYNK_AUTH_TOKEN "Tt2ydnZKygc1yIIZ-zZQc8GKwLv_uoRz"

#include <Wire.h>
#include <Blynk.h>
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <WiFiManager.h>
WiFiServer server(80);

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "1122";                       // Your WiFi credentials.
char pass[] = "2904116666";

#define D5 14
#define D6 12
#define D3 0
#define D4 2

#include <SoftwareSerial.h>
SoftwareSerial mySerial(D5, D6);  // RX, TX 5,2

int DE =D3;  //3
int RE= D4;  //4


void setup() {
  Serial.begin(9600);
  mySerial.begin(4800);
  pinMode(DE, OUTPUT);
  pinMode(RE, OUTPUT);
  digitalWrite(DE, LOW);
  digitalWrite(RE, LOW);
   delay(500);
    Serial.print("Initializing..");
  WiFiManager wifiManager;
  
  wifiManager.autoConnect("Soil Quality Monitor 2");
  Serial.println("Connected.");
  
  server.begin();
    while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  };

  Serial.println("WiFi connected");

   Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
 
}

void loop() {
   Blynk.run();
  byte queryData[]{ 0x01, 0x03, 0x00, 0x00, 0x00, 0x07, 0x04, 0x08 };
  byte receivedData[19];
  digitalWrite(DE, HIGH);
  digitalWrite(RE, HIGH);

  mySerial.write(queryData, sizeof(queryData));  // send query data to NPK

  digitalWrite(DE, LOW);
  digitalWrite(RE, LOW);
  delay(1000);

  if (mySerial.available() >= sizeof(receivedData)) {        // Check if there are enough bytes available to read
    mySerial.readBytes(receivedData, sizeof(receivedData));  // Read the received data into the receivedData array
    // Parse and print the received data in decimal format
    unsigned int soilHumidity = (receivedData[3] << 8) | receivedData[4];
    unsigned int soilTemperature = (receivedData[5] << 8) | receivedData[6];
    unsigned int soilConductivity = (receivedData[7] << 8) | receivedData[8];
    unsigned int soilPH = (receivedData[9] << 8) | receivedData[10];
    unsigned int nitrogen = (receivedData[11] << 8) | receivedData[12];
    unsigned int phosphorus = (receivedData[13] << 8) | receivedData[14];
    unsigned int potassium = (receivedData[15] << 8) | receivedData[16];
   Blynk.virtualWrite(V0,(float)soilHumidity / 10.0);
Blynk.virtualWrite(V1,(float)soilTemperature / 10.0);
Blynk.virtualWrite(V2,soilConductivity);
Blynk.virtualWrite(V3,(float)soilPH / 10.0);
Blynk.virtualWrite(V4,nitrogen);
Blynk.virtualWrite(V5,phosphorus);
Blynk.virtualWrite(V6,potassium);

    Serial.print("Soil Humidity: ");
    Serial.println((float)soilHumidity / 10.0);
    Serial.print("Soil Temperature: ");
    Serial.println((float)soilTemperature / 10.0);
    Serial.print("Soil Conductivity: ");
    Serial.println(soilConductivity);
    Serial.print("Soil pH: ");
    Serial.println((float)soilPH / 10.0);
    Serial.print("Nitrogen: ");
    Serial.println(nitrogen);
    Serial.print("Phosphorus: ");
    Serial.println(phosphorus);
    Serial.print("Potassium: ");
    Serial.println(potassium);
    Serial.println("\n\n");
  }
}