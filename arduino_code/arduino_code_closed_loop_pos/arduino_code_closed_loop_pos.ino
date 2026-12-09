#include <Arduino.h>

//Digital Pins
const int channels_en = 11; // Pin1 on L293D

const int driver_1A_in = 10;  // Pin2 on L293D Channel A input
const int driver_2A_in = 9;  // Pin7 on L293D Channel B input

const int encoderA = 2;
const int encoderB = 3;

const float CPR = 8245.92; //using pololu 172:1 and 48 CPR
long total_rev = 0;

//Analog pins
const int potentiometer = A0; 

volatile long motorPosition = 0;
int prev_rev = 0;

unsigned long prev_ms = 0;
int interval = 10; // measure every 10 ms 
float delta_time = 0; 
int motor_direction = 1;
int initial_motor_direction = 1;

float ang_velocity = 0; 

float prev_theta = 0;
float temp_theta = 0;  

float time = 0;

int stop = 0; 

const float kp = 8.0f;  


void updateMotorPositionA(){

  if(digitalRead(encoderA) != digitalRead(encoderB)){
    motorPosition++;
  }else{
    motorPosition--;
  }
}

void updateMotorPositionB(){
  if(digitalRead(encoderA) != digitalRead(encoderB)){
    motorPosition--;
  }else{
    motorPosition++;
  }
}


void setup() {
  
  Serial.begin(115200);
  
  pinMode(channels_en, OUTPUT);
  pinMode(driver_1A_in, OUTPUT);
  pinMode(driver_2A_in, OUTPUT);

  pinMode(encoderA,  INPUT);
  pinMode(encoderB,  INPUT);

  pinMode(potentiometer, INPUT);
  
  attachInterrupt(digitalPinToInterrupt(encoderA), updateMotorPositionA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoderB), updateMotorPositionB, CHANGE);

  // Start the motor with PWM disabled
  analogWrite(channels_en,0);

}


void loop() {

//analogWrite(channels_en,enable);

//potentiometer input
int value = analogRead(potentiometer);
float pos_ref = (360.0f/1023.0f)*value;

noInterrupts();
long motorpos_copy = motorPosition;
interrupts();



float pos_actual = float(motorpos_copy * (360.0f/CPR));

float pos_error = pos_ref - pos_actual;

float control_signal = pos_error * kp;

if ( control_signal > 0){ 
  //Serial.println("Left");
  int driver1A = 1;
  int driver2A = 0;
  digitalWrite(driver_1A_in,driver1A);
  digitalWrite(driver_2A_in,driver2A);
}else{
  //Serial.println("Right");
  int driver1A = 0;
  int driver2A = 1;
  digitalWrite(driver_1A_in,driver1A);
  digitalWrite(driver_2A_in,driver2A);
}

int pwm = constrain((int)fabs(control_signal),0,255); 

if (fabs(pos_error) < 5.0f){

  pwm = 0; 

}

// move the motor with PWM
analogWrite(channels_en,pwm);



Serial.print("Target: ");
Serial.print(pos_ref);

Serial.print(" | Actual: ");
Serial.print(pos_actual);

Serial.print(" | Error: ");
Serial.print(pos_error);

Serial.print(" | PWM: ");
Serial.println(pwm);


delay(10);

}


