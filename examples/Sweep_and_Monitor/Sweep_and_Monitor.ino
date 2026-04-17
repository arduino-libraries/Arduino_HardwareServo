/*
This file is part of the Arduino_HardwareServo library.

    Copyright (C) Arduino s.r.l. and/or its affiliated companies

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

*/

#include <Arduino_RouterBridge.h>
#include <Arduino_HardwareServo.h>

HardwareServo servo;

void setup() {
    Bridge.begin();
    Monitor.begin(115200);

    servo.attach(9);

    Monitor.println("Resetting servo");
    delay(2000);

    sweep();

}

void sweep() {
    int pos = 0;

    for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
        // in steps of 1 degree
        servo.write(pos);              // tell servo to go to position in variable 'pos'
        Monitor.print("setting pos: ");Monitor.println(pos);
        Monitor.print("corresponding to us: ");Monitor.println(servo.readMicroseconds());

        delay(10);                       // waits 15 ms for the servo to reach the position
    }
}

void loop() {
    servo.write(90);
    Monitor.print("Servo set to (deg): ");
    Monitor.println(servo.read());

    delay(1000);
}