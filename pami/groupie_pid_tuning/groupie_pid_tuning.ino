// PAMI 'Groupie' (ESP32, Apr 2025): live PID tuning over Bluetooth serial (Kp/Ki/Kd sent from a phone), encoder distance moves and turns.

#include "BluetoothSerial.h"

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

#define ECHO 34
#define TRIG 35

#define left_sensors 14
#define right_sensors 25
#define midle_sensor 33

#define show 32

// Constants
#define SAMPLING_PERIOD 5        // in milliseconds
#define RESOLUTION 350           // Encoder ticks per shaft revolution
#define WHEEL_DIAMETER 44.0      // in mm
#define GEAR_RATIO 30.0          // 1:30
#define MIN_PWM 50               // Minimum PWM to prevent motor stalling
#define MAX_PWM 255              // Maximum PWM value
#define MAX_REASONABLE_TICKS 1000 // Safety threshold for encoder readings
// Global variables
int32_t TicksA = 0;     // Using volatile for interrupt variables
int32_t TicksB = 0;


// Target parameters
int32_t targetTicks = 0;


// Pre-calculated constants for efficiency
const float wheelCircumference = PI * WHEEL_DIAMETER;
const float mmPerTick = wheelCircumference /RESOLUTION;

float Kp = 0;
float Ki = 0;
float Kd = 0;
uint8_t multiP = 1;
uint8_t multiI = 1;
uint8_t multiD = 1;
uint8_t Kpfinal;
uint8_t Kifinal;
uint8_t Kdfinal;
int P;
int I;
int D;
float Pvalue;
float Ivalue;
float Dvalue;

boolean onoff = 0;
int val, cnt = 0, v[3];

void EncoderIncA();
void EncoderIncB();
void SpeedMeasure();
void PropDerivInteg();

BluetoothSerial SerialBT;
int baseSpeed = 80;

void setup() {
  pinMode(PWM_B, OUTPUT);
  pinMode(PWM_A, OUTPUT);
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
  Serial.begin(115200);
  SerialBT.begin("GROUPILLE G1");
  // Motor control pins
  pinMode(DIR1, OUTPUT);
  pinMode(DIR2, OUTPUT);
  pinMode(DIR3, OUTPUT);
  pinMode(DIR4, OUTPUT);

  // Encoder inputs with pullup
  pinMode(EN1_A, INPUT_PULLUP);
  pinMode(EN1_B, INPUT_PULLUP);

  pinMode(left_sensors,INPUT);
  pinMode(right_sensors,INPUT);

  // Attach interrupts with debounce time of 2ms (optional)
  attachInterrupt(digitalPinToInterrupt(EN1_A), EncoderIncA, RISING);
  attachInterrupt(digitalPinToInterrupt(EN1_B), EncoderIncB, RISING);
  
  Serial.begin(115200);  // Faster baud rate for debugging
  Serial.println("Setup complete");
}

int n = 0;
void loop() {
  
  if (SerialBT.available()) {
    while(SerialBT.available() == 0);
    valuesread();
    processing();
    show_ticks();

  }
  if(onoff == 1) {
    robot_control();
    show_ticks();
  }
  if(onoff == 0) {
    stop();
    show_ticks();
    
  }
}
void show_ticks(){
  Serial.print("Ticks A : ");
  Serial.print(TicksA);
  Serial.print(" | ");
  Serial.print("Ticks B :");
  Serial.println(TicksB);
}
void IRAM_ATTR EncoderIncA() {
    TicksA++;
}

void IRAM_ATTR EncoderIncB() {
    TicksB++;
}
void forward(int PWM){
  digitalWrite(DIR1, HIGH);
  digitalWrite(DIR2, LOW);
  analogWrite(PWM_A, PWM*0.90);

  digitalWrite(DIR3, HIGH);
  digitalWrite(DIR4, LOW);
  analogWrite(PWM_B, PWM);
}

void right(int PWM){
  digitalWrite(DIR1, HIGH);
  digitalWrite(DIR2, LOW);
  analogWrite(PWM_A, PWM*0.90);

  digitalWrite(DIR3, LOW);
  digitalWrite(DIR4, LOW);
  analogWrite(PWM_B, 0);
}

