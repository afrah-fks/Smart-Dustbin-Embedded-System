#ifndef CONFIG_H
#define CONFIG_H

// ==================================================
// SMART DUSTBIN - HARDWARE CONFIGURATION
// ==================================================

// ---------- Hand Detection Ultrasonic Sensor ----------
#define HAND_TRIG_PIN 2
#define HAND_ECHO_PIN 3

// ---------- Waste Level Ultrasonic Sensor ----------
#define WASTE_TRIG_PIN 4
#define WASTE_ECHO_PIN 5

// ---------- Servo Motor ----------
#define SERVO_PIN 9

// ---------- Buzzer ----------
#define BUZZER_PIN 10

// ---------- LEDs ----------
#define GREEN_LED_PIN 11
#define RED_LED_PIN 12

// ==================================================
// SENSOR SETTINGS
// ==================================================

// Distance at which a hand/object is detected
#define HAND_THRESHOLD_CM 20.0

// ==================================================
// BIN LEVEL CALIBRATION
// ==================================================

// Distance from sensor when bin is considered empty
#define EMPTY_DISTANCE_CM 30.0

// Distance from sensor when bin is considered full
#define FULL_DISTANCE_CM 5.0

// ==================================================
// BIN ALERT SETTINGS
// ==================================================

// Bin is considered full at 80%
#define FULL_THRESHOLD_PERCENT 80

// ==================================================
// SERVO SETTINGS
// ==================================================

#define LID_CLOSED_ANGLE 0
#define LID_OPEN_ANGLE 90

// Lid remains open for 3 seconds
#define LID_OPEN_TIME 3000

// ==================================================
// SERIAL MONITOR
// ==================================================

#define SERIAL_BAUD_RATE 9600

#endif