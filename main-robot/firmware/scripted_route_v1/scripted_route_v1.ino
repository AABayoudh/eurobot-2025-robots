// Main robot, Arduino Mega (Apr 2025): two steerable wheels (stepper steering, 1/32 microstep) + two encoder DC drive motors; scripted route: forward, wheels to 90° in 10° steps, sideways, back to 0°.

#define STEP_PIN_2 24
#define DIR_PIN_2 22
#define ENABLE_PIN_2 32

#define M0_PIN_2 30 
#define M1_PIN_2 28
#define M2_PIN_2 26

// first dc motor
#define PWM2 3
#define DIR2 21



//second stepper motor
#define STEP_PIN_3 25
#define DIR_PIN_3 23
#define ENABLE_PIN_3 33 

#define M0_PIN_3 31 
#define M1_PIN_3 29
#define M2_PIN_3 27

// second dc motor
#define PWM3 4
#define DIR3 34

#define STEP_ANGLE_DEFAULT 0.9
#define MAX_ANGLE 90
#define MIN_ANGLE 0

#define L 19
#define R 20

int CR=0,CL=0;
int currentAngle = 0;
int mode = 0;
float STEP_ANGLE = STEP_ANGLE_DEFAULT;

unsigned long lastPrintTime = 0;
const unsigned long printInterval = 2500;
  

int delay_time = 500;

void setup() {
  Serial.begin(9600);
  //first stpper
  pinMode(STEP_PIN_2, OUTPUT);
  pinMode(DIR_PIN_2, OUTPUT);
  pinMode(ENABLE_PIN_2, OUTPUT);

  pinMode(M0_PIN_2, OUTPUT);
  pinMode(M1_PIN_2, OUTPUT);
  pinMode(M2_PIN_2, OUTPUT);

  //second stpper
  pinMode(STEP_PIN_3, OUTPUT);
  pinMode(DIR_PIN_3, OUTPUT);
  pinMode(ENABLE_PIN_3, OUTPUT);

  pinMode(M0_PIN_3, OUTPUT);
  pinMode(M1_PIN_3, OUTPUT);
  pinMode(M2_PIN_3, OUTPUT);

  pinMode(PWM2,OUTPUT);
  pinMode(DIR2,OUTPUT);
  pinMode(PWM3,OUTPUT);
  pinMode(DIR3,OUTPUT);

  digitalWrite(M0_PIN_2, HIGH);
  digitalWrite(M1_PIN_2, LOW);
  digitalWrite(M2_PIN_2, LOW);

  digitalWrite(M0_PIN_3, HIGH);
  digitalWrite(M1_PIN_3, LOW);
  digitalWrite(M2_PIN_3, LOW);

  digitalWrite(ENABLE_PIN_2, LOW);
  digitalWrite(ENABLE_PIN_3, LOW);  

  digitalWrite(DIR_PIN_2, HIGH); 
  digitalWrite(DIR_PIN_3, HIGH);

  pinMode(R, INPUT_PULLUP);
  pinMode(L, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(R), EncoderIncR, RISING);
  attachInterrupt(digitalPinToInterrupt(L), EncoderIncL, RISING);

  Serial.println("Setup complete");
  
  delay(2000);
}

int pwm1 = 150;
int pwm2 = 120;
int i = 0;
void EncoderIncR() {
    CR++;
    if(CR==750&&i==0){
      pwm2=0;
    }
    if(CR==1750&&i==1){
      pwm2=0;
    }
    if(CR==3250&&i==2){
      pwm2=0;
    }
}

void EncoderIncL() {
    CL++;
    if(CL==750&&i==0){
      pwm1=0;
    }
    if(CL==1750&&i==2){
      pwm1=0;
    }
    if(CL==3250&&i==3){
      pwm1=0;
    }
}

int angle = 0;
int resolution = 32;
int direction = 1;

      



