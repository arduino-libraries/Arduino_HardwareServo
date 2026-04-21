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

#define SERVO_PERIOD_US   20000    /* 20 ms = 50 Hz */
#define SERVO_MIN_US      500      /* 0.5 ms = 0 deg   (full range 500-2500 us) */
#define SERVO_MAX_US      2500     /* 2.5 ms = 180 deg (full range 500-2500 us) */

#define INVALID_SERVO         255     // flag indicating an invalid servo index

class HardwareServo {
public:
    HardwareServo();
    uint8_t attach(int pin, int min=SERVO_MIN_US, int max=SERVO_MAX_US); // attach the given pin to the next free channel, sets pinMode, returns channel number or INVALID_SERVO if failure sets min and max (us) values for pwm pulse width.
    void detach();
    void write(int value);             // value is always an angle 0-180 deg out-of-bound values are clamped
    void writeMicroseconds(int value); // Write pulse width in microseconds value is clamped into minimum-maximum range
    int read();                        // returns current pulse width as an angle between 0 and 180 degrees
    int readMicroseconds();            // returns current pulse width in microseconds for this servo
    bool attached();                   // return true if this servo is attached, otherwise false

private:
    uint32_t angle_to_us(int angle);
    int us_to_angle(uint32_t us);

    uint8_t servoIndex;               // index into the channel data for this servo
    uint32_t min;                          // pulse corresponding to 0deg
    uint32_t max;                          // pulse corresponding to 180deg
    uint32_t pulseWidth=0;                 // current pulse width in nanoseconds
};

#endif //HARDWARESERVO_H
