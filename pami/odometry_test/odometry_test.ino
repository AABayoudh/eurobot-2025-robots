// Odometry test (ESP32, Apr 2025): mm-to-ticks conversion, encoder-balanced straight moves and in-place turns.

// By Bayoudh Amen Allah 2025 - PAMI odometry test
//======================================================================
#define right_speed 33
#define right1 25
#define right2 26

#define left_speed 12
#define left1 14
#define left2 27

#define L 19
#define R 20

volatile long countA = 0;
volatile long countB = 0;

void countEncoderA() {
  countA++;
}

void countEncoderB() {
  countB++;
}

void setup() {

 pinMode(right_speed,OUTPUT);
  pinMode(right1,OUTPUT);
  pinMode(right2,OUTPUT);
  pinMode(left_speed,OUTPUT);
  pinMode(left1,OUTPUT);
  pinMode(left2,OUTPUT);
   digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
  analogWrite(right_speed, 0);
  analogWrite(left_speed, 0);
  pinMode(R, INPUT_PULLUP);
  pinMode(L, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(R), countEncoderA, RISING);
  attachInterrupt(digitalPinToInterrupt(L), countEncoderB, RISING);

 
  Serial.begin(9600);
}

void go()
{
  analogWrite(right_speed, 120);
  analogWrite(left_speed, 120);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void right()
{
  analogWrite(right_speed, 100);
  analogWrite(left_speed, 100);
  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void left()
{
  analogWrite(right_speed, 100);
  analogWrite(left_speed, 100);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void slweep()
{
  analogWrite(right_speed, 0);
  analogWrite(left_speed, 0);
  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
}


void moveForward(long targetTicks) {
  countA = 0;
  countB = 0;

  go();

  while ((countA + countB) / 2 < targetTicks) {
    // Simple encoder balancing logic
    if (countA > countB + 2) analogWrite(right_speed, 110);
    else if (countB > countA + 2) analogWrite(left_speed, 110);
    else {
      analogWrite(right_speed, 120);
      analogWrite(left_speed, 120);
    }
  }

  // Stop motors
      analogWrite(right_speed, 0);
      analogWrite(left_speed, 0);
}



void turnRight(long turnTicks) {
  countA = 0;
  countB = 0;

  // One wheel forward, other backward
  right();

  while ((countA + countB) / 2 < turnTicks);

  analogWrite(right_speed, 0);
      analogWrite(left_speed, 0);
}


long mmToTicks(float mm) {
  return mm / 18.56;
}


void loop() {
  go();
 // left();
 // right();
  //slweep();
  /*
moveForward(mmToTicks(750));
  delay(500);
  turnRight(mmToTicks(130)); // You’ll calibrate this value
  delay(500);
  moveForward(mmToTicks(800));
  delay(500);
  turnRight(mmToTicks(130)); // Return to original orientation
  delay(500);
  moveForward(mmToTicks(1100));
  
  while(1); // stop execution
    */

}