void left(int PWM){
  digitalWrite(DIR1, LOW);
  digitalWrite(DIR2, LOW);
  analogWrite(PWM_A, 0);

  digitalWrite(DIR3, HIGH);
  digitalWrite(DIR4, LOW);
  analogWrite(PWM_B, PWM);
}
void stop(){
  digitalWrite(DIR1, LOW);
  digitalWrite(DIR2, LOW);
  analogWrite(PWM_A, 0);

  digitalWrite(DIR3, LOW);
  digitalWrite(DIR4, LOW);
  analogWrite(PWM_B, 0);
}
int targetA = 2646 ;
int targetB = 2691 ;
void Mouve_Forward(float distanceTarget,int PWM) {
  Serial.println("Start moving !");
  TicksA = 0;
  TicksB = 0;

  targetTicks = distanceTarget/mmPerTick;


  digitalWrite(DIR1, HIGH);
  digitalWrite(DIR2, LOW);
  analogWrite(PWM_A, 84);

  digitalWrite(DIR3, HIGH);
  digitalWrite(DIR4, LOW);
  analogWrite(PWM_B, 90);

  while (true) {
    if (TicksA>targetA && TicksB>targetB){
      break;
    }
    show_ticks();
    if (TicksA>=targetA ){
      analogWrite(PWM_A, 0);
    }
    if (TicksB>=targetB ){
      analogWrite(PWM_B, 0);
    }
  }

  // Stop motors
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
  Serial.println("Target distance reached. Stopping motors.");
  show_ticks();
  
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
  
  if (direction == 'L') {
    digitalWrite(DIR1, HIGH);
    digitalWrite(DIR2, LOW);
    analogWrite(PWM_A, PWM);
    analogWrite(PWM_B, 0); 

    while (TicksA < targetTicks) {
    }
  } 
  else if (direction == 'R') { 
    digitalWrite(DIR3, HIGH);
    digitalWrite(DIR4, LOW);
    analogWrite(PWM_B, PWM*0.99);
    analogWrite(PWM_A, 0);
    while (TicksB < targetTicks) {
    }
  }

  // Stop motors
  analogWrite(PWM_A, 0);
  analogWrite(PWM_B, 0);
  Serial.println("Turn completed.");
}

//This void delimits each instruction.
//The Arduino knows that for each instruction it will receive 2 bytes.
void valuesread() {
  val = SerialBT.read();
  cnt++;
  v[cnt] = val;
  if (cnt == 2)
    cnt = 0;
}

//In this void the the 2 read values are assigned.
void processing() {
  int a = v[1];
  if (a == 1) {
    Kp = v[2];
  }
  if (a == 2) {
    multiP = v[2];
  }
  if (a == 3) {
    Ki = v[2];
  }
  if (a == 4) {
    multiI = v[2];
  }
  if (a == 5) {
    Kd = v[2];
  }
  if (a == 6) {
    multiD = v[2];
  }
  if (a == 7) {
    onoff = v[2];
  }
}

float lastError;
void robot_control(){
  static uint32_t lastControlTime = 0;
  uint32_t currentMillis = millis();
  int right_sensor = digitalRead(right_sensors);  // LOW = line detected
  int left_sensor = digitalRead(left_sensors);

  // Calculate error (-1 for left, 0 for center, 1 for right)
  int left_value = (left_sensor == LOW) ? 1 : 0;
  int right_value = (right_sensor == LOW) ? 1 : 0;
  int error = right_value - left_value;
  PID(error);
}


void PID(int error) {
  //error += (TicksA - TicksB);
  int P = error;
  int I = I + error;
  int D = error - lastError;
  lastError = error;
  Pvalue = (Kp/pow(10,multiP))*P;
  Ivalue = (Ki/pow(10,multiI))*I;
  Dvalue = (Kd/pow(10,multiD))*D;



  float correction = Pvalue + Ivalue + Dvalue;

  // Calculate motor speeds
  int leftSpeed = baseSpeed - correction;
  int rightSpeed = baseSpeed + correction;

  // Constrain speeds
  leftSpeed = constrain(leftSpeed, 0, 130);
  rightSpeed = constrain(rightSpeed, 0, 130);

  // Apply motor control
  digitalWrite(DIR1, HIGH);
  digitalWrite(DIR2, LOW);
  analogWrite(PWM_A, leftSpeed * 0.90);  // left motor

  digitalWrite(DIR3, HIGH);
  digitalWrite(DIR4, LOW);
  analogWrite(PWM_B, rightSpeed);  
}
