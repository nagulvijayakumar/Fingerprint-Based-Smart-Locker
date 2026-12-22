#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pins ----------
SoftwareSerial mySerial(2, 3);          // sensor TX -> pin 2, sensor RX -> pin 3
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);
LiquidCrystal_I2C lcd(0x27, 16, 2);     // use 0x3F if the display stays blank

const int relayPin  = 7;
const int buzzerPin = 8;
const int greenLed  = 9;
const int redLed    = 10;

// ---------- Settings ----------
const int RELAY_ON  = LOW;              // swap LOW/HIGH if your relay works backwards
const int RELAY_OFF = HIGH;
const unsigned long UNLOCK_TIME = 5000; // lock stays open for 5 seconds

void setup() {
  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  digitalWrite(relayPin, RELAY_OFF);    // lock starts locked
  digitalWrite(buzzerPin, LOW);         // buzzer starts silent

  lcd.init();
  lcd.backlight();
  lcd.print("Fingerprint");
  lcd.setCursor(0, 1);
  lcd.print("Locker");
  delay(1500);

  finger.begin(57600);
  if (!finger.verifyPassword()) {
    lcd.clear();
    lcd.print("Sensor not found");
    Serial.println("Sensor not found");
    while (1) { delay(1); }
  }
  Serial.println("System ready");
  showReady();
}

void loop() {
  int id = getFingerprintID();
  if (id > 0) {
    accessGranted(id);
  } else if (id == -2) {
    accessDenied();
  }
  delay(100);
}

// ---------- Helper functions ----------
void beep(int times, int ms) {
  for (int i = 0; i < times; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(ms);
    digitalWrite(buzzerPin, LOW);
    delay(ms);
  }
}

void showReady() {
  lcd.clear();
  lcd.print("Place finger...");
  lcd.setCursor(0, 1);
  lcd.print("Locked");
}

// Returns: ID (1-127) on match, -2 if no match, 0 if no finger / bad scan
int getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return 0;
  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return 0;
  p = finger.fingerSearch();
  if (p == FINGERPRINT_OK) return finger.fingerID;
  if (p == FINGERPRINT_NOTFOUND) return -2;
  return 0;
}

void accessGranted(int id) {
  lcd.clear();
  lcd.print("Access Granted");
  lcd.setCursor(0, 1);
  lcd.print("Welcome, ID #");
  lcd.print(id);
  Serial.print("Access granted, ID #");
  Serial.print(id);
  Serial.print(", confidence ");
  Serial.println(finger.confidence);

  digitalWrite(greenLed, HIGH);          // green LED on, no buzzer here
  digitalWrite(relayPin, RELAY_ON);      // lock opens
  delay(UNLOCK_TIME);
  digitalWrite(relayPin, RELAY_OFF);     // lock closes
  digitalWrite(greenLed, LOW);

  lcd.clear();
  lcd.print("Locking...");
  Serial.println("Locked");
  delay(1000);
  showReady();
}

void accessDenied() {
  lcd.clear();
  lcd.print("Access Denied");
  lcd.setCursor(0, 1);
  lcd.print("Try again");
  Serial.println("Access denied");

  digitalWrite(redLed, HIGH);
  beep(3, 300);                          // buzzer sounds only for a wrong finger
  delay(1000);
  digitalWrite(redLed, LOW);
  showReady();
}