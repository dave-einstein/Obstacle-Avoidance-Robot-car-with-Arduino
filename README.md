# Obstacle-Avoidance-Robot-car-with-Arduino
This project implements an autonomous obstacle-avoiding robot using Arduino, DC motors, and an ultrasonic sensor. The robot continuously monitors its surroundings with the ultrasonic sensor and makes real-time navigation decisions to avoid collisions.

✨ Features

Ultrasonic distance measurement for obstacle detection

Motor control with PWM for speed and direction adjustment

Multiple movement functions (forward, backward, left, right, diagonal moves, turning)

Automatic obstacle avoidance logic with fallback strategies (turning, backing, spinning)

Modular motor driver functions for M1, M2, M3, and M4

⚙️ How it works

The ultrasonic sensor checks for obstacles.

If the path is clear (>30 cm), the robot moves forward.

If an obstacle is detected, it tries alternative moves:

Turn right → Recheck distance

Back right → Recheck distance

Back left → Recheck distance

If still blocked → Turn around (spin).

🛠️ Hardware Requirements

Arduino board (e.g., Uno/Nano)

4 DC motors with driver (H-Bridge / L298N or similar)

Ultrasonic sensor (HC-SR04)

Motor power supply

Chassis & wheels

📂 Code Highlights

distancecheck() – Ultrasonic sensor distance calculation

M1_CW, M2_CCW, etc. – Individual motor control functions

Fwd(), Back(), Turn_Left(), etc. – High-level movement functions

loop() – Obstacle detection and navigation logic
