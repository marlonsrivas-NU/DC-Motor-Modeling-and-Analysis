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


  int enable   = 1;
  //int driver1A = 1;
  //int driver2A = 0;

}


void loop() {

//analogWrite(channels_en,enable);

//potentiometer input
int value = analogRead(potentiometer);
int potentiometer_pwm = map(value, 0, 1023, 0, 255);

//Encoder readings
int encA = digitalRead(encoderA);
int encB = digitalRead(encoderB);



int enable = potentiometer_pwm; 
analogWrite(channels_en,128);
Serial.print("Potentiometer value: ");
Serial.println(enable);

if (enable < 128)
{ 
  Serial.println("Left");
  int driver1A = 1;
  int driver2A = 0;
  digitalWrite(driver_1A_in,driver1A);
  digitalWrite(driver_2A_in,driver2A);

}else{

  Serial.println("Right");
  int driver1A = 0;
  int driver2A = 1;
  digitalWrite(driver_1A_in,driver1A);
  digitalWrite(driver_2A_in,driver2A);
}


noInterrupts();
long motorpos_copy = motorPosition;
interrupts();

int current_rev = motorpos_copy / CPR;

if (current_rev != prev_rev){
      total_rev++;
      prev_rev = current_rev;
}

//find motor change in angle
float delta_theta = ((float(motorpos_copy)/CPR)*360); // gearbox shaft displacement
unsigned long current_ms = millis(); //Current time im ms

if (current_ms-prev_ms >= interval && stop == 0){ //check every 0.01 seconds

  delta_time = float(current_ms - prev_ms)/1000; //convert ms to seconds 
  prev_ms = current_ms; 
  temp_theta = delta_theta - prev_theta; 
  ang_velocity = (60*temp_theta)/(delta_time*360); //check is over 0.01 second and converting to RPM
  prev_theta = delta_theta; 

  time = time + delta_time; 
  Serial.print("Current time: ");
  Serial.println(time); //time in seconds
  Serial.print("motorpos: ");
  Serial.println(motorpos_copy);
  Serial.print("Angular vel: ");
  Serial.println(ang_velocity);
  Serial.println("");
}

  //safely reset angular velocity if motor stopped
 if (ang_velocity == 0.00) {
    noInterrupts();
    motorPosition = 0;
    interrupts();

    delta_theta = 0;
    prev_theta = 0; 
    ang_velocity = 0.00;
 }

 if(ang_velocity > 21.00){
    stop = 1; 
 }

}


