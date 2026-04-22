# Arduino_HardwareServo

This library uses **hardware PWM** to control servo motors, enabling more precise and efficient signal generation compared to software-based approaches.

## 🔌 Compatibility
**Currently this library is available for ArduinoCore-Zephyr boards only**

## 🔩 Tested on following boards:

* Arduino UNO Q

## ⚠️ Recommendations

Because it directly configures timer parameters (such as pulse period and duty cycle), usage should not be mixed with analogWrite

