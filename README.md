\# Smart Blind Stick



An Arduino-based assistive device for visually impaired people that detects obstacles and can send an emergency SMS with the user's location.



\## Hardware

\- Arduino Uno

\- HC-SR04 ultrasonic sensor (TRIG: D9, ECHO: D10)

\- GPS module (TX to D2)

\- GSM module (TX to D7, RX to D8)

\- Buzzer (D6) and vibration motor (D5)

\- SOS push button (D4)



\## How it works

The ultrasonic sensor measures the distance to obstacles. If something is closer than 80 cm, the buzzer and vibration motor turn on, and they pulse faster as the obstacle gets closer. When the SOS button is pressed, the GSM module sends an SMS containing a Google Maps link built from the GPS coordinates.



\## Setup

1\. Install the TinyGPSPlus library in the Arduino IDE.

2\. Open `blind\_stick.ino` and set the emergency phone number in `PHONE`.

3\. Connect the modules as listed above, select your board and port, and upload.



\## Demo





