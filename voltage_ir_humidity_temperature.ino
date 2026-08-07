/////////////////////////////////

// Generated with a lot of love//

// with TUNIOT FOR ESP8266 //

// Website: Easycoding.tn //

/////////////////////////////////

#include <ESP8266WiFi.h>

#include <ESP8266HTTPClient.h>

#include <OneWire.h>

#include <DallasTemperature.h>

// EmonLibrary examples openenergymonitor.org, Licence GNU GPL V3
#include <EmonLib.h> // Include Emon Library

#include "DHT.h" // including the library of DHT11 temperature and humidity sensor
EnergyMonitor emon1; // Create an instance

#define DHTTYPE DHT11 // DHT 11

#define myPeriodic 15

// Data wire is plugged into pin D4 on the Arduino

#define ONE_WIRE_BUS 2

// Setup a oneWire instance to communicate with any OneWire devices

// (not just Maxim/Dallas temperature ICs)

OneWire oneWire(ONE_WIRE_BUS);

// Pass our oneWire reference to Dallas Temperature.

DallasTemperature DS18B20(&oneWire);

float prevTemp=0;

#define dht_dpin D6

WiFiClient client;

String thingSpeakAddress= "http://api.thingspeak.com/update?";

String writeAPIKey;

String tsfield1Name;

String request_string;

HTTPClient http;

DHT dht(dht_dpin, DHTTYPE);

void setup()

{

pinMode(16, INPUT);

pinMode(A0, INPUT);

// start serial port

Serial.begin(115200);

emon1.voltage(0, 202.58, 1.7); // Voltage: input pin, calibration, phase_shift
// Start up the library

WiFi.disconnect();

WiFi.begin("Mi ","12345678");

while ((!(WiFi.status() == WL_CONNECTED))){

delay(300);

}

DS18B20.begin();

dht.begin();

Serial.print("Transformer Parameter Monitoring \n\n");

}

void loop()

{

float temp;

DS18B20.requestTemperatures();

temp= DS18B20.getTempCByIndex(0);

Serial.print("temperature is ");

Serial.println(temp);

emon1.calcVI(20,2000); // Calculate all. No.of half wavelengths (crossings), time-out
unsigned int long timemillis=millis();

unsigned int long time=timemillis/1000;

float supplyVoltage = emon1.Vrms; //extract Vrms into Variable
float Vrms=supplyVoltage/1.4147;

Serial.print("Voltage is ");

Serial.println(Vrms);

float h = dht.readHumidity();

float t = dht.readTemperature();

Serial.print("Current humidity = ");

Serial.print(h);

Serial.print("% ");

Serial.print("IR output:");

Serial.print(digitalRead(16));

Serial.print(" ");

delay(500);

if (client.connect("api.thingspeak.com",80)) {

request_string = thingSpeakAddress;

request_string += "key=";

request_string += "BTXQEKJSIYE0PLEA";

request_string += "&";

request_string += "field3";

request_string += "=";

request_string += digitalRead(16);

http.begin(request_string);

http.GET();

http.end();

}

delay(1000);

if (client.connect("api.thingspeak.com",80)) {
request_string = thingSpeakAddress;
request_string += "key=";

request_string += "BTXQEKJSIYE0PLEA";
request_string += "&";

request_string += "field4";

request_string += "=";

request_string += temp;

http.begin(request_string);

http.GET();

http.end();

}

delay(1000);

if (client.connect("api.thingspeak.com",80)) {
request_string = thingSpeakAddress;
request_string += "key=";

request_string += "BTXQEKJSIYE0PLEA";
request_string += "&";

request_string += "field1";

request_string += "=";

request_string += Vrms;

http.begin(request_string);

http.GET();

http.end();

}

delay(1000);

if (client.connect("api.thingspeak.com",80))
{

request_string = thingSpeakAddress;

request_string += "key=";

request_string += "BTXQEKJSIYE0PLEA";

request_string += "&";

request_string += "field2";

request_string += "=";

request_string += h;

http.begin(request_string);

http.GET();

http.end();

}

delay(1000);

}
