# Rail Crack Detection Robot

A small four-wheel prototype intended to move along a model railway track, monitor the rail surface using an IR sensor, display the status on a 16×2 LCD, and stop with an audible alert when the sensor reports a suspected crack or gap.

> **Important project note:** The photographs show the assembled prototype and a reference circuit drawing. They do not reveal every component marking or wire connection clearly. The pin map and Arduino sketch below are a **proposed, consistent wiring arrangement**, not a verified reconstruction of the exact prototype wiring. Confirm the actual board and modules before connecting power.

## 1. Project photographs

### Reference circuit diagram

![Reference circuit diagram](circuit_reference.webp)

### Robot prototype

![Rail crack detection robot prototype](robot_prototype.webp)

## 2. Working principle

1. The robot moves forward along the model rail.
2. The IR sensor continuously monitors the rail area directly below/in front of it.
3. When the sensor output reaches the configured crack-detection state, the Arduino stops both motor channels.
4. The LCD displays **RAIL CRACK DETECTED! STOP**.
5. The buzzer turns ON to provide an alert.
6. When the sensor no longer reports the detection state, the buzzer turns OFF and the robot resumes movement.

**Sensor limitation:** A basic IR reflective/obstacle sensor does not reliably identify every real railway crack. Its output can change because of rail colour, reflectivity, distance, sunlight, dirt, alignment and vibration. This prototype should be tested on a model track and must not be used as a railway safety device.

## 3. Components

| No. | Component | Quantity | Purpose |
|---:|---|---:|---|
| 1 | Arduino Nano (ATmega328P) | 1 | Main controller |
| 2 | Digital IR sensor module | 1 | Detects a change/gap on the model rail |
| 3 | L298N dual H-bridge motor driver | 1 | Drives left and right motor groups |
| 4 | DC geared motors with wheels | 4 | Robot movement |
| 5 | 16×2 LCD with I2C backpack | 1 | Displays status |
| 6 | Active buzzer | 1 | Warning alert |
| 7 | 18650 cells in a suitable 2S holder/pack with protection | 2 cells / 1 pack | Battery supply |
| 8 | Regulated 5 V supply | 1 | Supplies Nano, sensor and LCD |
| 9 | Chassis, wires and switch | As needed | Mechanical assembly and wiring |

## 4. Proposed pin connections

### Arduino Nano to IR sensor

| IR sensor pin | Arduino Nano |
|---|---|
| VCC | Regulated 5 V |
| OUT | D2 |
| GND | GND |

### Arduino Nano to L298N

| L298N pin | Arduino Nano | Function |
|---|---|---|
| ENA | D9 | Left motor speed (PWM) |
| IN1 | D5 | Left motor direction |
| IN2 | D6 | Left motor direction |
| IN3 | D7 | Right motor direction |
| IN4 | D8 | Right motor direction |
| ENB | D10 | Right motor speed (PWM) |
| GND | Common GND | Shared reference |

### L298N to motors

| L298N output | Motor connection |
|---|---|
| OUT1 and OUT2 | Two left-side motors connected as one motor group |
| OUT3 and OUT4 | Two right-side motors connected as one motor group |

Check motor polarity so both wheels on each side rotate in the same forward direction. The two motors on each channel are connected in parallel only if their combined stall current is within the motor driver's safe current and thermal limits. If not, use a suitable higher-current motor driver.

### Arduino Nano to I2C LCD

| LCD pin | Arduino Nano |
|---|---|
| VCC | Regulated 5 V |
| GND | Common GND |
| SDA | A4 |
| SCL | A5 |

### Buzzer

| Buzzer pin | Connection |
|---|---|
| Positive (+) | Arduino D3 (use a transistor driver if the buzzer current exceeds the pin rating) |
| Negative (−) | GND |

## 5. Power supply and safety

