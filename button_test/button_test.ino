const int buttonPin = 3;
void setup() {
  Serial.begin(9600);
  pinMode(buttonPin, INPUT_PULLUP);
}
void loop() {
  Serial.println(digitalRead(buttonPin) == HIGH ? "HIGH" : "LOW");
  delay(250);
}