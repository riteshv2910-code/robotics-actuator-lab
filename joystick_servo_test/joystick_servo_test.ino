#include <Servo.h>

Servo joystickServo;
void setup() { joystickServo.attach(9); }
void loop() { joystickServo.write(map(analogRead(A0), 0, 1023, 10, 170)); delay(20); }