int a=0;
void loop() {
  pwm1+=(CR-CL);
  pwm2+=(CL-CR);
  if (i==0){
      mode=0;
      angle = 0;
      

    thirty_two_MicroStep();
    int real_angle = limit_angle(angle,currentAngle);
    int step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}

      if(CR>=750&&CL>=750)
      {
        i++;
      pwm1 = 0;
      pwm2 = 0;
      }
    }
    if (i==1){

      if(a==0)
      {
      angle = 10;   
      mode = 1;
      pwm1 = 0;
      pwm2 = 0;

thirty_two_MicroStep();
    int real_angle = limit_angle(angle,currentAngle);
    int step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}
          delay(100);
        angle = 20;
       thirty_two_MicroStep();
     real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);} 
          delay(100);
            angle = 30;
            thirty_two_MicroStep();
       real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}
          delay(100);
          angle = 40;
            thirty_two_MicroStep();
       real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}
          delay(100);
          angle = 50;
            thirty_two_MicroStep();
       real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}
          delay(100);
          angle = 60;
            thirty_two_MicroStep();
       real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}
          delay(100);
          angle = 70;
            thirty_two_MicroStep();
       real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}
          delay(100);
          angle = 80;
            thirty_two_MicroStep();
       real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}
          delay(100);
        angle = 90;
       thirty_two_MicroStep();
     real_angle = limit_angle(angle,currentAngle);
     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);} 
            
            angle = 90;
       pwm1 = 150;
      pwm2 = 120;
      a++;
    }         
thirty_two_MicroStep();
    int real_angle = limit_angle(angle,currentAngle);
int     step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);} 

      
      if((CR>=1750&&CL>=1750) )
      {
        i++;
      pwm1 = 120;
      pwm2 = 150;
      }
    }
    if (i==2){
      mode=0;
      angle = 0;


thirty_two_MicroStep();
    int real_angle = limit_angle(angle,currentAngle);
    int step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}


      
      if(CR>=3250&&CL>=3250)
      {
        i++;
      }
  }
    if (i==3){
      int angle = 0;
      int resolution = 32;
      mode = 0;
      int pwm1 = 0;
      int pwm2 = 0;
      int direction = 0;
      
      
thirty_two_MicroStep();
    int real_angle = limit_angle(angle,currentAngle);
    int step = converte_angleTostep(real_angle,STEP_ANGLE);
    if (rotateMotor(step,mode)){
          mouve_motors(pwm2,pwm1,direction);}



      i++;
    }
  else{
    digitalWrite(ENABLE_PIN_2, HIGH);
    digitalWrite(ENABLE_PIN_3, HIGH); }

    
         
    
  Serial.print("CR= ");
  Serial.print(CR);
  Serial.print("\t CL= ");
  Serial.println(CL);
  
}



int limit_angle(int command_angle, int &current_angle) {
    int output_angle = command_angle - current_angle; 

    
    int new_angle = current_angle + output_angle;

    if (new_angle > MAX_ANGLE) {
        output_angle = MAX_ANGLE - current_angle;
    } 
    else if (new_angle < MIN_ANGLE) {
        output_angle = MIN_ANGLE - current_angle;
    }

    current_angle += output_angle; 
    return output_angle; 
}
int converte_angleTostep(int angle,float STEP_ANGLE){
  return (angle*2)/STEP_ANGLE;
}
bool rotateMotor(int step,int mode) {
  int direction = step > 0 ? HIGH : LOW;

  analogWrite(PWM2,0);
  analogWrite(PWM3,0);

  if (mode == 0 || mode == 1){
    digitalWrite(ENABLE_PIN_2, LOW);
    digitalWrite(ENABLE_PIN_3, LOW);

    digitalWrite(DIR_PIN_2, direction); 
    digitalWrite(DIR_PIN_3, direction); 
    
    step = abs(step);

    for (int i=0;i < step; i++){
      digitalWrite(STEP_PIN_2, HIGH);
      digitalWrite(STEP_PIN_3, HIGH);
      delayMicroseconds(delay_time);
      digitalWrite(STEP_PIN_2, LOW);
      digitalWrite(STEP_PIN_3, LOW);
      delayMicroseconds(delay_time);
    }
    digitalWrite(ENABLE_PIN_2, LOW);
    digitalWrite(ENABLE_PIN_3, LOW); 
    return true;
  }
  else{
    digitalWrite(ENABLE_PIN_2, LOW);
    digitalWrite(ENABLE_PIN_3, LOW); 
  }
  
}

