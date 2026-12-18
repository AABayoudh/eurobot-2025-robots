// Start-signal publisher skeleton (ESP32): connects to the broker that the PAMIs listen on (topics Stoufa/G1..G3, Stoufa/S).

#include <WiFi.h>
#include <PubSubClient.h>

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define MQTT_BROKER "broker.hivemq.com"

#define G1 "Stoufa/G1"
#define G2 "Stoufa/G2"
#define G3 "Stoufa/G3"
#define S "Stoufa/S"



WiFiClient espClient;
PubSubClient client(espClient);
String msg;
unsigned long startTime;

void setup() {
    Serial.begin(115200);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected to WiFi");

    client.setServer(MQTT_BROKER, 1883);
    reconnect();
    
    startTime = millis();
}

void loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();


}

void reconnect() {
    while (!client.connected()) {
        Serial.print("Connecting to MQTT...");
        if (client.connect("ESP32Publisher")) {
            Serial.println("Connected");
        } else {
            Serial.print("Failed, rc=");
            Serial.print(client.state());
            Serial.println(" retrying in 5 seconds...");
            delay(5000);
        }
    }
}
