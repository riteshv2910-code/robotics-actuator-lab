const int X_PIN = A0;
const int Y_PIN = A1;
const int X_CENTER = 528;
const int Y_CENTER = 501;
const int DEAD_ZONE = 25;
const int SWITCH_PIN = 2;

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  int x = analogRead(X_PIN);
  int y = analogRead(Y_PIN);
  bool pressed = digitalRead(SWITCH_PIN) == LOW;
  int dx = x - X_CENTER;
  int dy = y - Y_CENTER;
  if (abs(dx) <= DEAD_ZONE) dx = 0;
  if (abs(dy) <= DEAD_ZONE) dy = 0;
  Serial.print("X: ");
  Serial.print(x);
  Serial.print(" Y: ");
  Serial.print(y);
  Serial.print(" DX: ");
  Serial.print(dx);
  Serial.print(" DY: ");
  Serial.print(dy);
  Serial.print(" SW: ");
  Serial.println(pressed ? "pressed" : "released");
  delay(200);
}