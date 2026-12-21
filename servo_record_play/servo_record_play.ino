// Limited servo playback test; RAM samples reset on power loss.
#include <Servo.h>
Servo actuator;
const byte BUTTONS[3] = {3, 4, 5};
const byte JOYSTICK = A0;
const unsigned int CAPACITY = 50;
const unsigned long INTERVAL = 200;
uint16_t samples[CAPACITY];
unsigned int count = 0, playIndex = 0;
enum Mode { STOPPED, RECORDING, PLAYING };
Mode mode = STOPPED;
bool lastReading[3] = {HIGH, HIGH, HIGH};
bool stable[3] = {HIGH, HIGH, HIGH};
unsigned long changedAt[3] = {0, 0, 0};
unsigned long lastSample = 0;

void printSample(char kind, unsigned int n, uint16_t value) {
    Serial.print(kind); Serial.print(' '); Serial.print(n); Serial.print(' '); Serial.println(value);
}
void handlePress(byte button, unsigned long now) {
    if (button == 0) { count = 0; mode = RECORDING; lastSample = now - INTERVAL; Serial.println("RECORD"); }
    if (button == 1) { mode = STOPPED; Serial.println("STOP"); }
    if (button == 2 && count > 0) { playIndex = 0; mode = PLAYING; lastSample = now - INTERVAL; Serial.println("PLAY"); }
    if (button == 2 && count == 0) { mode = STOPPED; Serial.println("EMPTY"); }
}
void scanButton(byte i, unsigned long now) {
    bool reading = digitalRead(BUTTONS[i]);
    if (reading != lastReading[i]) { changedAt[i] = now; lastReading[i] = reading; }
    if (reading != stable[i] && now - changedAt[i] >= 30) { stable[i] = reading; if (reading == LOW) handlePress(i, now); }
}
void recordStep(unsigned long now) {
    lastSample = now;
    samples[count] = analogRead(JOYSTICK);
    printSample('R', count, samples[count]);
    count++;
    if (count >= CAPACITY) { mode = STOPPED; Serial.println("FULL"); }
}
void playStep(unsigned long now) {
    lastSample = now;
    int angle = map(samples[playIndex], 0, 1023, 75, 105);
    actuator.write(angle);
    if (!actuator.attached()) actuator.attach(9);
    printSample('P', playIndex, samples[playIndex]);
    playIndex++;
    if (playIndex >= count) { mode = STOPPED; Serial.println("DONE"); }
}
void setup() {
    for (byte i = 0; i < 3; i++) pinMode(BUTTONS[i], INPUT_PULLUP);
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(9600);
    Serial.println("READY: RAM samples; servo playback on D9");
}
void loop() {
    unsigned long now = millis();
    for (byte i = 0; i < 3; i++) scanButton(i, now);
    if (mode == RECORDING && now - lastSample >= INTERVAL) recordStep(now);
    if (mode == PLAYING && now - lastSample >= INTERVAL) playStep(now);
    digitalWrite(LED_BUILTIN, (mode == RECORDING || (mode == PLAYING && (now / 500UL) % 2 == 0)) ? HIGH : LOW);
}