#ifndef LID_CONTROL_H
#define LID_CONTROL_H

// Initializes the servo motor and lid
void initializeLid();

// Checks the hand sensor and controls the lid
void handleLid(float handDistance);

// Opens the lid
void openLid();

// Closes the lid
void closeLid();

#endif