void mouve_motors(int speed1,int speed2,int dir){
  if (mode == 0){
    if (dir == 0){
    digitalWrite(DIR2,HIGH);
    digitalWrite(DIR3,LOW);
    }
    else if (dir == 1){
      digitalWrite(DIR2,LOW);
      digitalWrite(DIR3,HIGH);
    }
    analogWrite(PWM2,speed1);
    analogWrite(PWM3,speed2);
  }

  else if (mode == 1){
    if (dir == 0){
    digitalWrite(DIR2,LOW);
    digitalWrite(DIR3,LOW);
    }
    else if (dir == 1){
      digitalWrite(DIR2,HIGH);
      digitalWrite(DIR3,HIGH);
    }
    analogWrite(PWM2,speed1);
    analogWrite(PWM3,speed2);
  }
  else if (mode == 2){
    if (dir == 0){
    digitalWrite(DIR2,LOW);
    digitalWrite(DIR3,LOW);
    }
    else if (dir == 1){
      digitalWrite(DIR2,HIGH);
      digitalWrite(DIR3,HIGH);  
    }
    analogWrite(PWM2,speed1);
    analogWrite(PWM3,speed2);
  }
  else if (mode == 3){
    if (dir == 10){
    digitalWrite(DIR2,LOW);
    digitalWrite(DIR3,HIGH);
    analogWrite(PWM2,speed1);
    analogWrite(PWM3,0);
    }
    else if (dir == 11){
    digitalWrite(DIR2,HIGH);
    digitalWrite(DIR3,LOW);
    analogWrite(PWM2,speed1);
    analogWrite(PWM3,0);
    }
    else if (dir == 20){
    digitalWrite(DIR2,LOW);
    digitalWrite(DIR3,HIGH);
    analogWrite(PWM2,0);
    analogWrite(PWM3,speed2);
    }
    else if (dir == 21){
    digitalWrite(DIR2,HIGH);
    digitalWrite(DIR3,LOW);
    analogWrite(PWM2,0);
    analogWrite(PWM3,speed2);
    }
  }
}

void no_MicroStep(){
  digitalWrite(M0_PIN_2, LOW);
  digitalWrite(M1_PIN_2, LOW);
  digitalWrite(M2_PIN_2, LOW);

  digitalWrite(M0_PIN_3, LOW);
  digitalWrite(M1_PIN_3, LOW);
  digitalWrite(M2_PIN_3, LOW);
  STEP_ANGLE = 1.8;
}

// Set 2 microsteps (Half Step)
void two_MicroStep(){
  digitalWrite(M0_PIN_2, HIGH);
  digitalWrite(M1_PIN_2, LOW);
  digitalWrite(M2_PIN_2, LOW);

  digitalWrite(M0_PIN_3, HIGH);
  digitalWrite(M1_PIN_3, LOW);
  digitalWrite(M2_PIN_3, LOW);
  STEP_ANGLE = 0.9;
}

// Set 4 microsteps
void for_MicroStep(){
  digitalWrite(M0_PIN_2, LOW);
  digitalWrite(M1_PIN_2, HIGH);
  digitalWrite(M2_PIN_2, LOW);

  digitalWrite(M0_PIN_3, LOW);
  digitalWrite(M1_PIN_3, HIGH);
  digitalWrite(M2_PIN_3, LOW);
  STEP_ANGLE = 0.45;
}

// Set 8 microsteps
void eight_MicroStep(){
  digitalWrite(M0_PIN_2, HIGH);
  digitalWrite(M1_PIN_2, HIGH);
  digitalWrite(M2_PIN_2, LOW);

  digitalWrite(M0_PIN_3, HIGH);
  digitalWrite(M1_PIN_3, HIGH);
  digitalWrite(M2_PIN_3, LOW);
  STEP_ANGLE = 0.225; 
}

// Set 16 microsteps
void sextyne_MicroStep(){
  digitalWrite(M0_PIN_2, LOW);
  digitalWrite(M1_PIN_2, LOW);
  digitalWrite(M2_PIN_2, HIGH);

  digitalWrite(M0_PIN_3, LOW);
  digitalWrite(M1_PIN_3, LOW);
  digitalWrite(M2_PIN_3, HIGH);
  STEP_ANGLE = 0.1125; 
}

// Set 32 microsteps
void thirty_two_MicroStep(){
  digitalWrite(M0_PIN_2, HIGH);
  digitalWrite(M1_PIN_2, HIGH);
  digitalWrite(M2_PIN_2, HIGH);

  digitalWrite(M0_PIN_3, HIGH);
  digitalWrite(M1_PIN_3, HIGH);
  digitalWrite(M2_PIN_3, HIGH);
  STEP_ANGLE = 0.05625; 
}
