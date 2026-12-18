// PAMI 'Superstar' (ESP32, Apr 2025): waits for an MQTT start message, then drives a scripted route by encoder odometry with PID + two line sensors; turn direction depends on the message; stops if the ultrasonic sees an obstacle under 30 cm.

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define MQTT_BROKER "broker.hivemq.com"

#define TOPIC "Stoufa/S"

WiFiClient espClient;
PubSubClient client(espClient);

// ----- Pin Definitions -----
// Motor A (Right Motor) pins
#define PWM_A 27
#define DIR1 26
#define DIR2 15

// Motor B (Left Motor) pins
#define PWM_B 4
#define DIR3 33
#define DIR4 32

const int trigPin = 34;  
const int echoPin = 35; 

float duration, distance;  

// Encoder Pins
#define ENC_A 14   // Encoder for Motor A (Right)
#define ENC_B 13   // Encoder for Motor B (Left)

// Sensor Pins (placed at the sides of the white line)
#define RIGHT_SENS 18 
#define LEFT_SENS 19

// ----- Encoder and Wheel Parameters -----
#define RESOLUTION 350.0      // Encoder ticks per revolution
#define WHEEL_DIAMETER 44.0   // in mm

const float TICKS_PER_MM = RESOLUTION / (PI * WHEEL_DIAMETER);

// ----- PID Parameters -----
float kp = 10.0;
float ki = 0.01;
float kd = 0.1;

// Sensor correction gain
float sensorGain = 10.0;

// ----- Global Variables -----
volatile long encoderCountA = 0;  // Right motor encoder
volatile long encoderCountB = 0;  // Left motor encoder
float previousError = 0;
float integral = 0;

// ----- Interrupt Service Routines -----
void IRAM_ATTR encoderA_ISR() {
  encoderCountA++;
}

void IRAM_ATTR encoderB_ISR() {
  encoderCountB++;
}

int i=0;
String lastReceivedMessage = "";

void callback(char* topic, byte* payload, unsigned int length) {
    // Convert payload to a String
    i=1;
    String message;
    for (unsigned int i = 0; i < length; i++) {
      
     message += (char)payload[i];
       }
       lastReceivedMessage = message;
    }

    
// ----- Setup Function -----
void setup() {
  // Set motor control pins as outputs.
  pinMode(PWM_B, OUTPUT);
  pinMode(PWM_A, OUTPUT);
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
  pinMode(trigPin, OUTPUT);  
  pinMode(echoPin, INPUT);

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

  // Set encoder pins as inputs.
  pinMode(ENC_A, INPUT);
  pinMode(ENC_B, INPUT);

  // Set sensor pins as inputs.
  pinMode(RIGHT_SENS, INPUT);
  pinMode(LEFT_SENS, INPUT);

  // Attach interrupts for encoder signals.
  attachInterrupt(digitalPinToInterrupt(ENC_A), encoderA_ISR, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_B), encoderB_ISR, RISING);

  // Setup LEDC PWM for ESP32.
  ledcSetup(0, 5000, 8);  // Channel 0 for Motor A (Right)
  ledcAttachPin(PWM_A, 0);
  
  ledcSetup(1, 5000, 8);  // Channel 1 for Motor B (Left)
  ledcAttachPin(PWM_B, 1);
}
void turnleft90() {
  encoderCountA = 0;
  encoderCountB = 0;
  
  long targetTicks = 100;  // Adjust this value through testing.
  
  while (encoderCountA < targetTicks && encoderCountB < targetTicks) {
    // Left motor (Motor B) forward.
    digitalWrite(DIR3, LOW);
    digitalWrite(DIR4, HIGH);
    // Right motor (Motor A) reverse.
    digitalWrite(DIR1, HIGH);
    digitalWrite(DIR2, LOW);
    
    ledcWrite(0, 100);
    ledcWrite(1, 100);
    
    delay(320);
  }
  
  // Stop motors after the turn.
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}
// ----- Main Loop -----
// Executes the sequence: move 520mm, 410mm, 170mm, turn right 90°, then move 200mm.
void loop() {
  if(i==1)
  {
    // Move forward 520 mm at base PWM 88.
  moveForward(520, 100);
  
  
  // Move forward 410 mm at base PWM 113.
  moveForward(480, 140);
  //delay(500);
  
  // Move forward 170 mm at base PWM 100.
  moveForward(180, 130);
  //delay(500);
  
  // Turn right 90°.
  if(lastReceivedMessage=="Y")
  turnRight90();
  else
  turnleft90();
  //delay(500);
  
  // Move forward 200 mm at base PWM 93.
  moveForward(240, 100);
  
  // End sequence.
  while(true) {
    delay(1000);
  }
  }
  
}

// ----- moveForward Function -----
// Drives the robot forward a specified distance (mm) using PID with sensor correction.
void moveForward(float distance_mm, int basePWM) {
  encoderCountA = 0;
  encoderCountB = 0;
  previousError = 0;
  integral = 0;
  
  long targetTicks = distance_mm * TICKS_PER_MM;
  
  while (((encoderCountA + encoderCountB) / 2) < targetTicks) {
    digitalWrite(trigPin, LOW);  
  delayMicroseconds(2);  
  digitalWrite(trigPin, HIGH);  
  delayMicroseconds(10);  
  digitalWrite(trigPin, LOW); 
distance = (duration*.0343)/2;
if(distance<=30)
{
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}

    int leftSensor = digitalRead(LEFT_SENS);
    int rightSensor = digitalRead(RIGHT_SENS);
    
    float sensorError = 0;
    if (leftSensor == LOW) {
      sensorError += sensorGain;
    }
    if (rightSensor == LOW) {
      sensorError -= sensorGain;
    }
    
    long encoderError = encoderCountA - encoderCountB;
    float totalError = encoderError + sensorError;
    
    integral += totalError;
    float derivative = totalError - previousError;
    float correction = kp * totalError + ki * integral + kd * derivative;
    previousError = totalError;
    
    // Adjust PWM values: to steer left, slow down the right motor and speed up the left.
    int pwmRight = constrain(basePWM - correction, 0, 255);          // Motor A (Right)
    int pwmLeft  = constrain(basePWM + correction *0.969, 0, 255);    // Motor B (Left)
    
    // Set motors to move forward.
    digitalWrite(DIR1, HIGH);
    digitalWrite(DIR2, LOW);
    digitalWrite(DIR3, HIGH);
    digitalWrite(DIR4, LOW);
    
    ledcWrite(0, pwmRight);
    ledcWrite(1, pwmLeft);
    
    delay(10);
  }
  
  // Stop the motors.
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}

// ----- turnRight90 Function -----
// Performs a right turn by running the left motor forward and the right motor in reverse.
void turnRight90() {
  encoderCountA = 0;
  encoderCountB = 0;
  
  long targetTicks = 100;  // Adjust this value through testing.
  
  while (encoderCountA < targetTicks && encoderCountB < targetTicks) {
    // Left motor (Motor B) forward.
    digitalWrite(DIR3, HIGH);
    digitalWrite(DIR4, LOW);
    // Right motor (Motor A) reverse.
    digitalWrite(DIR1, LOW);
    digitalWrite(DIR2, HIGH);
    
    ledcWrite(0, 100);
    ledcWrite(1, 100);
    
    delay(320);
  }
  
  // Stop motors after the turn.
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}



void reconnect() {
    while (!client.connected()) {
        Serial.print("Connecting to MQTT...");
        if (client.connect("ESP32SubscriberS")) {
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