- The pictured battery arrangement appears to use two 18650 cells. If connected in series, it is a **2S pack**: 7.4 V nominal and 8.4 V when fully charged. Confirm the holder wiring; two cells in parallel are not a 7.4 V pack.
- Use a suitable 2S protection/BMS board and a proper 8.4 V CC/CV charger for a 2S lithium-ion pack. Do not charge loose cells or an unprotected series pack.
- Connect the battery positive to the L298N motor supply input (often labelled `+12V`, `Vs` or `12V`); connect battery negative to L298N GND.
- Use a suitable regulated 5 V supply for the Arduino Nano, IR sensor and LCD. Connect all grounds together.
- Do not connect the 7.4–8.4 V battery directly to the Nano 5V pin or the LCD 5V pin.
- The L298N board's onboard 5 V regulator/jumper arrangement varies by module. Follow the exact module documentation. If using an external regulated 5 V supply for L298N logic, configure the module as specified by its manufacturer; do not connect two 5 V outputs together.
- The L298N is an older, relatively inefficient driver and can become hot. Check motor stall current and use a heatsink/appropriate driver.
- Add a master switch and suitable fuse. Check polarity with a multimeter before connecting the controller.

## 6. Arduino code

The complete sketch is in **`Rail_Crack_Detection_Robot.ino`** in this folder.

### Required Arduino IDE library

Install **LiquidCrystal_I2C** using Arduino IDE:

1. Open Arduino IDE.
2. Select **Sketch → Include Library → Manage Libraries**.
3. Search for `LiquidCrystal I2C`.
4. Install a compatible LiquidCrystal_I2C library.
5. Select **Tools → Board → Arduino Nano**.
6. Select the correct processor option for your Nano clone, if required.
7. Select the correct COM port and upload `Rail_Crack_Detection_Robot.ino`.

The sketch uses the common LCD I2C address `0x27`. If the LCD does not display text, check the backpack address (often `0x27` or `0x3F`) and update the code.

## 7. Sensor calibration

The sketch initially uses:

```cpp
const byte CRACK_ACTIVE_STATE = LOW;
```

This is only an assumption. With the wheels raised and motor power disconnected:

1. Power the sensor from the regulated 5 V supply.
2. Observe its OUT pin using a multimeter or a temporary Serial test sketch.
3. Test the sensor over the normal rail surface and over the model gap/crack.
4. If the output is HIGH during the intended detection condition, change the setting to `HIGH`.
5. Adjust the sensor's onboard potentiometer and its physical height/angle.
6. Confirm that normal rail joints, shadows and dirt do not repeatedly trigger the alarm.

## 8. Expected output

| Condition | Motor | LCD | Buzzer |
|---|---|---|---|
| No suspected crack | Moves forward | `Track: NORMAL` | OFF |
| Sensor detects suspected crack/gap | Stops | `RAIL CRACK / DETECTED! STOP` | ON |
| Detection clears | Resumes | `Track: NORMAL` | OFF |

## 9. Troubleshooting

| Problem | Things to check |
|---|---|
| LCD backlight ON but no text | I2C address, SDA/SCL wiring, contrast potentiometer and library |
| Robot does not move | Battery voltage, L298N motor supply, ENA/ENB jumpers or PWM wiring, motor wiring and common GND |
| Motors run in opposite directions | Reverse the two wires of the affected motor group |
| Buzzer always ON | Sensor active state may be reversed; check `CRACK_ACTIVE_STATE` |
| False crack detections | Sensor height, angle, sensitivity, rail reflectivity and ambient light |
| Arduino resets when motors start | Separate motor and logic supply regulation, common ground, decoupling and battery current capability |

## 10. Project limitation and future improvement

This low-cost prototype demonstrates sensor-based model-track monitoring. A single basic IR sensor cannot establish the presence, depth or severity of a real rail crack. For stronger research validation, use a more suitable sensing method, multiple sensing positions, repeatable test defects, and compare sensor readings against labelled test samples. Record false-positive and false-negative results under different lighting, speed and rail-surface conditions.

## 11. Project folder

```text
rail_crack_detection_robot/
├── README.md
├── Rail_Crack_Detection_Robot.ino
├── circuit_reference.webp
└── robot_prototype.webp
```
