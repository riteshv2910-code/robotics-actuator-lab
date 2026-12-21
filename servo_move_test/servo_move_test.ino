#include <Servo.h>

Servo actuator;
const int SERVO_PIN = 9;
const int MIN_ANGLE = 75;
const int MAX_ANGLE = 105;
int angle = 90;

void moveTo(int target) {
        target = constrain(target, MIN_ANGLE, MAX_ANGLE);
        while (angle != target) {
                angle += (target > angle) ? 1 : -1;
                actuator.write(angle);
                delay(80);

        }
}

void setup() {
    actuator.write(angle);
    actuator.attach(SERVO_PIN);
    delay(2000);
    moveTo(MIN_ANGLE);
    delay(1000);
    moveTo(MAX_ANGLE);
    delay(1000);
    moveTo(90);
    delay(1000);
    actuator.detach();

}

void loop() {}