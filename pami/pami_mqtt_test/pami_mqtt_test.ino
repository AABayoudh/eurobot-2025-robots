// PAMI test (ESP32, Apr 2025): MQTT start or start button, distance and angle moves from wheel geometry (350 ticks/rev, 44 mm wheels).

#include <stdint.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define MQTT_BROKER "broker.hivemq.com"
#define TOPIC "Stoufa/euro"

WiFiClient espClient;
PubSubClient client(espClient);

// Motor A pins
#define PWM_A 15
#define DIR1 2
#define DIR2 4

#define EN1_A 5

// Motor B pins
#define PWM_B 17
#define DIR3 19
#define DIR4 21

#define EN1_B 18

// Constants
#define SAMPLING_PERIOD 5        // in milliseconds
#define RESOLUTION 350           // Encoder ticks per shaft revolution
#define WHEEL_DIAMETER 44.0      // in mm
#define GEAR_RATIO 30.0          // 1:30
#define PI 3.141592653589793238  // More precise PI value
#define MIN_PWM 50               // Minimum PWM to prevent motor stalling
#define MAX_PWM 255              // Maximum PWM value
#define MAX_REASONABLE_TICKS 1000 // Safety threshold for encoder readings
#define start_button 25
// Global variables
volatile int32_t TicksA = 0;     // Using volatile for interrupt variables
volatile int32_t TicksB = 0;


// Target parameters
int32_t targetTicks = 0;


// Pre-calculated constants for efficiency
const float wheelCircumference = PI * WHEEL_DIAMETER;
const float mmPerTick = wheelCircumference /RESOLUTION;

void EncoderIncA();
void EncoderIncB();
void SpeedMeasure();
void PropDerivInteg();

int i=0;

void callback(char* topic, byte* payload, unsigned int length) {
    i=1;
}

void setup() {
  pinMode(PWM_B, OUTPUT);
  pinMode(PWM_A, OUTPUT);
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
  Serial.begin(115200);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected to WiFi");

    client.setServer(MQTT_BROKER, 1883);
    client.setCallback(callback);

    reconnect();
    client.subscribe(TOPIC);
  // Motor control pins
  
  
  pinMode(DIR1, OUTPUT);
  pinMode(DIR2, OUTPUT);
  pinMode(DIR3, OUTPUT);
  pinMode(DIR4, OUTPUT);
  
  // Encoder inputs with pullup
  pinMode(EN1_A, INPUT_PULLUP);
  pinMode(EN1_B, INPUT_PULLUP);

  pinMode(start_button,INPUT_PULLUP);

  // Attach interrupts with debounce time of 2ms (optional)
  attachInterrupt(digitalPinToInterrupt(EN1_A), EncoderIncA, RISING);
  attachInterrupt(digitalPinToInterrupt(EN1_B), EncoderIncB, RISING);
   // Faster baud rate for debugging

  Serial.print("Target Ticks: ");
  Serial.println(targetTicks);
  Serial.println("Setup complete");
  
  delay(2000);
  
}

// Encoder interrupt handlers
void IRAM_ATTR EncoderIncA() {
    TicksA++;
}

void IRAM_ATTR EncoderIncB() {
    TicksB++;
}

void Mouve_Forward(float distanceTarget,int PWM) {
  TicksA = 0;
  TicksB = 0;

  targetTicks = distanceTarget/mmPerTick;


  digitalWrite(DIR1, HIGH);
  digitalWrite(DIR2, LOW);
  analogWrite(PWM_A, 100*0.895);

  digitalWrite(DIR3, HIGH);
  digitalWrite(DIR4, LOW);
  analogWrite(PWM_B, 100*0.99);

  while (true) {
    if (TicksA>targetTicks && TicksB>targetTicks){
      break;
    }
  }
  // Stop motors
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
  Serial.println("Target distance reached. Stopping motors.");
  
}

void Turn_Robot(float angleTarget, char direction, int PWM) {
  TicksA = 0;
  TicksB = 0;
  
  float wheelBase = 100.0; // Distance between wheels (adjust based on your robot)
  float turnCircumference = PI * wheelBase;
  
  // Convert angle to distance the wheel must travel
  float distanceTarget = (angleTarget / 360.0) * turnCircumference;

  // Calculate the required ticks for turning
  long targetTicks = distanceTarget/mmPerTick;

  if (direction == 'R') {
    digitalWrite(DIR1, HIGH);
    digitalWrite(DIR2, LOW);
    analogWrite(PWM_A, PWM*0.895);
    analogWrite(PWM_B, 0); 

    while (TicksB < targetTicks) {
    }
  } 
  else if (direction == 'L') { 
    digitalWrite(DIR3, HIGH);
    digitalWrite(DIR4, LOW);
    analogWrite(PWM_B, PWM * 0.99);
    analogWrite(PWM_A, 0);
    while (TicksA < targetTicks) {
    }
  }

  // Stop motors
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
  Serial.println("Turn completed.");
}



int n = 0;
void loop() {
  if(i==0)
  {
    analogWrite(PWM_A, 0);
    analogWrite(PWM_B, 0);
    if (!client.connected()) {
        reconnect();
    }
    client.loop();
  }
  if(i==1)
  {
    static uint32_t lastControlTime = 0;
  uint32_t currentMillis = millis();
  
  // Fixed interval control loop
  if ((currentMillis - lastControlTime) >= SAMPLING_PERIOD) {
    lastControlTime = currentMillis;
    if (n==0){
      n++;
      Mouve_Forward(520,100); //600 distance to reach, 120 is PWM
      delay(500);
      Turn_Robot(30,'R',100);
      delay(500);
      Mouve_Forward(350,100);
      delay(500);
      Turn_Robot(55,'L',100);
    }
  }
  }
  
  
}

void reconnect() {
    while (!client.connected()) {
        Serial.print("Connecting to MQTT...");
        if (client.connect("ESP32Subscriber")) {
            Serial.println("Connected");
            client.subscribe(TOPIC);
        } else {
            Serial.print("Failed, rc=");
            Serial.print(client.state());
            Serial.println(" retrying in 5 seconds...");
            delay(5000);
        }
    }
}
