# Welcome to PavLove!

This repository contains the code and the 3D printed components of a water reward delivery system for head-posted mice. It is a gravity based system that uses a 12V solenoid valve, connected to an elevated reservoir. A 3D printed, adjustable around 3 axis structure allows the mice to reach a metal water sprout. 

The code includes control of a led light that can be used as a synchronization signal.

Instruction to operate PavLove with an arduino:

It can be easily operated via python or via the arduino IDE

Baud port is currently set to 115200. Once connected it can receive several byte literal signals:

b'1' : "Delivery" protocol. Opens the valve once for a defined amount of time. The "openTime" variable describes how long to open the valve. 

b'2' : "Flush" protocol. Opens the valve for 2000000ms. It can be interrupted. 

b'3' : "Calibration" protocol. Opens the valve for the "openTime" 300 times. Used to adjust the "OpenTime" amount of watered delivered with one 

b'f' : "Flash" protocol. Turns on the led for 150 ms

b'x' : "Interrupt" protocol. Stops ongoing operations (mainly Flush and Calibration)

The openTime can only be changed in the arduino code for now. It might be worth to implement a signal to alter it with a message.



!The sliding tray is not original of this project, but a scaled down version of a mechanism found online. Original at https://www.printables.com/model/132253-rack-worm-linear-slide/collections