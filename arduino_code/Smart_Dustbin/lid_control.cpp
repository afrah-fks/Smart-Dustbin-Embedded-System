#include <Arduino.h>
#include <Servo.h>

#include "lid_control.h"
#include "config.h"

// ==================================================
// SERVO OBJECT
// ==================================================

Servo lidServo;

// ==================================================
// LID STATE
// ==================================================

bool lidIsOpen = false;

unsigned long lidOpenedTime = 0;

// ==================================================
// INITIALIZE LID
// ==================================================

void initializeLid()
{
    // Attach servo to configured pin
    lidServo.attach(SERVO_PIN);

    // Start with lid closed
    lidServo.write(LID_CLOSED_ANGLE);

    lidIsOpen = false;
}

// ==================================================
// OPEN LID
// ==================================================

void openLid()
{
    lidServo.write(LID_OPEN_ANGLE);

    lidIsOpen = true;

    // Store the exact time when lid opened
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
    // LID IS CURRENTLY CLOSED
    // -----------------------------------------------

    if (!lidIsOpen)
    {
        // Check whether an object/hand is nearby
        if (handDistance > 0 &&
            handDistance <= HAND_THRESHOLD_CM)
        {
            Serial.println("Hand/object detected!");

            openLid();
        }
    }

    // -----------------------------------------------
    // LID IS CURRENTLY OPEN
    // -----------------------------------------------

    else
    {
        // Check how long the lid has been open
        unsigned long currentTime = millis();

        if (currentTime - lidOpenedTime >= LID_OPEN_TIME)
        {
            closeLid();
        }
    }
}