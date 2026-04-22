# Arduino_HardwareServo

This library uses **hardware PWM** to control servo motors, enabling more precise and efficient signal generation compared to software-based approaches.

**Currently this library is available for ArduinoCore-Zephyr boards only**

Because it directly configures timer parameters (such as pulse period and duty cycle), it can affect other pins that share the same hardware timer. For this reason, the library is intended for **advanced users** who understand timer-level interactions.

## 🔩 Tested on the following boards

* Arduino UNO Q

## ⚠️ Important Considerations

* Pins connected to the same hardware timer **cannot be configured independently** for:

  * PWM frequency
  * Resolution

* Calling `analogWrite()` on one pin may **impact all other pins** using the same timer.

* Some pins are **multiplexed with communication peripherals** (e.g., SPI, I2C, UART):

  * Enabling these peripherals may disable PWM functionality
  * Using PWM may interfere with those peripherals

## 🧠 How It Works

Each hardware timer controls multiple channels. While channels are independent in some aspects, they share core timing settings:

* **Shared across all channels of a timer:**

  * Frequency
  * Prescaler
  * Resolution

* **Configurable per channel:**

  * Duty cycle

## ⚡ Common Conflict Scenarios

Conflicts may occur when:

* Different PWM frequencies are required on pins tied to the same timer
* A communication peripheral takes control of a pin used for PWM

## 📚 Documentation

[See documentation](docs/) folder for **board-specific pin mappings and conflict tables**.

## ✅ Recommendations

* Group PWM signals that require the **same frequency** on the same timer
* Avoid using PWM on pins shared with active communication peripherals
* Plan timer usage carefully when working with multiple PWM outputs
