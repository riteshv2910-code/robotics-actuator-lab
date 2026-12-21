#include <Servo.h>
Servo servo;
void setup() {
  servo.write(90);
  servo.attach(9);
}
void loop() {}