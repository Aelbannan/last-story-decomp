// Decompiled RVL_SDK/src/revolution/hbm/synenv - volume envelope setup/run
#include <harness_catalog.h>
#include <math.h>

extern const s32 __HBMSYNAttackAttnTable[];

// Key / 128 (six decimals)
f32 __HBMSYNn128[128] = {
    0.000000f, 0.007813f, 0.015625f, 0.023438f, 0.031250f, 0.039063f, 0.046875f, 0.054688f,
    0.062500f, 0.070313f, 0.078125f, 0.085938f, 0.093750f, 0.101563f, 0.109375f, 0.117188f,
    0.125000f, 0.132813f, 0.140625f, 0.148438f, 0.156250f, 0.164063f, 0.171875f, 0.179688f,
    0.187500f, 0.195313f, 0.203125f, 0.210938f, 0.218750f, 0.226563f, 0.234375f, 0.242188f,
    0.250000f, 0.257813f, 0.265625f, 0.273438f, 0.281250f, 0.289063f, 0.296875f, 0.304688f,
    0.312500f, 0.320313f, 0.328125f, 0.335938f, 0.343750f, 0.351563f, 0.359375f, 0.367188f,
    0.375000f, 0.382813f, 0.390625f, 0.398438f, 0.406250f, 0.414063f, 0.421875f, 0.429688f,
    0.437500f, 0.445313f, 0.453125f, 0.460938f, 0.468750f, 0.476563f, 0.484375f, 0.492188f,
    0.500000f, 0.507813f, 0.515625f, 0.523438f, 0.531250f, 0.539063f, 0.546875f, 0.554688f,
    0.562500f, 0.570313f, 0.578125f, 0.585938f, 0.593750f, 0.601563f, 0.609375f, 0.617188f,
    0.625000f, 0.632813f, 0.640625f, 0.648438f, 0.656250f, 0.664063f, 0.671875f, 0.679688f,
    0.687500f, 0.695313f, 0.703125f, 0.710938f, 0.718750f, 0.726563f, 0.734375f, 0.742188f,
    0.750000f, 0.757813f, 0.765625f, 0.773438f, 0.781250f, 0.789063f, 0.796875f, 0.804688f,
    0.812500f, 0.820313f, 0.828125f, 0.835938f, 0.843750f, 0.851563f, 0.859375f, 0.867188f,
    0.875000f, 0.882813f, 0.890625f, 0.898438f, 0.906250f, 0.914063f, 0.921875f, 0.929688f,
    0.937500f, 0.945313f, 0.953125f, 0.960938f, 0.968750f, 0.976563f, 0.984375f, 0.992188f,
};

typedef struct HBMSYNVoice {
    u8  _pad0[0x08];
    void* base;        // 0x08 - synth base pointer
    u8  ch;            // 0x0C - column index
    u8  note;          // 0x0D - note index
    u8  idx;           // 0x0E
    u8  _pad0F;
    u8  _pad10[0x04];  // 0x10-0x13
    void* params;      // 0x14 - volume envelope params
    u8  _pad18[0x18];  // 0x18-0x2F
    s32 volPhase;      // 0x30 - 0=attack, 1=decay, 2=sustain, 3=release
    s32 vol;           // 0x34
    s32 attackTicks;   // 0x38
    s32 attackRate;    // 0x3C
    s32 decayRate;     // 0x40
    s32 sustain;       // 0x44
    s32 release;       // 0x48
} HBMSYNVoice;

typedef struct HBMSYNVolParams {
    u8  _pad0[0x18];
    s32 attack;        // 0x18
    s32 decay;         // 0x1C
    s32 sustain;       // 0x20
    s32 release;       // 0x24
    s32 attackExtra;   // 0x28
    s32 decayExtra;    // 0x2C
} HBMSYNVolParams;

