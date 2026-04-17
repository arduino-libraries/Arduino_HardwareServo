/*
This file is part of the Arduino_HardwareServo library.

    Copyright (C) Arduino s.r.l. and/or its affiliated companies

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

*/

#include "HardwareServo.h"

#if defined(ARDUINO_ARCH_ZEPHYR)

#define SERVO_MIN() (this->min + SERVO_MIN_NS)
#define SERVO_MAX() (this->max + SERVO_MAX_NS)

HardwareServo::HardwareServo() {
    servoIndex = INVALID_SERVO;
    min = SERVO_MIN_NS;
    max = SERVO_MAX_NS;
}

uint8_t HardwareServo::attach(int pin, int min, int max) {
    servoIndex = hw_idx[pin]<0 ? INVALID_SERVO : hw_idx[pin];
    this->min = min*1000 - SERVO_MIN_NS;
    this->max = max*1000 - SERVO_MAX_NS;

    return 0;
}

uint8_t HardwareServo::attach(int pin) {
    return this->attach(pin, this->min/1000, this->max/1000);
}

void HardwareServo::detach() {
    if (!this->attached()) {
        return;
    }
    servoIndex = INVALID_SERVO;
}

void HardwareServo::write(int value) {
    if (!this->attached()) {return;}
    hw_pwm_pulse[servoIndex] = angle_to_ns(value, SERVO_MIN(), SERVO_MAX());
    pwm_set_dt(&hw_pwm[servoIndex], SERVO_PERIOD_NS, hw_pwm_pulse[servoIndex]);
}

void HardwareServo::writeMicroseconds(int value) {
    if (!this->attached()) {return;}
    hw_pwm_pulse[servoIndex] = value*1000;
    pwm_set_dt(&hw_pwm[servoIndex], SERVO_PERIOD_NS, hw_pwm_pulse[servoIndex]);
}

int HardwareServo::read() {
    if (!this->attached()) {
        return 0;
    }
    return ns_to_angle(hw_pwm_pulse[servoIndex], SERVO_MIN(), SERVO_MAX());
}

int HardwareServo::readMicroseconds() {
    if (!this->attached()) {
        return 0;
    }
    return hw_pwm_pulse[servoIndex]/1000;
}

bool HardwareServo::attached() {
    return this->servoIndex != INVALID_SERVO;
}

#endif
