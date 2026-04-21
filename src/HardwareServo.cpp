/*
    This file is part of the Arduino_HardwareServo library.

    Copyright (C) Arduino s.r.l. and/or its affiliated companies

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

*/

#if defined(ARDUINO_UNO_Q)
#include "unoq/HardwareServoPwm.h"
#else
#error "Currently this library supports Arduino UNO Q boards only"
#endif

#include "HardwareServo.h"


HardwareServo::HardwareServo() {
    servoIndex = INVALID_SERVO;
    min = SERVO_MIN_US;
    max = SERVO_MAX_US;
}

uint8_t HardwareServo::attach(int pin, int min, int max) {
    analogWrite(pin, 0);

    servoIndex = get_index(pin);
    this->min = constrain(min, 0, SERVO_PERIOD_US);
    this->max = constrain(max, 0, SERVO_PERIOD_US);

    return servoIndex;
}

void HardwareServo::detach() {
    if (!this->attached()) {
        return;
    }
    servoIndex = INVALID_SERVO;
}

void HardwareServo::write(int value) {
    if (!this->attached()) {return;}
    pulseWidth = angle_to_us(value);
    pwm_set_pulse_us(servoIndex, SERVO_PERIOD_US, pulseWidth);
}

void HardwareServo::writeMicroseconds(int value) {
    if (!this->attached()) {return;}
    pulseWidth = value;
    pwm_set_pulse_us(servoIndex, SERVO_PERIOD_US, pulseWidth);
}

int HardwareServo::read() {
    if (!this->attached()) {
        return 0;
    }
    return us_to_angle(pulseWidth);
}

int HardwareServo::readMicroseconds() {
    if (!this->attached()) {
        return 0;
    }
    return pulseWidth/1000;
}

bool HardwareServo::attached() {
    return this->servoIndex != INVALID_SERVO;
}

uint32_t HardwareServo::angle_to_us(int angle) {
    angle = constrain(angle, 0, 180);
    return min + (uint32_t)angle * (max - min) / 180U;
}

int HardwareServo::us_to_angle(uint32_t us) {
    us = constrain(us, min, max);
    return map(us, min, max, 0, 180);
}