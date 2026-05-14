#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// #include "Adafruit_LC709203F.h"



#define PIN 48 // internal pin for ESP32-S3C RGB LED
#define NUMPIXELS 1

int inputPin = 16;  // choose the input pin (for PIR sensor)
int pirState = LOW; // we start, assuming no motion detected
int val = 0;        // variable for reading the pin status

// MQTT broker details
const char *hostIP = "10.0.0.1";
const char *mqtt_broker = hostIP;
const int mqtt_port = 1883; // Or 8883 for SSL/TLS
const char *mqtt_client_id = "hallway";
const char *mqttUN = "cedar_mqtt";
const char *mqttPW = "basecamp";
int lastReconnectAttempt = 0;

// WiFi
const char *ssid = "Cedar Basecamp";
const char *password = "N1mbl3Sh@rk";
const char *host_name = "hallway_motion_detector";

std::string connectMsg;


// Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
// Adafruit_LC709203F lc;

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

void mqttCallback(char *topic, byte *payload, unsigned int length) {
  // JsonDocument filter;
  // JsonDocument doc;

  // DeserializationError error =  deserializeJson(doc, payload, DeserializationOption::Filter(filter));
  // if (error) {
  //   Serial.print(F("deserializeJson() failed: "));
  //   Serial.println(error.c_str());
  //   return;
  // }

// Serial.print("Message arrived [");
//   Serial.print(topic);
//   Serial.print("] ");
//   for (int i=0;i<length;i++) {
//     Serial.print((char)payload[i]);
//   }
//   Serial.println();


  // connectMsg = "Message received";
  // mqttClient.publish("hallway/status", connectMsg.c_str());



}

boolean reconnect() {
  if (mqttClient.connect(mqtt_client_id, mqttUN, mqttPW)) {
    // Serial.println("MQTT connected");
    // Once connected, publish an announcement...
    std::string clientIdStr = mqtt_client_id;
    std::string connectMsg = "MQTT client " + clientIdStr + " connected";
    // const char* connectMsgChar = connectMsg.c_str();


    mqttClient.publish("mqttStatus",connectMsg.c_str());
    // ... and resubscribe
    // mqttClient.subscribe("octoPrint/event/plugin_Spoolman_spool_selected");
    //  mqttClient.setMaxPacketSize(3000);
    // mqttClient.subscribe("octoPrint/event/plugin_spoolmanager_spool_selected");
    // mqttClient.subscribe("octoPrint/event/DisplayLayerProgress_timerTrigger");
  }
  return mqttClient.connected();
}

void setup()
{

  Serial.begin(115200);
  Serial.println("setup");



  WiFi.begin(ssid, password);
  WiFi.hostname(host_name);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  // pinMode(ledPin, OUTPUT);      // declare LED as output
  pinMode(inputPin, INPUT); // declare sensor as input
  // pixels.begin();

  mqttClient.setServer(mqtt_broker, mqtt_port);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(3000);

  

  if (mqttClient.connect(mqtt_client_id, mqttUN, mqttPW))
  {
    // Serial.println("MQTT connected");
    // Once connected, publish an announcement...
    std::string clientIdStr = mqtt_client_id;
    std::string connectMsg = "MQTT client " + clientIdStr + " connected";
    // const char* connectMsgChar = connectMsg.c_str();

    mqttClient.publish("hallway/mqtt_status", connectMsg.c_str());
    // ... and resubscribe
    mqttClient.subscribe("hallway/#");
    //  mqttClient.setMaxPacketSize(3000);
    // mqttClient.subscribe("octoPrint/event/plugin_spoolmanager_spool_selected");
    // mqttClient.subscribe("octoPrint/event/DisplayLayerProgress_timerTrigger");
  }
}

void loop()
{             

  if (!mqttClient.connected()) {
    long now = millis();
    if (now - lastReconnectAttempt > 5000) {
      lastReconnectAttempt = now;
      // Attempt to reconnect
      if (reconnect()) {
        lastReconnectAttempt = 0;
      }
    }
  } else {
    // Client connected
    mqttClient.loop();
  }
  val = digitalRead(inputPin); // read input value

  if (val == HIGH) {

    if (pirState == LOW)
      {
        connectMsg = "On";
        mqttClient.publish("hallway/receiver/motion", connectMsg.c_str());   
        Serial.println("Motion detected.");
        // We only want to print on the output change, not state  
        pirState = HIGH;
      }
  } else {
     if (pirState == HIGH)
      {
        // we have just turned of
        connectMsg = "Off";
        mqttClient.publish("hallway/receiver/motion", connectMsg.c_str()); 
        Serial.println("Motion ended!");

        // We only want to print on the output change, not state
        pirState = LOW;
      }
    }
    // delay(2000);
}

