# Mechatronics-Project
Me5245 Project
# DC Motor Modeling and Analysis

**ME 5245 — Mechatronics | Northeastern University**

A study of a geared DC motor using physical experiments, MATLAB, Simulink, and Simscape Electrical. The project examines how motor speed responds to PWM inputs, how the measured behavior can be approximated mathematically, and how simulation results compare with the hardware. It also includes signal-analysis work using FFTs and an RC filter model.

## Project Overview

The project combines hardware measurements and simulation to investigate the electrical and mechanical behavior of a DC motor. The main activities include:

- Acquiring encoder measurements and converting counts into shaft speed.
- Measuring open-loop speed responses under different PWM duty cycles.
- Estimating DC gain and time constant from step-response data.
- Developing a physics-based motor model in Simscape Electrical.
- Comparing measured and simulated motor behavior, including sources of mismatch.
- Exploring frequency-domain analysis and RC filtering of recorded signals.

## Hardware and Software

**Hardware**
- Pololu 172:1 LP 6 V gearmotor with quadrature encoder (171.79:1 nominal gear ratio)
- Arduino Uno R3
- L293D H-bridge motor driver
- Five-AA battery supply

**Software**
- MATLAB
- Simulink and Simscape Electrical
- Arduino support for Simulink

## Experimental Work

### Encoder Measurement and Speed Estimation

The motor encoder provides 48 quadrature counts per motor-shaft revolution, corresponding to approximately 8,246 counts per output-shaft revolution after the gearbox. Encoder counts are sampled and converted to output-shaft speed in RPM.

### Open-Loop PWM Tests

Open-loop hardware experiments were conducted at **30%, 50%, and 70% PWM duty cycles**. Each test recorded the motor response to a step command, allowing comparison of steady-state speed and estimation of approximate first-order model parameters.

The experiments use a 10 ms analysis sampling interval and do not use speed feedback to modify the PWM command.

### Motor Modeling in Simscape

A motor model was constructed using electrical and mechanical components, including a DC Motor, Simple Gear, PWM voltage control, and H-bridge. Simulated responses were compared with the experimental measurements to assess the limitations of the initial model and explore calibration under matching conditions.

### Frequency-Domain and Filtering Analysis

MATLAB FFT analysis is used to inspect frequency components of recorded signals. An RC circuit implemented in Simscape Electrical provides a way to compare time-domain input/output behavior and examine attenuation of signal components. This analysis is separate from the motor's open-loop system-identification tests.

## Repository Organization

The repository contains project reports, simulation models, MATLAB scripts, and measurement data. See the folders and filenames in the repository for the available experiments and models.

## Running the Work

1. Open the relevant `.slx` model in Simulink and check the required hardware or Simscape configuration.
2. Open the corresponding MATLAB script and make sure its referenced `.mat` or other data files are available on the MATLAB path.
3. For a Simulink simulation, run the model and extract signals saved by **To Workspace** blocks from the `Simulink.SimulationOutput` object as needed.
4. Run the analysis script to reproduce the associated plots or calculations.

Hardware-connected models require the appropriate Arduino support package, physical wiring, and motor supply. Simscape models may also require a Solver Configuration block and Electrical Reference.

## References

- [Pololu 172:1 gearmotor product page](https://www.pololu.com/product/4828)
- [MathWorks — DC Motor (Simscape Electrical)](https://www.mathworks.com/help/simscape-electrical/ref/dcmotor.html)

## Project Context

Developed as coursework for **ME 5245 — Mechatronics** at Northeastern University.
