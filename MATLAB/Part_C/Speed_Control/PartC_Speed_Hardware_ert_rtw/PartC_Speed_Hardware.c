/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: PartC_Speed_Hardware.c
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
#include "MW_AnalogIn.h"
#include "MW_ArduinoEncoder.h"
#include "MW_PWM.h"
#include "MW_arduino_digitalio.h"
#include "PartC_Speed_Hardware_private.h"
#include "rtwtypes.h"
#include "multiword_types.h"
#include <math.h>

/* Block signals (default storage) */
B_PartC_Speed_Hardware_T PartC_Speed_Hardware_B;

/* Block states (default storage) */
DW_PartC_Speed_Hardware_T PartC_Speed_Hardware_DW;

/* Real-time model */
static RT_MODEL_PartC_Speed_Hardware_T PartC_Speed_Hardware_M_;
RT_MODEL_PartC_Speed_Hardware_T *const PartC_Speed_Hardware_M =
  &PartC_Speed_Hardware_M_;
void sMultiWordMul(const uint32_T u1[], int16_T n1, const uint32_T u2[], int16_T
                   n2, uint32_T y[], int16_T n)
{
  uint32_T a0;
  uint32_T a1;
  uint32_T b1;
  uint32_T cb;
  uint32_T cb1;
  uint32_T cb2;
  uint32_T u1i;
  uint32_T w01;
  uint32_T w10;
  uint32_T yk;
  int16_T i;
  int16_T j;
  int16_T k;
  int16_T ni;
  boolean_T isNegative1;
  boolean_T isNegative2;
  isNegative1 = ((u1[n1 - 1] & 2147483648UL) != 0UL);
  isNegative2 = ((u2[n2 - 1] & 2147483648UL) != 0UL);
  cb1 = 1UL;

  /* Initialize output to zero */
  for (k = 0; k < n; k++) {
    y[k] = 0UL;
  }

  for (i = 0; i < n1; i++) {
    cb = 0UL;
    u1i = u1[i];
    if (isNegative1) {
      u1i = ~u1i + cb1;
      cb1 = (uint32_T)(u1i < cb1);
    }

    a1 = u1i >> 16U;
    a0 = u1i & 65535UL;
    cb2 = 1UL;
    ni = n - i;
    ni = n2 <= ni ? n2 : ni;
    k = i;
    for (j = 0; j < ni; j++) {
      yk = y[k];
      u1i = u2[j];
      if (isNegative2) {
        u1i = ~u1i + cb2;
        cb2 = (uint32_T)(u1i < cb2);
      }

      b1 = u1i >> 16U;
      u1i &= 65535UL;
      w10 = a1 * u1i;
      w01 = a0 * b1;
      yk += cb;
      cb = (uint32_T)(yk < cb);
      u1i *= a0;
      yk += u1i;
      cb += (uint32_T)(yk < u1i);
      u1i = w10 << 16U;
      yk += u1i;
      cb += (uint32_T)(yk < u1i);
      u1i = w01 << 16U;
      yk += u1i;
      cb += (uint32_T)(yk < u1i);
      y[k] = yk;
      cb += w10 >> 16U;
      cb += w01 >> 16U;
      cb += a1 * b1;
      k++;
    }

    if (k < n) {
      y[k] = cb;
    }
  }

  /* Apply sign */
  if (isNegative1 != isNegative2) {
    cb = 1UL;
    for (k = 0; k < n; k++) {
      yk = ~y[k] + cb;
      y[k] = yk;
      cb = (uint32_T)(yk < cb);
    }
  }
}

void MultiWordSub(const uint32_T u1[], const uint32_T u2[], uint32_T y[],
                  int16_T n)
{
  uint32_T borrow = 0UL;
  uint32_T u1i;
  uint32_T yi;
  int16_T i;
  for (i = 0; i < n; i++) {
    u1i = u1[i];
    yi = (u1i - u2[i]) - borrow;
    y[i] = yi;
    borrow = borrow != 0UL ? (uint32_T)(yi >= u1i) : (uint32_T)(yi > u1i);
  }
}