// Volume envelope setup: attack/decay tick conversion via pow(2.0, ...).
// int->float uses plain (f32) builtin casts (MWCC's xoris/lfd-pool/fsubs
// idiom); 2.0 pools first via the (void)2.0 anchor (single r31 base, exact
// retail pool layout [2.0, divA, mulMs, divB, magic]). A const-qualified or
// function-scope powBase variable instead breaks pooling or frame shape.
extern "C" void __HBMSYNSetupVolumeEnvelope(void* voice)
{
    HBMSYNVoice* v = (HBMSYNVoice*)voice;
    s32 ticks;
    s32 extra;
    u8 ch;
    HBMSYNVolParams* pp0 = (HBMSYNVolParams*)v->params;

    // Pool anchor only: pools 2.0 at the head of the compiler literal pool
    // (exact retail layout). A bare literal statement keeps 2.0 first with
    // no variable, no code, and no virtual-register numbering of its own.
    // The arms below use literal 2.0 at the pow sites (deduped here).
    (void)2.0;
    if (pp0->attack == 0x80000000) {
        v->volPhase = 1;
        v->vol = 0;
        if (pp0->decay == 0x80000000) {
            v->volPhase = 2;
            v->vol = pp0->sustain;
        }
    } else {
        ch = v->idx;
        extra = pp0->attackExtra;

        // Dead gate: re-tests the outer value, so MWCC folds it onto the
        // stale CR0 -- the ticks = 0 path costs no compare.
        if (pp0->attack == 0x80000000) {
            ticks = 0;
        } else if (extra == 0x80000000) {
            f32 a = (f32)pp0->attack;
            f32 arg = a / 78643200.0f;
            f32 e = (f32)pow(2.0, (f64)arg);
            ticks = (s32)(1000.0f * e);
        } else {
            f32 arg = ((f32)pp0->attack + (f32)extra * __HBMSYNn128[ch]) / 78642000.0f;
            f32 e = (f32)pow(2.0, (f64)arg);
            ticks = (s32)(1000.0f * e);
        }

        {
            s32 div3 = ticks / 3;
            if (div3 != 0) {
                v->attackTicks = 0;
                v->attackRate = 0x640000 / div3;
                v->vol = 0xFC400000;
                v->volPhase = 0;
            } else {
                v->attackTicks = 0;
                v->attackRate = 0x640000;
                v->vol = (s32)0xFC400000;
                v->volPhase = 0;
            }
        }
    }

    if ((u32)v->volPhase < 2) {
        s32 decay;
        s32 extra2;
        HBMSYNVolParams* pp = (HBMSYNVolParams*)v->params;
        u8 ch = v->note;
        decay = pp->decay;
        extra2 = pp->decayExtra;

        if (decay == 0x80000000) {
            ticks = 0;
        } else if (extra2 == 0x80000000) {
            f32 d = (f32)decay;
            f32 arg = d / 78643200.0f;
            f32 e = (f32)pow(2.0, (f64)arg);
            ticks = (s32)(1000.0f * e);
        } else {
            f32 arg = ((f32)decay + (f32)extra2 * __HBMSYNn128[ch]) / 78642000.0f;
            f32 e = (f32)pow(2.0, (f64)arg);
            ticks = (s32)(1000.0f * e);
        }

        {
            s32 div3 = ticks / 3;
            if (div3 != 0) {
                v->decayRate = (s32)0xFC400000 / div3;
            } else {
                v->decayRate = (s32)0xFC400000;
            }
        }
    }

    v->sustain = ((HBMSYNVolParams*)v->params)->sustain;
    v->release = ((HBMSYNVolParams*)v->params)->release;
}

extern "C" void __HBMSYNRunVolumeEnvelope(void* voice)
{
    HBMSYNVoice* v = (HBMSYNVoice*)voice;
    u32 phase = (u32)v->volPhase;

    switch (phase) {
    case 0:
    {
        s32 cnt = v->attackTicks + v->attackRate;
        v->attackTicks = cnt;
        if (cnt >= 0x630000) {
            v->vol = 0;
        } else {
            v->vol = __HBMSYNAttackAttnTable[cnt >> 16];
        }
        if (v->vol == 0) {
            v->volPhase = 1;
        }
        break;
    }
    case 1:
    {
        s32 vol = v->vol;
        s32 drate = v->decayRate;
        s32 sust = v->sustain;
        s32 nvol = vol + drate;
        v->vol = nvol;
        if (nvol <= sust) {
            v->vol = sust;
            v->volPhase = 2;
        }
        if (v->vol > (s32)0xFD300000) {
            break;
        }
        {
            v->volPhase = 4;
            u8 ch = v->ch;
            u8 note = v->note;
            void* base = v->base;
            s32* p = (s32*)((u8*)base + ((s32)ch << 9));
            p[(s32)note + 0x102] = 0;
        }
        break;
    }
    case 3:
    {
        s32 vol = v->vol;
        if (vol <= (s32)0xFD300000) {
            v->volPhase = 4;
            break;
        }
        v->vol = vol + v->release;
        break;
    }
    }
}
