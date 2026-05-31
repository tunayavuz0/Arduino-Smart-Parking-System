#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

/*
  Project Name: Smart Parking System with LCD and Buzzer

  Project Description:
  This project is an Arduino-based smart parking system designed to control
  the entry and exit of vehicles in a parking area. The system uses two
  ultrasonic sensors to detect vehicles at the entrance and exit points.
  A servo motor is used as a gate barrier that opens and closes automatically
  when a vehicle is detected.

  The LCD is used to display important system information such as welcome
  messages, available parking slot count, entry/exit detection, gate status,
  and parking full warning messages. The buzzer is used as a notification
  component and gives an audible alert when a vehicle is detected and the
  gate is about to open.

  In this system, the number of available parking slots is updated
  automatically whenever a car enters or leaves the parking area.
*/

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myservo;

const int trigPin1 = 6;   // Entry sensor TRIG
const int echoPin1 = 5;   // Entry sensor ECHO
const int trigPin2 = 8;   // Exit sensor TRIG
const int echoPin2 = 9;   // Exit sensor ECHO

const int buzzerPin = 3;  // Buzzer +

const int maxSlot = 4;
int Slot = 4;

int flag1 = 0;
int flag2 = 0;

const int distanceThreshold = 10;

const int gateClosedPos = 0;
const int gateOpenPos = 100;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  myservo.attach(2);
  myservo.write(gateClosedPos);

  lcd.setCursor(0, 0);
  lcd.print("ARDUINO");
  lcd.setCursor(0, 1);
  lcd.print("PARKING SYSTEM");// Startup message shown on LCD
  delay(2000);
  lcd.clear();
}
// This function measures the distance using the ultrasonic sensor
long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.034 / 2;
}
// This function moves the servo motor smoothly between two positions
void smoothServoMove(int startPos, int endPos) {
  int step = (startPos < endPos) ? 1 : -1;

  for (int pos = startPos; pos != endPos; pos += step) {
    myservo.write(pos);
    delay(5);
  }

  myservo.write(endPos);
}
// This function makes the buzzer beep two times when a vehicle is detected
void beepBuzzerTwice() {
  digitalWrite(buzzerPin, HIGH);
  delay(120);
  digitalWrite(buzzerPin, LOW);
  delay(120);

  digitalWrite(buzzerPin, HIGH);
  delay(120);
  digitalWrite(buzzerPin, LOW);
}
// This function displays the main parking screen and available slot count on LCD
void showMainScreen() {
  lcd.setCursor(0, 0);
  lcd.print("WELCOME!        ");
  lcd.setCursor(0, 1);
  lcd.print("Slot Left: ");
  lcd.print(Slot);
  lcd.print("   ");
}


void loop() {
  long distance1 = getDistance(trigPin1, echoPin1);
  long distance2 = getDistance(trigPin2, echoPin2);

  Serial.print("Distance 1: ");
  Serial.println(distance1);
  Serial.print("Distance 2: ");
  Serial.println(distance2);

  showMainScreen();
   // When a car is detected at the entry sensor, the LCD displays "Entry Detected"
   // and "Opening Gate". At the same time, the buzzer sounds twice as a notification.
  if (distance1 != -1 && distance1 < distanceThreshold && flag1 == 0) {
    Serial.println("Car detected at Entry");

    if (Slot > 0) {
      flag1 = 1;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Entry Detected");
      lcd.setCursor(0, 1);
      lcd.print("Opening Gate");

      beepBuzzerTwice();
      smoothServoMove(gateClosedPos, gateOpenPos);
      Slot = Slot - 1;

      Serial.println("Gate opened for Entry");
    } else {// If parking area is full, LCD shows warning message
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("SORRY :(");
      lcd.setCursor(0, 1);
      lcd.print("Parking Full");
      delay(2000);
    }
  }
   // If a vehicle is detected at the exit, LCD shows exit status,
   // buzzer beeps, and gate opens
  if (distance2 != -1 && distance2 < distanceThreshold && flag2 == 0) {
    Serial.println("Car detected at Exit");
  
    flag2 = 1;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Exit Detected");
    lcd.setCursor(0, 1);
    lcd.print("Opening Gate");

    beepBuzzerTwice();
    smoothServoMove(gateClosedPos, gateOpenPos);
    Slot = min(Slot + 1, maxSlot);

    Serial.println("Gate opened for Exit");
  }

  if (flag1 == 1 || flag2 == 1) {
    delay(3000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Closing Gate");

    smoothServoMove(gateOpenPos, gateClosedPos);

    flag1 = 0;
    flag2 = 0;

    Serial.println("Gate closed");
    delay(1000);
    lcd.clear();
  }

  delay(300);
}