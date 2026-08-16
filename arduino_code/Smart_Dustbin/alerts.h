#ifndef ALERTS_H
#define ALERTS_H

// Initializes LED and buzzer pins
void initializeAlerts();

// Updates LEDs and buzzer according to bin fill level
void updateAlert(int fillPercentage);

#endif