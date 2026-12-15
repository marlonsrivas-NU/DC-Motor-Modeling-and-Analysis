/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: PartC_Speed_Hardware_data.c
 *
 * Code generated for Simulink model 'PartC_Speed_Hardware'.
 *
 * Model version                  : 1.42
 * Simulink Coder version         : 26.2 (R2026b) 22-May-2026
 * C/C++ source code generated on : Mon Dec 14 18:42:01 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Atmel->AVR
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "PartC_Speed_Hardware.h"

/* Block parameters (default storage) */
P_PartC_Speed_Hardware_T PartC_Speed_Hardware_P = {
  /* Computed Parameter: Saturation_UpperSat
   * Referenced by: '<Root>/Saturation'
   */
  { { 0UL, 0UL, 0xFF000000UL, 0UL } },

  /* Computed Parameter: Saturation_LowerSat
   * Referenced by: '<Root>/Saturation'
   */
  { { 0UL, 0UL, 0UL, 0UL } },

  /* Expression: 1
   * Referenced by: '<Root>/Constant'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant1'
   */
  0.0,

  /* Computed Parameter: Kp_Gain
   * Referenced by: '<Root>/Kp'
   */
  { { 0UL, 0x64000000UL } },

  /* Computed Parameter: KI_Gain
   * Referenced by: '<Root>/KI'
   */
  { { 0UL, 0x64000000UL } },

  /* Computed Parameter: DiscreteTimeIntegrator_IC
   * Referenced by: '<Root>/Discrete-Time Integrator'
   */
  { { 0UL, 0UL } },

  /* Computed Parameter: UnitDelay_InitialCondition
   * Referenced by: '<Root>/Unit Delay'
   */
  0L,

  /* Computed Parameter: Gain_Gain
   * Referenced by: '<Root>/Gain'
   */
  1562579056L,

  /* Computed Parameter: Gain1_Gain
   * Referenced by: '<Root>/Gain1'
   */
  61500U
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