void uMultiWord2MultiWord(const uint32_T u1[], int16_T n1, uint32_T y[], int16_T
  n)
{
  int16_T i;
  int16_T nm;
  nm = n1 < n ? n1 : n;
  for (i = 0; i < nm; i++) {
    y[i] = u1[i];
  }

  if (n > n1) {
    for (i = nm; i < n; i++) {
      y[i] = 0UL;
    }
  }
}

void uMultiWordShl(const uint32_T u1[], int16_T n1, uint16_T n2, uint32_T y[],
                   int16_T n)
{
  uint32_T u1i;
  uint32_T yi;
  uint32_T ys;
  int16_T i;
  int16_T nb;
  int16_T nc;
  uint16_T nl;
  nb = (int16_T)(n2 >> 5);
  ys = (u1[n1 - 1] & 2147483648UL) != 0UL ? MAX_uint32_T : 0UL;
  nc = nb > n ? n : nb;
  u1i = 0UL;
  for (i = 0; i < nc; i++) {
    y[i] = 0UL;
  }

  if (nb < n) {
    nl = n2 - ((uint16_T)nb << 5);
    nb += n1;
    if (nb > n) {
      nb = n;
    }

    nb -= i;
    if (nl > 0U) {
      for (nc = 0; nc < nb; nc++) {
        yi = u1i >> (32U - nl);
        u1i = u1[nc];
        y[i] = u1i << nl | yi;
        i++;
      }

      if (i < n) {
        y[i] = u1i >> (32U - nl) | ys << nl;
        i++;
      }
    } else {
      for (nc = 0; nc < nb; nc++) {
        y[i] = u1[nc];
        i++;
      }
    }
  }

  while (i < n) {
    y[i] = ys;
    i++;
  }
}

void uLong2MultiWord(uint32_T u, uint32_T y[], int16_T n)
{
  int16_T i;
  y[0] = u;
  for (i = 1; i < n; i++) {
    y[i] = 0UL;
  }
}

void MultiWordAdd(const uint32_T u1[], const uint32_T u2[], uint32_T y[],
                  int16_T n)
{
  uint32_T carry = 0UL;
  uint32_T u1i;
  uint32_T yi;
  int16_T i;
  for (i = 0; i < n; i++) {
    u1i = u1[i];
    yi = (u1i + u2[i]) + carry;
    y[i] = yi;
    carry = carry != 0UL ? (uint32_T)(yi <= u1i) : (uint32_T)(yi < u1i);
  }
}

void sMultiWord2MultiWord(const uint32_T u1[], int16_T n1, uint32_T y[], int16_T
  n)
{
  uint32_T u1i;
  int16_T i;
  int16_T nm;
  nm = n1 < n ? n1 : n;
  for (i = 0; i < nm; i++) {
    y[i] = u1[i];
  }

  if (n > n1) {
    u1i = (u1[n1 - 1] & 2147483648UL) != 0UL ? MAX_uint32_T : 0UL;
    for (i = nm; i < n; i++) {
      y[i] = u1i;
    }
  }
}

void sMultiWordShr(const uint32_T u1[], int16_T n1, uint16_T n2, uint32_T y[],
                   int16_T n)
{
  uint32_T u1i;
  uint32_T yi;
  uint32_T ys;
  int16_T i;
  int16_T i1;
  int16_T nb;
  int16_T nc;
  uint16_T nr;
  nb = (int16_T)(n2 >> 5);
  i = 0;
  ys = (u1[n1 - 1] & 2147483648UL) != 0UL ? MAX_uint32_T : 0UL;
  if (nb < n1) {
    nc = n + nb;
    if (nc > n1) {
      nc = n1;
    }

    nr = n2 - ((uint16_T)nb << 5);
    if (nr > 0U) {
      u1i = u1[nb];
      for (i1 = nb + 1; i1 < nc; i1++) {
        yi = u1i >> nr;
        u1i = u1[i1];
        y[i] = u1i << (32U - nr) | yi;
        i++;
      }

      y[i] = (nc < n1 ? u1[nc] : ys) << (32U - nr) | u1i >> nr;
      i++;
    } else {
      for (i1 = nb; i1 < nc; i1++) {
        y[i] = u1[i1];
        i++;
      }
    }
  }

  while (i < n) {
    y[i] = ys;
    i++;
  }
}

