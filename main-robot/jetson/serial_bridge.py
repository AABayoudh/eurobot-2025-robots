"""Jetson Nano side of the Eurobot 2025 main robot (draft, April 2025).

Reads both wheel encoders on Jetson GPIO, runs a speed PID per wheel and sends
drive commands to the Arduino Mega over USB serial in the form
    "angle,mode#pwm1!pwm2?direction\n"
(angle = steering angle of the wheels, mode 0 straight / 1 sideways / 2 spin / 3 arc).
"""
import time
#import RPi.GPIO as GPIO
import Jetson.GPIO as GPIO
import serial.tools.list_ports 

ports = serial.tools.list_ports.comports()
serialInst = serial.Serial()
serialInst.baudrate = 9600
serialInst.port = "/dev/ttyUSB0"
serialInst.open()

global CR,CL
CR = 0
CL = 0

R = 17  
L = 27  

PPR = 11  # Pulses per revolution
WHEEL_DIAMETER = 65  # mm
WHEEL_CIRCUMFERENCE = 3.1416 * WHEEL_DIAMETER  # C = D

global angle,pwm1,pwm2,mode,direction  


angle = 0   
pwm1= 0
pwm2= 0
mode = 0
direction = 1


etape=0
distance=0


Kp = 2.0
Ki = 0.1
Kd = 0.5

integral_left = 0
integral_right = 0
previous_error_left = 0
previous_error_right = 0

def calculate_speed(pulse_count, time_elapsed):
    return (pulse_count / PPR) * WHEEL_CIRCUMFERENCE / time_elapsed  # mm/s

def pid_control(target_speed, current_speed, integral, previous_error):
    error = target_speed - current_speed
    integral += error * 0.01  # Integral term
    derivative = (error - previous_error) / 0.01  # Derivative term
    output = Kp * error + Ki * integral + Kd * derivative
    return max(0, min(200, output)), integral, error  # Keep output between 0-100%

def Rencoder(channel):
    global CR
    CR += 1

def Lencoder(channel):
    global CL
    CL += 1
    

def stop():
    angle = 0   
    pwm1= 0
    pwm2= 0
    mode = 0
    direction = 1
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))

def go(pwm1=150,pwm2=150):
    angle = 0   
    mode = 0
    direction = 1
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))

def behind(pwm1=150,pwm2=150):
    angle = 0   
    mode = 0
    direction = 0
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))

def right(pwm1=150,pwm2=150):
    angle = 90   
    mode = 1
    direction = 1
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))

def left(pwm1=150,pwm2=150):
    angle = 90   
    mode = 1
    direction = 0
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))

def arcRightLteli(pwm2=180):
    angle = 0
    pwm1=0   
    mode = 3
    direction = 11
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))    

def arcLeftLteli(pwm1=180):
    angle = 0
    pwm2=0   
    mode = 3
    direction = 21
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))  

def arcRightOnward(pwm2=180):
    angle = 0
    pwm1=0   
    mode = 3
    direction = 10
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))    
    
def arcLeftOnward(pwm1=180):
    angle = 0
    pwm2=0   
    mode = 3
    direction = 20
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))

def TurnRight(pwm1=150,pwm2=150):
    angle = 0   
    mode = 2
    direction = 1
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))

def TurnLeft(pwm1=150,pwm2=150):
    angle = 0   
    mode = 2
    direction = 0
    data = f"{angle},{mode}#{pwm1}!{pwm2}?{direction}\n"
    serialInst.write(data.encode('utf-8'))    



GPIO.setwarnings(True)
GPIO.setmode(GPIO.BCM)
GPIO.setup(R, GPIO.IN, pull_up_down=GPIO.PUD_UP)
GPIO.setup(L, GPIO.IN, pull_up_down=GPIO.PUD_UP)
GPIO.add_event_detect(R, GPIO.BOTH, callback=Rencoder)
GPIO.add_event_detect(L, GPIO.BOTH, callback=Lencoder)    


last_time = time.time()
go()
while True:
    current_time = time.time()
    time_elapsed = current_time - last_time
    last_time = current_time

        # Calculate distance traveled
    left_distance = (CL / PPR) * WHEEL_CIRCUMFERENCE
    right_distance = (CR / PPR) * WHEEL_CIRCUMFERENCE

        # Check if we've reached the target
    if left_distance >= 750 or right_distance >= 750:
        stop()
        break

        # Calculate speed
    speed_left = calculate_speed(CL, time_elapsed)
    speed_right = calculate_speed(CR, time_elapsed)

        # Use PID to correct speed
    target_speed = 50  # Target speed in mm/s (adjust as needed)
    pid_output_left, integral_left, previous_error_left = pid_control(target_speed, speed_left, integral_left, previous_error_left)
    pid_output_right, integral_right, previous_error_right = pid_control(target_speed, speed_right, integral_right, previous_error_right)

        # Set motor speed dynamically
    go(pid_output_left, pid_output_right)

        # Reset pulse counts for next loop
    CL = 0
    CR = 0

    time.sleep(0.01) 
    
    ##distance=readDistance();    

  ##  if(etape ==0):
   #     goback()
   #     stop()
   #    sleep(300)
        
  #  if(distance==8 and etape ==0):
  #      etape=1
   #     go()
#
   # if(distance==120 and etape ==1):
   #     turnright()
         
        #turncameraon()
        #correctionfunction()
        #turnfrontweel()
        
  #      etape=2
    
   # if(distance==139 and etape ==2):
    #    stop()
    #    sleep(500)
    #    turntowardsback()
    #    etape=3

   # if(distance==229 and etape ==3):
   #     stop()
