#include <Arduino.h>

#include "alerts.h"
#include "config.h"

// ==================================================
// INITIALIZE ALERT SYSTEM
// ==================================================

void initializeAlerts()
{
    // Configure LED and buzzer pins
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    // Start with normal status
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, LOW);

    noTone(BUZZER_PIN);
}

// ==================================================
// UPDATE ALERT
// ==================================================

void updateAlert(int fillPercentage)
{
    // Ignore invalid sensor readings
    if (fillPercentage < 0)
    {
        return;
    }

    // ==================================================
    // BIN FULL
    // ==================================================

    if (fillPercentage >= FULL_THRESHOLD_PERCENT)
    {
        // Turn OFF green LED
        digitalWrite(GREEN_LED_PIN, LOW);

        // Turn ON red LED
        digitalWrite(RED_LED_PIN, HIGH);

        // Activate buzzer
        tone(BUZZER_PIN, 1000);

        Serial.println("Status: BIN FULL!");
        Serial.println("WARNING: Waste collection required!");
    }

    // ==================================================
    // BIN NORMAL
    // ==================================================

    else
    {
        // Turn ON green LED
        digitalWrite(GREEN_LED_PIN, HIGH);

        // Turn OFF red LED
        digitalWrite(RED_LED_PIN, LOW);

        // Turn OFF buzzer
        noTone(BUZZER_PIN);

        Serial.println("Status: NORMAL");
    }
}