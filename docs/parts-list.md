# Parts list

Parts for the single rope prototype: two posts, one controller. Add a second rope per post for double dutch later.

| Part | Qty | Role |
|---|---|---|
| ESP32 dev board | 1 | Motor loop, current sensing, BLE |
| NEMA17 stepper, 40 to 59 N·cm holding torque | 2 | One per post |
| TMC2209 stepper driver | 2 | Quiet, smooth motor drive |
| INA219 current sensor | 1 | Detects a rope hit as a current spike |
| 24V power supply sized to motor current | 1 | Motor power |
| 24V to 5V buck converter or USB supply | 1 | Separate logic power |
| Push button plus inline hard-stop switch | 1 each | Software and hardware e-stop |
| Speed rope cable | 1 | Stiff enough to hold its arc |
| PVC or EMT conduit, 3.5 to 4 ft, with weighted bases | 2 | Posts |
| Motor brackets and shaft couplers with rope hooks | 2 | Mount motor, attach rope |

## Wiring summary

| Signal | ESP32 pin |
|---|---|
| Left motor STEP / DIR | 25 / 26 |
| Right motor STEP / DIR | 32 / 33 |
| INA219 SDA / SCL | 21 / 22 |
| E-stop button (to GND) | 27 |

The hard-stop switch sits in the 24V motor power line, not on a GPIO, so it works even if the firmware hangs.
