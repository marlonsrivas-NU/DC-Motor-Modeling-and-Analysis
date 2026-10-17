//Digital Pins
const int channels_en = 11; // Pin1 on L293D

const int driver_1A_in = 10;  // Pin2 on L293D Channel A input
const int driver_2A_in = 9;  // Pin7 on L293D Channel B input

const int encoderA_out = 2;
const int encoderB_out = 3;

//Analog pins
const int potentiometer = A0; 


void setup() {
  
  Serial.begin(115200);
  
  pinMode(channels_en, OUTPUT);
  pinMode(driver_1A_in, OUTPUT);
  pinMode(driver_2A_in, OUTPUT);

  pinMode(encoderA_out,  INPUT);
  pinMode(encoderB_out,  INPUT);

  pinMode(potentiometer, INPUT);
  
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
int encA = digitalRead(encoderA_out);
int encB = digitalRead(encoderB_out);

enable = potentiometer_pwm; 
Serial.print("velocity: ");
Serial.println(enable);

Serial.print("Reading Encoder A: ");
Serial.println(encA);
Serial.print("Reading Encoder B: ");
Serial.println(encB);

Serial.println("");
delay(100);




//Control Direction with Potentiometer

//rotate left or right
// if (value >= 512 && enable == 0){
//   Serial.print("Left: ");
//   Serial.println(value);
//   delay(100); 
//
//   driver1A = 0;
//   driver2A = 1;
//
// }else{
//   Serial.print("Right: ");
//   Serial.println(value);
//   delay(100); 
//
//   driver1A = 1;
//   driver2A = 0;
// }

}