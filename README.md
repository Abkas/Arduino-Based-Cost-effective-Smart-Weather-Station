<picture>
  <source media="(prefers-reduced-motion: reduce) and (max-width: 600px)" srcset=".github/readme/phone-still.svg">
  <source media="(prefers-reduced-motion: reduce)" srcset=".github/readme/wide-still.svg">
  <source media="(max-width: 600px)" srcset=".github/readme/phone.svg">
  <img src=".github/readme/wide.svg" width="100%" alt="Smart weather station: Two Arduinos that measure the weather and show it live">
</picture>

# Smart weather station

A low-cost weather station built from two Arduinos. One reads the sensors and sends a reading every second. The other shows it on three small screens and warns you with a light and a buzzer.

## What it measures

Temperature, humidity, light, gas and rain level. Rain level comes from an ultrasonic distance sensor.

## The two sketches

| File | Upload it to |
|---|---|
| `Sensor-connected-Arduino.ino` | The Arduino with the sensors |
| `Display-connected-Arduino.ino` | The Arduino with three 16x2 I2C screens, the RGB light and the buzzer |

The boards talk over serial at 9600 baud. Connect TX to RX and share the ground wire. Disconnect the serial wires while you upload.
