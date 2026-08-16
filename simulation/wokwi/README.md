# Wokwi Simulation

This folder contains the code used for the Smart Dustbin virtual simulation.

The complete circuit was developed and tested using Wokwi.

## Simulation Features

- Automatic lid opening using ultrasonic sensor
- Servo motor control
- Waste-level detection
- Bin fill percentage calculation
- Green LED for normal status
- Red LED for full-bin status
- Buzzer alert when bin reaches the threshold
- Serial Monitor status output

## Testing Performed

| Test | Expected Result |
|---|---|
| Empty bin | Green LED ON |
| 50% bin | Normal status |
| 80%+ bin | Red LED + buzzer |
| Hand within threshold | Lid opens |
| After lid timeout | Lid closes |

The Wokwi simulation was used to verify the embedded system logic before hardware implementation.