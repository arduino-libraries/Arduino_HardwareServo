/*
This file is part of the Arduino_HardwareServo library.

    Copyright (C) Arduino s.r.l. and/or its affiliated companies

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

*/

/* This is a legacy Servo interface with minimal changes with respect to arduino-libraries/Servo */


#ifndef HARDWARESERVO_H
#define HARDWARESERVO_H

#include <inttypes.h>

#if defined(ARDUINO_UNO_Q)
#include "unoq/HardwareServoPwm.h"
#else
#error "Currently this library supports Arduino UNO Q boards only"
#endif

#define Servo_VERSION           2     // software version of this library

#define MIN_PULSE_WIDTH       544     // the shortest pulse sent to a servo
#define MAX_PULSE_WIDTH      2400     // the longest pulse sent to a servo
#define DEFAULT_PULSE_WIDTH  1500     // default pulse width when servo is attached
#define REFRESH_INTERVAL    20000     // minimum time to refresh servos in microseconds

#define SERVOS_PER_TIMER       12     // the maximum number of servos controlled by one timer
#define MAX_SERVOS   (_Nbr_16timers  * SERVOS_PER_TIMER)

#define INVALID_SERVO         255     // flag indicating an invalid servo index


typedef struct  {
  uint8_t nbr        :6 ;             // a pin number from 0 to 63
  uint8_t isActive   :1 ;             // true if this channel is enabled, pin not pulsed if false
} ServoPin_t   ;

typedef struct {
  ServoPin_t Pin;
  volatile unsigned int ticks;
} servo_t;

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
