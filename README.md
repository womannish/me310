# PID Control & System Analysis

A control-systems laboratory implementation using **Arduino Due, MATLAB/Octave, encoder feedback, PID control, and timer-based sampling**.

## Overview

The lab work develops a complete workflow for controlling a Permanent Magnet DC (PMDC) motor:

```text
System Identification
        ↓
Motor Model
        ↓
Controller Design
        ↓
PID Implementation
        ↓
Precise Timer-Based Sampling
        ↓
Encoder Feedback & Data Logging
```

The experiments cover motor modeling, PID control, pole-location based gain selection, and precise real-time execution.

## Experiments

### Experiment 5 — Timer Counter & Precise Control Timing

Implemented periodic control execution using the **Timer Counter (TC)** module on Arduino Due.

Key work:
- Configured periodic timer interrupts using the Arduino Due Timer Counter.
- Executed control computations inside interrupt handlers at a fixed sampling frequency.
- Used PWM for actuator control and quadrature encoder feedback for motor measurements.
- Logged velocity data through serial communication with Octave.
- Worked with a **10 ms sampling period (100 Hz)** for velocity data acquisition.

### Experiment 6 — PID Control of a PMDC Motor

Implemented closed-loop position control of a PMDC motor using encoder feedback.

Key work:
- Implemented **P, PD, and PID** controllers on a microcontroller.
- Used encoder counts as the feedback signal for angular position.
- Added **integral action and anti-windup** to reduce steady-state error.
- Tuned controller gains experimentally while maintaining negative feedback.
- Studied the individual roles of proportional, integral, and derivative terms.

### Experiment 7 — PMDC Motor System Identification

Identified the governing differential equation parameters of the physical PMDC motor.

Key work:
- Collected steady-state encoder and timing data at multiple motor duty cycles.
- Identified coefficients of the motor model from voltage and angular-velocity data.
- Estimated the motor time constant using step-response measurements.
- Processed experimental data and calculations in **Octave**.
- Obtained model parameters for subsequent controller design.

The identified model follows the form:

```text
a θ̈m + b θ̇m + c = V(t)
```

### Experiment 8 — Pole-Location Based PID Gain Selection

Designed controller gains using closed-loop pole locations and implemented them on hardware.

Key work:
- Used **root-locus based pole selection** for controller design in Octave.
- Designed an initial PD controller and selected gains from the desired pole locations.
- Discretized the controller using a **2 ms sampling interval**.
- Implemented the controller using a **500 Hz timer-based control loop**.
- Added integral action to reduce remaining steady-state error.
- Validated stability and oscillatory behavior through hardware experiments.

## Technologies

- **C++ / Arduino**
- **Arduino Due**
- **Octave / MATLAB**
- **Control Systems Toolbox**
- **Timer Counter interrupts**
- **PWM**
- **Quadrature encoder**
- **Serial data logging**

## Core Concepts

- Feedback control
- PID control
- P / PD / PID tuning
- Steady-state error
- Anti-windup
- System identification
- PMDC motor modeling
- Pole placement
- Root locus
- Closed-loop stability
- Timer-based sampling
- Real-time control
- Encoder feedback
- PWM actuator control

## Hardware & Software Workflow

### Hardware

- Arduino Due
- Permanent Magnet DC motor
- Quadrature encoder
- PWM-based motor actuation

### Software

- Arduino IDE for embedded implementation
- Octave for system identification, controller design, analysis, and data processing

## Key Learning

The lab connects mathematical control-system concepts with physical implementation by moving from **motor identification → controller design → real-time hardware validation**.


A suggested organization is:

