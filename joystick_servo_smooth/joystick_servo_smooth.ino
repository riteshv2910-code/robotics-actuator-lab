#include <Servo.h>

Servo joystickServo;
const int X_CENTER = 528;
const int DEAD_ZONE = 25;
int currentAngle = 90;

void setup() {
  joystickServo.write(currentAngle);
  joystickServo.attach(9);
}
void loop() {
  int raw = analogRead(A0);
  int target = 90;
  if (raw < X_CENTER - DEAD_ZONE) target = map(raw, 0, X_CENTER - DEAD_ZONE, 10, 90);
  else if (raw > X_CENTER + DEAD_ZONE) target = map(raw, X_CENTER + DEAD_ZONE, 1023, 90, 170);
  currentAngle += constrain(target - currentAngle, -1, 1);
  joystickServo.write(currentAngle);
  delay(20);
}