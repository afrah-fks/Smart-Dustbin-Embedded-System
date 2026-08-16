// ==================================================
// SMART DUSTBIN - MAIN PROGRAM
// ==================================================
//
// Industry-Oriented Embedded System
// Platform: Arduino UNO
//
// Modules:
// 1. Ultrasonic Sensors
// 2. Bin Level Detection
// 3. Automatic Lid Control
// 4. LED/Buzzer Alert System
//
// ==================================================

#include <Arduino.h>

#include "config.h"
#include "sensors.h"
#include "bin_level.h"
#include "lid_control.h"
#include "alerts.h"

// ==================================================
// SETUP
// ==================================================

void setup()
{
    // Start Serial Monitor
    Serial.begin(SERIAL_BAUD_RATE);

    // Configure ultrasonic sensor pins
    pinMode(HAND_TRIG_PIN, OUTPUT);
    pinMode(HAND_ECHO_PIN, INPUT);

    pinMode(WASTE_TRIG_PIN, OUTPUT);
    pinMode(WASTE_ECHO_PIN, INPUT);

    // Initialize servo
    initializeLid();

    // Initialize LEDs and buzzer
    initializeAlerts();

    // Startup message
    Serial.println();
    Serial.println("================================");
    Serial.println("       SMART DUSTBIN SYSTEM");
    Serial.println("================================");
    Serial.println("System initialized successfully.");
    Serial.println();
}

// ==================================================
// MAIN LOOP
// ==================================================

void loop()
{
    // ------------------------------------------------
    // 1. READ HAND DETECTION SENSOR
    // ------------------------------------------------

    float handDistance =
        readDistance(
            HAND_TRIG_PIN,
            HAND_ECHO_PIN);

    // ------------------------------------------------
    // 2. READ WASTE LEVEL SENSOR
    // ------------------------------------------------

    float wasteDistance =
        readDistance(
            WASTE_TRIG_PIN,
            WASTE_ECHO_PIN);

    // ------------------------------------------------
    // 3. CALCULATE BIN FILL LEVEL
    // ------------------------------------------------

    int fillPercentage =
        calculateFillPercentage(
            wasteDistance);

    // ------------------------------------------------
    // 4. CONTROL AUTOMATIC LID
    // ------------------------------------------------

    handleLid(handDistance);

    // ------------------------------------------------
    // 5. UPDATE FULL-BIN ALERT
    // ------------------------------------------------

    updateAlert(fillPercentage);

    // ------------------------------------------------
    // 6. SERIAL MONITOR OUTPUT
    // ------------------------------------------------

    Serial.println();
    Serial.println("----------- STATUS -----------");

    // Hand distance
    Serial.print("Hand Distance: ");

    if (handDistance >= 0)
    {
        Serial.print(handDistance);
        Serial.println(" cm");
    }
    else
    {
        Serial.println("No reading");
    }

    // Waste distance
    Serial.print("Waste Distance: ");

    if (wasteDistance >= 0)
    {
        Serial.print(wasteDistance);
        Serial.println(" cm");
    }
    else
    {
        Serial.println("No reading");
    }

    // Fill percentage
    Serial.print("Bin Fill Level: ");

    if (fillPercentage >= 0)
    {
        Serial.print(fillPercentage);
        Serial.println("%");
    }
    else
    {
        Serial.println("No reading");
    }

    Serial.println("------------------------------");

    // Small delay only for sensor reading/display rate
    delay(300);
}