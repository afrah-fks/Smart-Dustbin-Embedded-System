#include <Arduino.h>
#include "sensors.h"

// ==================================================
// READ ULTRASONIC DISTANCE
// ==================================================

float readDistance(int trigPin, int echoPin)
{
    // Make sure trigger starts LOW
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    // Send 10 microsecond trigger pulse
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Measure echo duration
    long duration = pulseIn(echoPin, HIGH, 30000);

    // No echo received
    if (duration == 0)
    {
        return -1;
    }

    // Convert time to distance in centimeters
    float distance = duration * 0.0343 / 2;

    return distance;
}