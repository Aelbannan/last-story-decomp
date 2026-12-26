#ifndef RVL_SDK_KPAD_KMPLS_H
#define RVL_SDK_KPAD_KMPLS_H
#include <types.h>

#include <revolution/KPAD.h>
#ifdef __cplusplus
extern "C" {
#endif

// Motion processing of the MotionPlus: angular velocity, angle and orientation.

// KMPLS.c
BOOL fn_80658F30(void);
void fn_8065AA50(s32 chan, KPADUnifiedWpadStatus* kp_ex, KPADUnifiedWpadStatus* kp_ex_ptr,
                 u32 kp_ex_count);
void fn_8065AA80(s32 chan, KPADMPStatus* status, s32 idx, s32 count, KPADStatus* samples,
                 f64 interval);
void fn_8065AEB0(void (*callback)(s32 chan, KPADMPStatus* status));

// KZMplsTestSub.c: helpers for vectors and orientations
extern KPADMPDir lbl_807B8A70;

s32 fn_8065AED0(f32 x);
f32 fn_8065AF20(Vec* v);
void fn_8065AFB0(KPADMPDir* dir, f32 limit);
void fn_8065B320(KPADMPDir* m, Vec* a, Vec* b);
void fn_8065B630(KPADMPDir* m, KPADMPDir* a, KPADMPDir* out);
void fn_8065B7F0(KPADMPDir* a, KPADMPDir* b, KPADMPDir* out, f32 t);

#ifdef __cplusplus
}
#endif
#endif
