# Robotics Actuator Lab: Arduino record and replay

This prototype records one joystick axis on an Arduino Uno, replays the samples through a servo, and displays serial status and samples in a Windows dashboard. The dashboard can save the recording it receives to CSV.

## Contents

The integrated sketch is in servo_record_play/servo_record_play.ino. dashboard.py is the PC monitor and CSV exporter. Other sketch folders contain incremental tests.

## Hardware and wiring

The tested setup used an Uno, joystick module, three momentary buttons, a small servo, breadboard and jumpers. Disconnect power and verify connections before wiring.

Connect the joystick axis output to A0, VCC to 5V and GND to GND. Connect the Record, Stop and Play buttons to D3, D4 and D5 respectively, each switching its pin to GND. The sketch uses INPUT_PULLUP.

Servo signal goes to D9; use a suitably rated regulated 5V supply and a common ground with the Uno. The prototype used a brief unloaded USB-powered test. Do not connect an unverified 9V source directly to the servo.

## Photos

These photos show earlier wiring and servo tests, not the complete final record/play wiring. Use the connections above rather than the photos as a wiring diagram.

![Earlier servo test](images/servo-test.jpeg)

![Earlier Uno wiring test](images/uno-wiring-test.jpeg)

## Upload and use

Open servo_record_play.ino in the Arduino IDE with the Servo library available. Select Arduino Uno and the detected port, verify and upload. Serial runs at 9600 baud. Close other serial monitors before connecting the dashboard.

Press D3 to replace the previous capture and record A0 every 200 ms. Press D4 to stop, or recording stops at 50 samples. Press D5 to play the stored samples; Play on an empty buffer reports EMPTY.

Playback maps raw 0–1023 to 75–105 degrees. The servo attaches on the first Play and holds the last commanded angle after Stop or DONE while powered. Keep the shaft clear; stop power if it stalls, buzzes continuously or the board resets.

Samples live only in Arduino RAM. Reset or power loss clears them, and opening a serial connection may reset the Uno. The serial stream includes RECORD, STOP, FULL, PLAY, DONE and lines such as R 0 523 or P 0 523.

## Windows dashboard and CSV

Run dashboard.py with Python and Tk on Windows (for example, python dashboard.py from the project folder). The program calls Arduino IDE's bundled arduino-cli.exe under %LOCALAPPDATA%/Programs/Arduino IDE/resources/app/lib/backend/resources; adjust the CLI path in the script if the IDE is installed elsewhere.

Enter the Uno's port (COM3 was used in the test), click Connect, then use the physical buttons. The dashboard shows mode, count, latest value, a raw-value bar and serial log; it does not itself command recording or playback.

Click Save CSV after recording. The file has sample_index and raw_value columns. Only R samples received while the dashboard is connected are saved; a new RECORD clears its captured set. Save before recording again or closing the app.

## Verification

On the Uno, a 42-sample known-pattern recording replayed matching serial values through DONE; the user reported the servo moving in both directions. Dashboard recording, playback status and a 50-row CSV export were observed. Physical accuracy and load performance were not measured.