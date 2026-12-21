const byte BUTTON_1 = 3;
const byte BUTTON_2 = 4;
const byte BUTTON_3 = 5;

void setup() {
    pinMode(BUTTON_1, INPUT_PULLUP);
    pinMode(BUTTON_2, INPUT_PULLUP);
    pinMode(BUTTON_3, INPUT_PULLUP);
    Serial.begin(9600);
}

void loop() {
    Serial.print("D3: ");
    Serial.print(digitalRead(BUTTON_1) == HIGH ? "HIGH" : "LOW");
    Serial.print("  D4: ");
    Serial.print(digitalRead(BUTTON_2) == HIGH ? "HIGH" : "LOW");
    Serial.print("  D5: ");
    Serial.println(digitalRead(BUTTON_3) == HIGH ? "HIGH" : "LOW");
    delay(250);
}