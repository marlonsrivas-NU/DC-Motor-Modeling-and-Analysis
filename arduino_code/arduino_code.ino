//Digital Pins
const int channels_en = 11; // Pin1 on L293D

const int driver_1A_in = 10;  // Pin2 on L293D Channel A input
const int driver_2A_in = 9;  // Pin7 on L293D Channel B input

const int encoderA = 2;
const int encoderB = 3;

const int CPR = 48;
const int CPR2 = 24;
long total_rev = 0;

//Analog pins
const int potentiometer = A0; 

volatile long motorPosition = 0;
int prev_rev = 0;

unsigned long prev_ms = 0;
int interval = 1000; // measure every second 

float ang_velocity = 0; 

float prev_theta = 0;
float temp_theta = 0;  


void updateMotorPosition(){
  if(digitalRead(encoderA) != digitalRead(encoderB)){

    motorPosition++;

  }else{

    motorPosition--;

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
  
  attachInterrupt(digitalPinToInterrupt(encoderA), updateMotorPosition, CHANGE);

}

int enable = 1;
int driver1A = 1;
int driver2A = 0;

void loop() {

analogWrite(channels_en,enable);
digitalWrite(driver_1A_in,driver1A);
digitalWrite(driver_2A_in,driver2A);

int value = analogRead(potentiometer);
int potentiometer_pwm = map(value, 0, 1023, 0, 255);

int encA = digitalRead(encoderA);
int encB = digitalRead(encoderB);

enable = potentiometer_pwm; 

noInterrupts();
long motorpos_copy = motorPosition;
interrupts();

int current_rev = motorpos_copy / 24;

if (current_rev != prev_rev){
  total_rev++;
  prev_rev = current_rev; 
}
  
//Serial.print("motorpos: ");
//Serial.println(motorpos_copy);
//Serial.println("");

//find motor change in angle

float delta_theta = ((float(motorpos_copy)/CPR2)*360); //change in angle in degrees

unsigned long current_ms = millis(); //Current time im ms

//Serial.println(current_ms);

if (current_ms-prev_ms >= interval){ //check every second

  prev_ms = current_ms; 

  temp_theta = delta_theta - prev_theta;

  //check is over 1 second
  ang_velocity = temp_theta; 

  prev_theta = delta_theta; 

  Serial.print("motorpos: ");
  Serial.println(motorpos_copy);
  Serial.print("Angular vel: ");
  Serial.println(ang_velocity);
  Serial.println("");
}

 if (ang_velocity == 0.00) {
    motorPosition = 0; 
 }

}


//Serial.print("velocity: ");
//Serial.println(enable);

//Read Motor Encoders
//Serial.print("Reading Encoder A: ");
//Serial.println(encA);
//Serial.print("Reading Encoder B: ");
//Serial.println(encB);

