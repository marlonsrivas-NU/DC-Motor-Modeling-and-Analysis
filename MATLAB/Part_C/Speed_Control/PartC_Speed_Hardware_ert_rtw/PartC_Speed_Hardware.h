/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: PartC_Speed_Hardware.h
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

#ifndef PartC_Speed_Hardware_h_
#define PartC_Speed_Hardware_h_
#ifndef PartC_Speed_Hardware_COMMON_INCLUDES_
#define PartC_Speed_Hardware_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_extmode.h"
#include "sysran_types.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#endif                               /* PartC_Speed_Hardware_COMMON_INCLUDES_ */

#include "PartC_Speed_Hardware_types.h"
#include "multiword_types.h"
#include <math.h>
#include "MW_target_hardware_resources.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetRTWExtModeInfo
#define rtmGetRTWExtModeInfo(rtm)      ((rtm)->extModeInfo)
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                (&)
#endif

/* Block signals (default storage) */
typedef struct {
  int256m_T r;
  int256m_T r1;
  int128m_T Sum1;                      /* '<Root>/Sum1' */
  int128m_T r2;
  int128m_T r3;
  int128m_T r4;
  int64m_T Gain;                       /* '<Root>/Gain' */
  uint32_T Gain1;                      /* '<Root>/Gain1' */
} B_PartC_Speed_Hardware_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  codertarget_arduinobase_inter_T obj; /* '<Root>/Analog Input' */
  codertarget_arduinobase_block_T obj_m;/* '<Root>/Digital Output 2' */
  codertarget_arduinobase_block_T obj_j;/* '<Root>/Digital Output 1' */
  codertarget_arduinobase_int_m_T obj_p;/* '<Root>/Encoder' */
  codertarget_arduinobase_in_mb_T obj_n;/* '<Root>/PWM' */
  int64m_T DiscreteTimeIntegrator_DSTATE;/* '<Root>/Discrete-Time Integrator' */
  int32_T UnitDelay_DSTATE;            /* '<Root>/Unit Delay' */
} DW_PartC_Speed_Hardware_T;

/* Parameters (default storage) */
struct P_PartC_Speed_Hardware_T_ {
  int128m_T Saturation_UpperSat;      /* Computed Parameter: Saturation_UpperSat
                                       * Referenced by: '<Root>/Saturation'
                                       */
  int128m_T Saturation_LowerSat;      /* Computed Parameter: Saturation_LowerSat
                                       * Referenced by: '<Root>/Saturation'
                                       */
  real_T Constant_Value;               /* Expression: 1
                                        * Referenced by: '<Root>/Constant'
                                        */
  real_T Constant1_Value;              /* Expression: 0
                                        * Referenced by: '<Root>/Constant1'
                                        */
  int64m_T Kp_Gain;                    /* Computed Parameter: Kp_Gain
                                        * Referenced by: '<Root>/Kp'
                                        */
  int64m_T KI_Gain;                    /* Computed Parameter: KI_Gain
                                        * Referenced by: '<Root>/KI'
                                        */
  int64m_T DiscreteTimeIntegrator_IC;
                                /* Computed Parameter: DiscreteTimeIntegrator_IC
                                 * Referenced by: '<Root>/Discrete-Time Integrator'
                                 */
  int32_T UnitDelay_InitialCondition;
                               /* Computed Parameter: UnitDelay_InitialCondition
                                * Referenced by: '<Root>/Unit Delay'
                                */
  int32_T Gain_Gain;                   /* Computed Parameter: Gain_Gain
                                        * Referenced by: '<Root>/Gain'
                                        */
  uint16_T Gain1_Gain;                 /* Computed Parameter: Gain1_Gain
                                        * Referenced by: '<Root>/Gain1'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_PartC_Speed_Hardware_T {
  const char_T *errorStatus;
  RTWExtModeInfo *extModeInfo;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    uint32_T checksums[4];
  } Sizes;

  /*
   * SpecialInfo:
   * The following substructure contains special information
   * related to other components that are dependent on RTW.
   */
  struct {
    const void *mappingInfo;
  } SpecialInfo;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    time_T tFinal;
    boolean_T stopRequestedFlag;
  } Timing;
};

/* Block parameters (default storage) */
extern P_PartC_Speed_Hardware_T PartC_Speed_Hardware_P;

/* Block signals (default storage) */
extern B_PartC_Speed_Hardware_T PartC_Speed_Hardware_B;

/* Block states (default storage) */
extern DW_PartC_Speed_Hardware_T PartC_Speed_Hardware_DW;

/* Model entry point functions */
extern void PartC_Speed_Hardware_initialize(void);
extern void PartC_Speed_Hardware_step(void);
extern void PartC_Speed_Hardware_terminate(void);

/* Real-time Model object */
extern RT_MODEL_PartC_Speed_Hardware_T *const PartC_Speed_Hardware_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'PartC_Speed_Hardware'
 */
#endif                                 /* PartC_Speed_Hardware_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
