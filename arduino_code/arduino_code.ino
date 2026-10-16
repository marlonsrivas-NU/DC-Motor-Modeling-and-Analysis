const int Led1 = 5;
const int Led2 = 6;
const int Led3 = 7;

void setup() {
  pinMode(Led1, OUTPUT);
  pinMode(Led2, OUTPUT);
  pinMode(Led3, OUTPUT);

  Serial.begin(115200);
}

void loop() {
  digitalWrite(Led1, HIGH);
  delay(50);
  digitalWrite(Led1, LOW);
  delay(50);

}