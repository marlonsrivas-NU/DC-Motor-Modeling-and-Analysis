# DC Motor Modeling and Analysis

**ME 5245 — Mechatronics | Northeastern University**

A study of a geared DC motor using physical experiments, MATLAB, Simulink, and Simscape Electrical. The project investigates motor response to PWM inputs, estimates motor parameters from measured data, compares hardware and simulation results, and explores motor speed and position control.

## Project Work

The repository contains the following major project components:

- Encoder measurement and conversion of counts into shaft position and speed
- Open-loop motor response testing at different PWM duty cycles
- DC gain and time-constant estimation from step-response data
- Physics-based motor modeling in Simscape Electrical
- Frequency-domain analysis and low-pass filtering
- Closed-loop speed and position control
- Hardware and simulation comparisons
- A bonus closed-loop position implementation and cascaded low-pass filter study

## Hardware

- Pololu 172:1 LP 6 V geared DC motor with quadrature encoder
- Arduino Uno R3
- L293D H-bridge motor driver
- Five-AA battery supply

## Software

- MATLAB
- Simulink
- Simscape Electrical
- Arduino IDE
- MATLAB Arduino support and support for Simulink

## Repository Organization

### `arduino_code/`

- `arduino_code_original/arduino_code_original.ino` — original Arduino implementation used for the project experiments.

### `MATLAB/`

#### `MATLAB/Part_A/`

Encoder and speed-measurement models and data:

- `PartA_Encoder_AB.slx` — quadrature encoder A/B channel implementation
- `PartA_Position_Speed.slx` — position and speed processing model
- `PartA_Speed_HW_20s.mat` — hardware speed data

#### `MATLAB/Part_B/`

Motor modeling and filtering work, organized by task:

- `Task1/` — open-loop motor simulation
- `Task2/` — reversed or alternate motor-response model
- `Task3/` — calibrated and comparison models, plus low-pass filter testing

#### `MATLAB/Part_C/`

Closed-loop control experiments:

- `Position_Control/` — hardware and Simscape position-control models, measurement data, plots, and helper scripts
- `Speed_Control/` — hardware and Simscape speed-control models, $K_p = 150$ comparison data, plots, and helper scripts
- `pictures/` — hardware, simulation, and comparison plots

### `Resources/`

Reference material and project documents:

- `ME_5245_Mechatronics_F26_Project.pdf` — course project specification
- `Wiring_diagram.pdf` — motor and Arduino wiring diagram
- `l293d.pdf` — L293D H-bridge reference
- `PartB/` — project report and supporting deliverable for Part B

### `bonus/`

Additional work beyond the main project:

- `MATLAB/cascaded_lowpass.slx` — cascaded low-pass filter simulation
- `MATLAB/low_pass_cascaded_filters.m` — MATLAB filter analysis script
- `MATLAB/PartA_Speed_HW_20s.mat` — bonus experiment measurement data
- `arduino_code_closed_loop_pos/` — Arduino implementation for closed-loop position control
- `pictures/` — filter circuit and response plots

## Encoder and Speed Calculation

The encoder provides 48 counts per motor-shaft revolution. At the approximately 171.79:1 gearbox ratio, this corresponds to approximately 8,246 counts per output-shaft revolution.

Speed can be estimated from encoder count changes using:

```text
output speed (rpm) = Δcounts × 60 / (encoder counts per output revolution × sample time)
```

The models use a 10 ms analysis interval. Open-loop PWM tests compare 30%, 50%, and 70% duty cycles without speed feedback changing the command.

## Running the MATLAB and Simulink Models

1. Clone the repository and open MATLAB with the repository root on the MATLAB path.
2. Navigate to the relevant folder under `MATLAB/Part_A`, `MATLAB/Part_B`, or `MATLAB/Part_C`.
3. Run `load_necessary_data.m` when present before opening or executing that section's model.
4. Open the appropriate `.slx` model in Simulink.
5. Select the hardware or Simscape model depending on whether the experiment should use the Arduino or simulation-only components.
6. Run the model and inspect signals saved by the `To Workspace` blocks.

Hardware models require the MATLAB Arduino support package, the correct USB connection, the motor driver and motor wiring, and a suitable power supply. Simscape models require an available Simscape Electrical installation and a properly configured simulation solver.

## Arduino

Open `arduino_code/arduino_code_original/arduino_code_original.ino` in the Arduino IDE for the primary implementation. The bonus position-control implementation is located at:

```text
bonus/arduino_code_closed_loop_pos/arduino_code_closed_loop_pos.ino
```

Verify the pin assignments, motor voltage, battery supply, and encoder wiring against `Resources/Wiring_diagram.pdf` before running hardware code.

## Project Context

Developed as coursework for **ME 5245 — Mechatronics** at Northeastern University.
