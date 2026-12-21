const byte BUTTONS[] = {3, 4, 5};
enum Mode { STOPPED, RECORDING, PLAYING };
Mode mode = STOPPED;
bool lastReading[3] = {HIGH, HIGH, HIGH};
bool stable[3] = {HIGH, HIGH, HIGH};
unsigned long changedAt[3] = {0, 0, 0};
void setMode(Mode next) {
    mode = next;
    if (mode == RECORDING) Serial.println("RECORD: indicator test only");
    else if (mode == PLAYING) Serial.println("PLAY: indicator test only");
    else Serial.println("STOP");
}
void setup() {
    for (byte i = 0; i < 3; i++) pinMode(BUTTONS[i], INPUT_PULLUP);
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(9600);
    setMode(STOPPED);
}
void loop() {
    unsigned long now = millis();
    for (byte i = 0; i < 3; i++) {
        bool reading = digitalRead(BUTTONS[i]);
        if (reading != lastReading[i]) { changedAt[i] = now; lastReading[i] = reading; }
        if (reading != stable[i] && now - changedAt[i] >= 30) {
            stable[i] = reading;
            if (reading == LOW) setMode(i == 0 ? RECORDING : (i == 1 ? STOPPED : PLAYING));
        }
    }
    digitalWrite(LED_BUILTIN, (mode == RECORDING || (mode == PLAYING && (now / 500UL) % 2 == 0)) ? HIGH : LOW);
}