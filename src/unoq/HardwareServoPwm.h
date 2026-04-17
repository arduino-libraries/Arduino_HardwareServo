/*
This file is part of the Arduino_HardwareServo library.

    Copyright (C) Arduino s.r.l. and/or its affiliated companies

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

*/

#ifndef HARDWARESERVOPWM_H
#define HARDWARESERVOPWM_H

#include <Arduino.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/dt-bindings/pwm/stm32_pwm.h>

#define SERVO_PERIOD_NS  20000000UL   /* 20 ms = 50 Hz */
#define SERVO_MIN_NS       500000UL   /* 0.5 ms = 0 deg   (full range 500-2500 us) */
#define SERVO_MAX_NS      2500000UL   /* 2.5 ms = 180 deg (full range 500-2500 us) */

static uint32_t angle_to_ns(int angle, int min, int max) {
    angle = constrain(angle, 0, 180);
    return (min) + (uint32_t)angle * (max - min) / 180U;
}

static int ns_to_angle(uint32_t ns, int min, int max) {
    ns = constrain(ns, min, max);
    return map(ns, min, max, 0, 180);
}

static const struct pwm_dt_spec hw_pwm[] = {
    /* idx 0  D2         PB3  TIM2_CH2 */ { DEVICE_DT_GET(DT_NODELABEL(pwm2)), 2, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 1  D3         PB0  TIM3_CH3 */ { DEVICE_DT_GET(DT_NODELABEL(pwm3)), 3, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 2  D5         PA11 TIM1_CH4 */ { DEVICE_DT_GET(DT_NODELABEL(pwm1)), 4, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 3  D6         PB1  TIM3_CH4 */ { DEVICE_DT_GET(DT_NODELABEL(pwm3)), 4, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 4  D7         PB2  TIM8_CH4N */ { DEVICE_DT_GET(DT_NODELABEL(pwm8)), 4, SERVO_PERIOD_NS, PWM_POLARITY_INVERTED | STM32_PWM_COMPLEMENTARY },
    /* idx 5  D8         PB4  TIM3_CH1 */ { DEVICE_DT_GET(DT_NODELABEL(pwm3)), 1, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 6  D9         PB8  TIM4_CH3 */ { DEVICE_DT_GET(DT_NODELABEL(pwm4)), 3, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 7  D10        PB9  TIM4_CH4 */ { DEVICE_DT_GET(DT_NODELABEL(pwm4)), 4, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 8  D11        PB15 TIM1_CH3N */ { DEVICE_DT_GET(DT_NODELABEL(pwm1)), 3, SERVO_PERIOD_NS, PWM_POLARITY_INVERTED | STM32_PWM_COMPLEMENTARY },
    /* idx 9  D12        PB14 TIM1_CH2N */ { DEVICE_DT_GET(DT_NODELABEL(pwm1)), 2, SERVO_PERIOD_NS, PWM_POLARITY_INVERTED | STM32_PWM_COMPLEMENTARY },
    /* idx 10 D13        PB13 TIM1_CH1N */ { DEVICE_DT_GET(DT_NODELABEL(pwm1)), 1, SERVO_PERIOD_NS, PWM_POLARITY_INVERTED | STM32_PWM_COMPLEMENTARY },
    /* idx 11 D20        PB10 TIM2_CH4 */ { DEVICE_DT_GET(DT_NODELABEL(pwm2)), 4, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
    /* idx 12 D21        PB11 TIM2_CH3 */ { DEVICE_DT_GET(DT_NODELABEL(pwm2)), 3, SERVO_PERIOD_NS, PWM_POLARITY_NORMAL },
};

static uint32_t hw_pwm_pulse[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};


static int hw_idx[] = {
    -1,
    -1,
     0,     // D2
     1,     // D3
    -1,
     2,     // D5
     3,     // D6
     4,     // D7
     5,     // D8
     6,     // D9
     7,     // D10
     8,     // D11
     9,     // D12
    10,     // D13
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    11,     // D20
    12,     // D21
};

#endif //HARDWARESERVOPWM_H
