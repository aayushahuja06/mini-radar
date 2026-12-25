# Mini Radar

An Arduino radar that sweeps an ultrasonic sensor from 15° to 165°,
measures distance at each angle, and shows the closest object on an LCD.

## How it works
[2-3 sentences: how does an echo time become a distance, and why divide by 2?]

## Parts
Elegoo Uno R3, HC-SR04 ultrasonic sensor, servo, 1602 LCD,
10K potentiometer, 220 ohm resistor, mini breadboard

## Wiring
| Part | Uno pins |
|---|---|
| HC-SR04 | TRIG 9, ECHO 10 |
| Servo signal | 11 |
| LCD | RS 7, E 8, D4 5, D5 4, D6 3, D7 2 |

## Next steps
- Live radar display in Python
- Temperature correction using the DHT11
- Tracking mode that follows a moving object

Built with guidance from an AI assistant.
