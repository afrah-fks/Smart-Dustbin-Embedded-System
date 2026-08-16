#include <Servo.h>

// ==================================================
// PIN CONFIGURATION
// ==================================================

const int HAND_TRIG_PIN = 2;
const int HAND_ECHO_PIN = 3;

const int WASTE_TRIG_PIN = 4;
const int WASTE_ECHO_PIN = 5;

const int SERVO_PIN = 9;

const int BUZZER_PIN = 10;

const int GREEN_LED_PIN = 11;
const int RED_LED_PIN = 12;


// ==================================================
// SYSTEM SETTINGS
// ==================================================

const float HAND_THRESHOLD = 20.0;

const float EMPTY_DISTANCE = 30.0;
const float FULL_DISTANCE = 5.0;

const int FULL_THRESHOLD = 80;

const int LID_CLOSED_ANGLE = 0;
const int LID_OPEN_ANGLE = 90;

const unsigned long LID_OPEN_TIME = 3000;


// ==================================================
// SERVO
// ==================================================

Servo lidServo;


// ==================================================
// LID STATE
// ==================================================

bool lidIsOpen = false;

unsigned long lidOpenedTime = 0;


// ==================================================
// SETUP
// ==================================================

void setup()
{
  Serial.begin(9600);

  // Hand sensor
  pinMode(HAND_TRIG_PIN, OUTPUT);
  pinMode(HAND_ECHO_PIN, INPUT);

  // Waste sensor
  pinMode(WASTE_TRIG_PIN, OUTPUT);
  pinMode(WASTE_ECHO_PIN, INPUT);

  // LEDs
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);

  // Servo
  lidServo.attach(SERVO_PIN);

  // Initial lid position
  lidServo.write(LID_CLOSED_ANGLE);

  // Initial alert state
  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);
  noTone(BUZZER_PIN);

  Serial.println("================================");
  Serial.println("       SMART DUSTBIN SYSTEM");
  Serial.println("================================");
  Serial.println("System initialized.");
}


// ==================================================
// READ ULTRASONIC DISTANCE
// ==================================================

float readDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    return -1;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}


// ==================================================
// CALCULATE BIN FILL PERCENTAGE
// ==================================================

int calculateFillPercentage(float distance)
{
  if (distance < 0)
  {
    return -1;
  }

  if (distance >= EMPTY_DISTANCE)
  {
    return 0;
  }

  if (distance <= FULL_DISTANCE)
  {
    return 100;
  }

  float percentage =
    ((EMPTY_DISTANCE - distance) /
     (EMPTY_DISTANCE - FULL_DISTANCE)) * 100;

  return (int)percentage;
}


// ==================================================
// OPEN LID
// ==================================================

void openLid()
{
  lidServo.write(LID_OPEN_ANGLE);

  lidIsOpen = true;

  lidOpenedTime = millis();

  Serial.println("Opening lid...");
}


// ==================================================
// CLOSE LID
// ==================================================

void closeLid()
{
  lidServo.write(LID_CLOSED_ANGLE);

  lidIsOpen = false;

  Serial.println("Closing lid...");
}


// ==================================================
// HANDLE LID
// ==================================================

void handleLid(float handDistance)
{
  // -----------------------------------------------
  // If lid is CLOSED
  // -----------------------------------------------

  if (!lidIsOpen)
  {
    if (handDistance > 0 &&
        handDistance <= HAND_THRESHOLD)
    {
      Serial.println("Hand/object detected!");

      openLid();
    }
  }


  // -----------------------------------------------
  // If lid is OPEN
  // -----------------------------------------------

  else
  {
    unsigned long currentTime = millis();

    if (currentTime - lidOpenedTime >= LID_OPEN_TIME)
    {
      closeLid();
    }
  }
}


// ==================================================
// HANDLE ALERT
// ==================================================

void updateAlert(int fillPercentage)
{
  if (fillPercentage < 0)
  {
    return;
  }


  // -----------------------------------------------
  // BIN FULL
  // -----------------------------------------------

  if (fillPercentage >= FULL_THRESHOLD)
  {
    digitalWrite(GREEN_LED_PIN, LOW);

    digitalWrite(RED_LED_PIN, HIGH);

    tone(BUZZER_PIN, 1000);

    Serial.println("Status: BIN FULL!");
  }


  // -----------------------------------------------
  // BIN NORMAL
  // -----------------------------------------------

  else
  {
    digitalWrite(GREEN_LED_PIN, HIGH);

    digitalWrite(RED_LED_PIN, LOW);

    noTone(BUZZER_PIN);

    Serial.println("Status: NORMAL");
  }
}


// ==================================================
// MAIN LOOP
// ==================================================

void loop()
{
  // -----------------------------------------------
  // READ HAND SENSOR
  // -----------------------------------------------

  float handDistance =
    readDistance(
      HAND_TRIG_PIN,
      HAND_ECHO_PIN
    );


  // -----------------------------------------------
  // READ WASTE SENSOR
  // -----------------------------------------------

  float wasteDistance =
    readDistance(
      WASTE_TRIG_PIN,
      WASTE_ECHO_PIN
    );


  // -----------------------------------------------
  // CALCULATE FILL LEVEL
  // -----------------------------------------------

  int fillPercentage =
    calculateFillPercentage(
      wasteDistance
    );


  // -----------------------------------------------
  // HANDLE LID
  // -----------------------------------------------

  handleLid(handDistance);


  // -----------------------------------------------
  // HANDLE ALERT
  // -----------------------------------------------

  updateAlert(fillPercentage);


  // -----------------------------------------------
  // SERIAL MONITOR
  // -----------------------------------------------

  Serial.print("Hand: ");

  if (handDistance >= 0)
  {
    Serial.print(handDistance);
    Serial.print(" cm");
  }
  else
  {
    Serial.print("No reading");
  }


  Serial.print(" | Waste: ");

  if (wasteDistance >= 0)
  {
    Serial.print(wasteDistance);
    Serial.print(" cm");
  }
  else
  {
    Serial.print("No reading");
  }


  Serial.print(" | Fill: ");

  if (fillPercentage >= 0)
  {
    Serial.print(fillPercentage);
    Serial.println("%");
  }
  else
  {
    Serial.println("No reading");
  }


  delay(300);
}