/*
This file is part of the Arduino_HardwareServo library.

    Copyright (C) Arduino s.r.l. and/or its affiliated companies

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

*/

/* HardwareServo conforms to the same interface as arduino-libraries/Servo */


#ifndef HARDWARESERVO_H
#define HARDWARESERVO_H

#if defined(ARDUINO_UNO_Q)
#include "unoq/HardwareServoPwm.h"
#else
#error "Currently this library supports Arduino UNO Q boards only"
#endif

#define INVALID_SERVO         255     // flag indicating an invalid servo index

class HardwareServo
{
public:
  HardwareServo();
  uint8_t attach(int pin);           // attach the given pin to the next free channel, sets pinMode, returns channel number or INVALID_SERVO if failure
  uint8_t attach(int pin, int min, int max); // as above but also sets min and max (us) values for pwm pulse width.
  void detach();
  void write(int value);             // value is always an angle 0-180 deg out-of-bound values are clamped
  void writeMicroseconds(int value); // Write pulse width in microseconds value is clamped into minimum-maximum range
  int read();                        // returns current pulse width as an angle between 0 and 180 degrees
  int readMicroseconds();            // returns current pulse width in microseconds for this servo
  bool attached();                   // return true if this servo is attached, otherwise false
private:
   uint8_t servoIndex;               // index into the channel data for this servo
   int min;                          // minimum is this added to MIN_PULSE_WIDTH
   int max;                          // maximum is this added to MAX_PULSE_WIDTH
};

#endif //HARDWARESERVO_H