boolean_T sMultiWordGt(const uint32_T u1[], const uint32_T u2[], int16_T n)
{
  return sMultiWordCmp(u1, u2, n) > 0;
}

int16_T sMultiWordCmp(const uint32_T u1[], const uint32_T u2[], int16_T n)
{
  uint32_T su1;
  uint32_T u2i;
  int16_T i;
  int16_T y;
  su1 = u1[n - 1] & 2147483648UL;
  if ((u2[n - 1] & 2147483648UL) != su1) {
    y = su1 != 0UL ? -1 : 1;
  } else {
    y = 0;
    i = n;
    while ((y == 0) && (i > 0)) {
      i--;
      su1 = u1[i];
      u2i = u2[i];
      if (su1 != u2i) {
        y = su1 > u2i ? 1 : -1;
      }
    }
  }

  return y;
}

boolean_T sMultiWordLt(const uint32_T u1[], const uint32_T u2[], int16_T n)
{
  return sMultiWordCmp(u1, u2, n) < 0;
}

real_T sMultiWord2Double(const uint32_T u1[], int16_T n1, int16_T e1)
{
  real_T y;
  uint32_T cb;
  uint32_T u1i;
  int16_T exp_0;
  int16_T i;
  y = 0.0;
  exp_0 = e1;
  if ((u1[n1 - 1] & 2147483648UL) != 0UL) {
    cb = 1UL;
    for (i = 0; i < n1; i++) {
      u1i = ~u1[i];
      cb += u1i;
      y -= ldexp(cb, exp_0);
      cb = (uint32_T)(cb < u1i);
      exp_0 += 32;
    }
  } else {
    for (i = 0; i < n1; i++) {
      y += ldexp(u1[i], exp_0);
      exp_0 += 32;
    }
  }

  return y;
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

/* Model step function */
void PartC_Speed_Hardware_step(void)
{
  int64m_T rtb_Sum;
  int64m_T tmp_1;
  uint64m_T tmp_2;
  uint64m_T tmp_3;
  real_T u0;
  int32_T rtb_Encoder_0;
  uint32_T tmp;
  uint32_T tmp_0;
  uint16_T b_varargout_1;
  uint8_T tmp_4;
  static const int128m_T tmp_5 = { { 1202590843UL, 1342177UL, 0UL, 0UL }/* chunks */
  };

  /* MATLABSystem: '<Root>/Analog Input' */
  PartC_Speed_Hardware_DW.obj.AnalogInDriverObj.MW_ANALOGIN_HANDLE =
    MW_AnalogIn_GetHandle(14UL);
  MW_AnalogInSingle_ReadResult
    (PartC_Speed_Hardware_DW.obj.AnalogInDriverObj.MW_ANALOGIN_HANDLE,
     &b_varargout_1, MW_ANALOGIN_UINT16);

  /* Gain: '<Root>/Gain1' incorporates:
   *  MATLABSystem: '<Root>/Analog Input'
   * */
  PartC_Speed_Hardware_B.Gain1 = (uint32_T)PartC_Speed_Hardware_P.Gain1_Gain *
    b_varargout_1;

  /* MATLABSystem: '<Root>/Encoder' */
  if (PartC_Speed_Hardware_DW.obj_p.TunablePropsChanged) {
    PartC_Speed_Hardware_DW.obj_p.TunablePropsChanged = false;
  }

  MW_EncoderRead(PartC_Speed_Hardware_DW.obj_p.Index, &rtb_Encoder_0);

  /* Gain: '<Root>/Gain' incorporates:
   *  MATLABSystem: '<Root>/Encoder'
   *  Sum: '<Root>/Subtract'
   *  UnitDelay: '<Root>/Unit Delay'
   */
  tmp = (uint32_T)PartC_Speed_Hardware_P.Gain_Gain;
  tmp_0 = (uint32_T)(rtb_Encoder_0 - PartC_Speed_Hardware_DW.UnitDelay_DSTATE);
  sMultiWordMul(&tmp, 1, &tmp_0, 1, &PartC_Speed_Hardware_B.Gain.chunks[0U], 2);

  /* Sum: '<Root>/Sum' incorporates:
   *  Gain: '<Root>/Gain'
   *  Gain: '<Root>/Gain1'
   */
  uLong2MultiWord(PartC_Speed_Hardware_B.Gain1, &tmp_3.chunks[0U], 2);
  uMultiWordShl(&tmp_3.chunks[0U], 2, 10U, &tmp_2.chunks[0U], 2);
  uMultiWord2MultiWord(&tmp_2.chunks[0U], 2, &tmp_1.chunks[0U], 2);
  MultiWordSub(&tmp_1.chunks[0U], &PartC_Speed_Hardware_B.Gain.chunks[0U],
               &rtb_Sum.chunks[0U], 2);

  /* Gain: '<Root>/Kp' */
  sMultiWordMul(&PartC_Speed_Hardware_P.Kp_Gain.chunks[0U], 2, &rtb_Sum.chunks
                [0U], 2, &PartC_Speed_Hardware_B.r2.chunks[0U], 4);

  /* Gain: '<Root>/KI' incorporates:
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator'
   */
  tmp_1 = PartC_Speed_Hardware_DW.DiscreteTimeIntegrator_DSTATE;
  sMultiWordMul(&PartC_Speed_Hardware_P.KI_Gain.chunks[0U], 2,
                &PartC_Speed_Hardware_DW.DiscreteTimeIntegrator_DSTATE.chunks[0U],
                2, &PartC_Speed_Hardware_B.r4.chunks[0U], 4);

  /* Sum: '<Root>/Sum1' */
  sMultiWordMul(&PartC_Speed_Hardware_B.r4.chunks[0U], 4, &tmp_5.chunks[0U], 4,
                &PartC_Speed_Hardware_B.r1.chunks[0U], 8);
  sMultiWordShr(&PartC_Speed_Hardware_B.r1.chunks[0U], 8, 59U,
                &PartC_Speed_Hardware_B.r.chunks[0U], 8);
  sMultiWord2MultiWord(&PartC_Speed_Hardware_B.r.chunks[0U], 8,
                       &PartC_Speed_Hardware_B.r3.chunks[0U], 4);
  MultiWordAdd(&PartC_Speed_Hardware_B.r2.chunks[0U],
               &PartC_Speed_Hardware_B.r3.chunks[0U],
               &PartC_Speed_Hardware_B.Sum1.chunks[0U], 4);

  /* MATLABSystem: '<Root>/PWM' */
  PartC_Speed_Hardware_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_GetHandle
    (11UL);

  /* Saturate: '<Root>/Saturation' */
  if (sMultiWordGt(&PartC_Speed_Hardware_B.Sum1.chunks[0U],
                   &PartC_Speed_Hardware_P.Saturation_UpperSat.chunks[0U], 4)) {
    PartC_Speed_Hardware_B.Sum1 = PartC_Speed_Hardware_P.Saturation_UpperSat;
  } else if (sMultiWordLt(&PartC_Speed_Hardware_B.Sum1.chunks[0U],
                          &PartC_Speed_Hardware_P.Saturation_LowerSat.chunks[0U],
              4)) {
    PartC_Speed_Hardware_B.Sum1 = PartC_Speed_Hardware_P.Saturation_LowerSat;
  }

  /* End of Saturate: '<Root>/Saturation' */

  /* MATLABSystem: '<Root>/PWM' */
  u0 = sMultiWord2Double(&PartC_Speed_Hardware_B.Sum1.chunks[0U], 4, 0) *
    3.2311742677852644E-27;
  if (!(u0 <= 255.0)) {
    u0 = 255.0;
  }

  if (!(u0 >= 0.0)) {
    u0 = 0.0;
  }

  MW_PWM_SetDutyCycle(PartC_Speed_Hardware_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE,
                      u0);

  /* MATLABSystem: '<Root>/Digital Output 1' incorporates:
   *  Constant: '<Root>/Constant'
   */
  u0 = rt_roundd_snf(PartC_Speed_Hardware_P.Constant_Value);
  if (u0 < 256.0) {
    if (u0 >= 0.0) {
      tmp_4 = (uint8_T)u0;
    } else {
      tmp_4 = 0U;
    }
  } else {
    tmp_4 = MAX_uint8_T;
  }

  writeDigitalPin(10, tmp_4);

  /* End of MATLABSystem: '<Root>/Digital Output 1' */

  /* MATLABSystem: '<Root>/Digital Output 2' incorporates:
   *  Constant: '<Root>/Constant1'
   */
  u0 = rt_roundd_snf(PartC_Speed_Hardware_P.Constant1_Value);
  if (u0 < 256.0) {
    if (u0 >= 0.0) {
      tmp_4 = (uint8_T)u0;
    } else {
      tmp_4 = 0U;
    }
  } else {
    tmp_4 = MAX_uint8_T;
  }

  writeDigitalPin(9, tmp_4);

  /* End of MATLABSystem: '<Root>/Digital Output 2' */

  /* Update for UnitDelay: '<Root>/Unit Delay' incorporates:
   *  MATLABSystem: '<Root>/Encoder'
   */
  PartC_Speed_Hardware_DW.UnitDelay_DSTATE = rtb_Encoder_0;

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' incorporates:
   *  Sum: '<Root>/Sum'
   */
  MultiWordAdd(&PartC_Speed_Hardware_DW.DiscreteTimeIntegrator_DSTATE.chunks[0U],
               &rtb_Sum.chunks[0U], &tmp_1.chunks[0U], 2);
  PartC_Speed_Hardware_DW.DiscreteTimeIntegrator_DSTATE = tmp_1;

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The resolution of this integer timer is 0.01, which is the step size
   * of the task. Size of "clockTick0" ensures timer will not overflow during the
   * application lifespan selected.
   */
  PartC_Speed_Hardware_M->Timing.clockTick0++;
}

/* Model initialize function */
void PartC_Speed_Hardware_initialize(void)
{
  /* Registration code */
  rtmSetTFinal(PartC_Speed_Hardware_M, 20.0);

  /* External mode info */
  PartC_Speed_Hardware_M->Sizes.checksums[0] = (797853226U);
  PartC_Speed_Hardware_M->Sizes.checksums[1] = (2814086629U);
  PartC_Speed_Hardware_M->Sizes.checksums[2] = (2005344904U);
  PartC_Speed_Hardware_M->Sizes.checksums[3] = (1567458008U);

  {
    static const sysRanDType rtAlwaysEnabled = SUBSYS_RAN_BC_ENABLE;
    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[6];
    PartC_Speed_Hardware_M->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = &rtAlwaysEnabled;
    systemRan[2] = &rtAlwaysEnabled;
    systemRan[3] = &rtAlwaysEnabled;
    systemRan[4] = &rtAlwaysEnabled;
    systemRan[5] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr(PartC_Speed_Hardware_M->extModeInfo,
      &PartC_Speed_Hardware_M->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr(PartC_Speed_Hardware_M->extModeInfo,
                        PartC_Speed_Hardware_M->Sizes.checksums);
    rteiSetTFinalTicks(PartC_Speed_Hardware_M->extModeInfo, 2000);
  }

  /* InitializeConditions for UnitDelay: '<Root>/Unit Delay' */
  PartC_Speed_Hardware_DW.UnitDelay_DSTATE =
    PartC_Speed_Hardware_P.UnitDelay_InitialCondition;

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  PartC_Speed_Hardware_DW.DiscreteTimeIntegrator_DSTATE =
    PartC_Speed_Hardware_P.DiscreteTimeIntegrator_IC;

  /* Start for MATLABSystem: '<Root>/Analog Input' */
  PartC_Speed_Hardware_DW.obj.matlabCodegenIsDeleted = false;
  PartC_Speed_Hardware_DW.obj.isInitialized = 1L;
  PartC_Speed_Hardware_DW.obj.AnalogInDriverObj.MW_ANALOGIN_HANDLE =
    MW_AnalogInSingle_Open(14UL);
  PartC_Speed_Hardware_DW.obj.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/Encoder' */
  PartC_Speed_Hardware_DW.obj_p.Index = 0U;
  PartC_Speed_Hardware_DW.obj_p.matlabCodegenIsDeleted = false;
  PartC_Speed_Hardware_DW.obj_p.isInitialized = 1L;
  MW_EncoderSetup(2UL, 3UL, &PartC_Speed_Hardware_DW.obj_p.Index);
  PartC_Speed_Hardware_DW.obj_p.isSetupComplete = true;
  PartC_Speed_Hardware_DW.obj_p.TunablePropsChanged = false;

  /* InitializeConditions for MATLABSystem: '<Root>/Encoder' */
  MW_EncoderReset(PartC_Speed_Hardware_DW.obj_p.Index);

  /* Start for MATLABSystem: '<Root>/PWM' */
  PartC_Speed_Hardware_DW.obj_n.matlabCodegenIsDeleted = false;
  PartC_Speed_Hardware_DW.obj_n.isInitialized = 1L;
  PartC_Speed_Hardware_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_Open(11UL,
    0.0, 0.0);
  PartC_Speed_Hardware_DW.obj_n.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/Digital Output 1' */
  PartC_Speed_Hardware_DW.obj_j.matlabCodegenIsDeleted = false;
  PartC_Speed_Hardware_DW.obj_j.isInitialized = 1L;
  digitalIOSetup(10, 1);
  PartC_Speed_Hardware_DW.obj_j.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/Digital Output 2' */
  PartC_Speed_Hardware_DW.obj_m.matlabCodegenIsDeleted = false;
  PartC_Speed_Hardware_DW.obj_m.isInitialized = 1L;
  digitalIOSetup(9, 1);
  PartC_Speed_Hardware_DW.obj_m.isSetupComplete = true;
}

/* Model terminate function */
void PartC_Speed_Hardware_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/Analog Input' */
  if (!PartC_Speed_Hardware_DW.obj.matlabCodegenIsDeleted) {
    PartC_Speed_Hardware_DW.obj.matlabCodegenIsDeleted = true;
    if ((PartC_Speed_Hardware_DW.obj.isInitialized == 1L) &&
        PartC_Speed_Hardware_DW.obj.isSetupComplete) {
      PartC_Speed_Hardware_DW.obj.AnalogInDriverObj.MW_ANALOGIN_HANDLE =
        MW_AnalogIn_GetHandle(14UL);
      MW_AnalogIn_Close
        (PartC_Speed_Hardware_DW.obj.AnalogInDriverObj.MW_ANALOGIN_HANDLE);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Analog Input' */

  /* Terminate for MATLABSystem: '<Root>/Encoder' */
  if (!PartC_Speed_Hardware_DW.obj_p.matlabCodegenIsDeleted) {
    PartC_Speed_Hardware_DW.obj_p.matlabCodegenIsDeleted = true;
    if ((PartC_Speed_Hardware_DW.obj_p.isInitialized == 1L) &&
        PartC_Speed_Hardware_DW.obj_p.isSetupComplete) {
      MW_EncoderRelease();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Encoder' */

  /* Terminate for MATLABSystem: '<Root>/PWM' */
  if (!PartC_Speed_Hardware_DW.obj_n.matlabCodegenIsDeleted) {
    PartC_Speed_Hardware_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((PartC_Speed_Hardware_DW.obj_n.isInitialized == 1L) &&
        PartC_Speed_Hardware_DW.obj_n.isSetupComplete) {
      PartC_Speed_Hardware_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE =
        MW_PWM_GetHandle(11UL);
      MW_PWM_SetDutyCycle
        (PartC_Speed_Hardware_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE, 0.0);
      PartC_Speed_Hardware_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE =
        MW_PWM_GetHandle(11UL);
      MW_PWM_Close(PartC_Speed_Hardware_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/PWM' */

  /* Terminate for MATLABSystem: '<Root>/Digital Output 1' */
  if (!PartC_Speed_Hardware_DW.obj_j.matlabCodegenIsDeleted) {
    PartC_Speed_Hardware_DW.obj_j.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/Digital Output 1' */

  /* Terminate for MATLABSystem: '<Root>/Digital Output 2' */
  if (!PartC_Speed_Hardware_DW.obj_m.matlabCodegenIsDeleted) {
    PartC_Speed_Hardware_DW.obj_m.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/Digital Output 2' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
