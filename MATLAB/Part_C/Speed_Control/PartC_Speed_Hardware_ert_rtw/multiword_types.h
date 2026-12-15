/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: multiword_types.h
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

#ifndef MULTIWORD_TYPES_H
#define MULTIWORD_TYPES_H
#include "rtwtypes.h"

/*
 * Definitions supporting external data access
 */
typedef int32_T chunk_T;
typedef uint32_T uchunk_T;

/*
 * MultiWord supporting definitions
 */
typedef long int long_T;

/*
 * MultiWord types
 */
#ifndef INT64M_T
#define INT64M_T

typedef struct {
  uint32_T chunks[2];
} int64m_T;

#endif

#ifndef CINT64M_T
#define CINT64M_T

typedef struct {
  int64m_T re;
  int64m_T im;
} cint64m_T;

#endif

#ifndef UINT64M_T
#define UINT64M_T

typedef struct {
  uint32_T chunks[2];
} uint64m_T;

#endif

#ifndef CUINT64M_T
#define CUINT64M_T

typedef struct {
  uint64m_T re;
  uint64m_T im;
} cuint64m_T;

#endif

#ifndef INT96M_T
#define INT96M_T

typedef struct {
  uint32_T chunks[3];
} int96m_T;

#endif

#ifndef CINT96M_T
#define CINT96M_T

typedef struct {
  int96m_T re;
  int96m_T im;
} cint96m_T;

#endif

#ifndef UINT96M_T
#define UINT96M_T

typedef struct {
  uint32_T chunks[3];
} uint96m_T;

#endif

#ifndef CUINT96M_T
#define CUINT96M_T

typedef struct {
  uint96m_T re;
  uint96m_T im;
} cuint96m_T;

#endif

#ifndef INT128M_T
#define INT128M_T

typedef struct {
  uint32_T chunks[4];
} int128m_T;

#endif

#ifndef CINT128M_T
#define CINT128M_T

typedef struct {
  int128m_T re;
  int128m_T im;
} cint128m_T;

#endif

#ifndef UINT128M_T
#define UINT128M_T

typedef struct {
  uint32_T chunks[4];
} uint128m_T;

#endif

#ifndef CUINT128M_T
#define CUINT128M_T

typedef struct {
  uint128m_T re;
  uint128m_T im;
} cuint128m_T;

#endif

#ifndef INT160M_T
#define INT160M_T

typedef struct {
  uint32_T chunks[5];
} int160m_T;

#endif

#ifndef CINT160M_T
#define CINT160M_T

typedef struct {
  int160m_T re;
  int160m_T im;
} cint160m_T;

#endif

#ifndef UINT160M_T
#define UINT160M_T

typedef struct {
  uint32_T chunks[5];
} uint160m_T;

#endif

#ifndef CUINT160M_T
#define CUINT160M_T

typedef struct {
  uint160m_T re;
  uint160m_T im;
} cuint160m_T;

#endif

#ifndef INT192M_T
#define INT192M_T

typedef struct {
  uint32_T chunks[6];
} int192m_T;

#endif

#ifndef CINT192M_T
#define CINT192M_T

typedef struct {
  int192m_T re;
  int192m_T im;
} cint192m_T;

#endif

#ifndef UINT192M_T
#define UINT192M_T

typedef struct {
  uint32_T chunks[6];
} uint192m_T;

#endif

#ifndef CUINT192M_T
#define CUINT192M_T

typedef struct {
  uint192m_T re;
  uint192m_T im;
} cuint192m_T;

#endif

#ifndef INT224M_T
#define INT224M_T

typedef struct {
  uint32_T chunks[7];
} int224m_T;

#endif

#ifndef CINT224M_T
#define CINT224M_T

typedef struct {
  int224m_T re;
  int224m_T im;
} cint224m_T;

#endif

#ifndef UINT224M_T
#define UINT224M_T

typedef struct {
  uint32_T chunks[7];
} uint224m_T;

#endif

#ifndef CUINT224M_T
#define CUINT224M_T

typedef struct {
  uint224m_T re;
  uint224m_T im;
} cuint224m_T;

#endif

#ifndef INT256M_T
#define INT256M_T

typedef struct {
  uint32_T chunks[8];
} int256m_T;

#endif

#ifndef CINT256M_T
#define CINT256M_T

typedef struct {
  int256m_T re;
  int256m_T im;
} cint256m_T;

#endif

#ifndef UINT256M_T
#define UINT256M_T

typedef struct {
  uint32_T chunks[8];
} uint256m_T;

#endif

#ifndef CUINT256M_T
#define CUINT256M_T

typedef struct {
  uint256m_T re;
  uint256m_T im;
} cuint256m_T;

#endif
#endif                                 /* MULTIWORD_TYPES_H */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
