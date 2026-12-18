#include <SoftwareSerial.h>
#include <TinyGPS++.h>

const int TRIG = 9, ECHO = 10, BUZZER = 6, MOTOR = 5, SOS_BTN = 4;
const int ALERT_CM = 80;
const char PHONE[] = "+91XXXXXXXXXX";  // emergency contact

SoftwareSerial gpsSerial(2, 3);  // GPS TX -> pin 2
SoftwareSerial gsmSerial(7, 8);  // GSM TX -> pin 7, RX -> pin 8
TinyGPSPlus gps;

long readDistanceCm() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long d = pulseIn(ECHO, HIGH, 30000);
  return d == 0 ? -1 : d * 0.034 / 2;
}

void feedGps(unsigned long ms) {
  gpsSerial.listen();
  unsigned long t = millis();
  while (millis() - t < ms)
    while (gpsSerial.available()) gps.encode(gpsSerial.read());
}

void sendSOS() {
  feedGps(1000);
  gsmSerial.listen();
  gsmSerial.println("AT+CMGF=1"); delay(500);
  gsmSerial.print("AT+CMGS=\""); gsmSerial.print(PHONE); gsmSerial.println("\""); delay(500);
  gsmSerial.print("Emergency! I need help. Location: ");
  if (gps.location.isValid()) {
    gsmSerial.print("https://maps.google.com/?q=");
    gsmSerial.print(gps.location.lat(), 6);
    gsmSerial.print(",");
    gsmSerial.print(gps.location.lng(), 6);
  } else {
    gsmSerial.print("GPS not fixed");
  }
  gsmSerial.write(26);  // Ctrl+Z sends the SMS
  delay(3000);
}

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT); pinMode(MOTOR, OUTPUT);
  pinMode(SOS_BTN, INPUT_PULLUP);
  gpsSerial.begin(9600);
  gsmSerial.begin(9600);
}

void loop() {
  feedGps(50);
  long dist = readDistanceCm();

  if (dist > 0 && dist < ALERT_CM) {
    digitalWrite(BUZZER, HIGH); digitalWrite(MOTOR, HIGH);
    delay(map(dist, 0, ALERT_CM, 50, 400));  // closer = faster beeping
    digitalWrite(BUZZER, LOW);  digitalWrite(MOTOR, LOW);
    delay(map(dist, 0, ALERT_CM, 50, 400));
  }

  if (digitalRead(SOS_BTN) == LOW) {
    delay(50);  // debounce
    if (digitalRead(SOS_BTN) == LOW) sendSOS();
  }
}