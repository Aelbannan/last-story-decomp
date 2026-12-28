// Decompiled RVL_SDK/src/revolution/hbm/synenv - volume envelope setup/run
#include <harness_catalog.h>
#include <limits.h>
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

// Structure, function and member names follow the published source of this library
// (github.com/robojumper/sdk_2009-12-11, homebuttonLib/sound/synenv.cpp and synprivate.h).
enum {
    EnvStateAttack,
    EnvStateDecay,
    EnvStateSustain,
    EnvStateRelease,
    EnvStateEnd,
};

struct HBMSYNVOICE;

typedef struct WTART {
    u8 _pad00[0x18];
    s32 eg1Attack;     // at 0x18
    s32 eg1Decay;      // at 0x1C
    s32 eg1Sustain;    // at 0x20
    s32 eg1Release;    // at 0x24
    s32 eg1Vel2Attack; // at 0x28
    s32 eg1Key2Decay;  // at 0x2C
    u8 _pad30[0x50 - 0x30];
} WTART;

typedef struct HBMSYNSYNTH {
    u8 _pad000[0x408];
    HBMSYNVOICE* voice[16][128]; // at 0x408
} HBMSYNSYNTH;

typedef struct HBMSYNVOICE {
    void* next;         // at 0x00
    void* axvpb;        // at 0x04
    HBMSYNSYNTH* synth; // at 0x08
    u8 midiChannel;     // at 0x0C
    u8 keyNum;          // at 0x0D
    u8 keyVel;          // at 0x0E
    u8 pan;             // at 0x0F
    void* region;       // at 0x10
    WTART* art;         // at 0x14
    void* sample;       // at 0x18
    void* adpcm;        // at 0x1C
    u32 type;           // at 0x20
    f32 srcRatio;       // at 0x24
    s32 cents;          // at 0x28
    s32 attn;           // at 0x2C
    u32 veState;        // at 0x30
    s32 veAttn;         // at 0x34
    s32 veAttack;       // at 0x38
    s32 veAttackDelta;  // at 0x3C
    s32 veDecay;        // at 0x40
    s32 veSustain;      // at 0x44
    s32 veRelease;      // at 0x48
} HBMSYNVOICE;

// 16.16 fixed point
#define HBMSYN_FIXED(x) ((x) * (1 << 16))

// Milliseconds of a time in 1/65536 timecents. The linker removed it, both calls are inlined.
s32 __HBMSYNGetEnvelopeTime(s32 scale, s32 mod, u8 key) {
    if (scale == LONG_MIN) {
        return 0;
    }

    if (mod == LONG_MIN) {
        return powf(2.0f, scale / (1200.0f * 65536.0f)) * 1000.0f;
    }

    return powf(2.0f, (mod * __HBMSYNn128[key] + scale) / (1200.0f * 65535.0f)) * 1000.0f;
}

extern "C" void __HBMSYNSetupVolumeEnvelope(HBMSYNVOICE* voice) {
    if (voice->art->eg1Attack == LONG_MIN) {
        voice->veState = EnvStateDecay;
        voice->veAttn = 0;

        if (voice->art->eg1Decay == LONG_MIN) {
            voice->veState = EnvStateSustain;
            voice->veAttn = voice->art->eg1Sustain;
        }
    } else {
        s32 frames = __HBMSYNGetEnvelopeTime(voice->art->eg1Attack, voice->art->eg1Vel2Attack, voice->keyVel) / 3;

        if (frames != 0) {
            voice->veAttack = 0;
            voice->veAttackDelta = HBMSYN_FIXED(100) / frames;
            voice->veAttn = HBMSYN_FIXED(-960);
            voice->veState = EnvStateAttack;
        } else {
            voice->veAttack = 0;
            voice->veAttackDelta = HBMSYN_FIXED(100);
            voice->veAttn = HBMSYN_FIXED(-960);
            voice->veState = EnvStateAttack;
        }
    }

    if (voice->veState < EnvStateSustain) {
        s32 frames = __HBMSYNGetEnvelopeTime(voice->art->eg1Decay, voice->art->eg1Key2Decay, voice->keyNum) / 3;

        if (frames != 0) {
            voice->veDecay = HBMSYN_FIXED(-960) / frames;
        } else {
            voice->veDecay = HBMSYN_FIXED(-960);
        }
    }

    voice->veSustain = voice->art->eg1Sustain;
    voice->veRelease = voice->art->eg1Release;
}

extern "C" void __HBMSYNRunVolumeEnvelope(HBMSYNVOICE* voice) {
    switch (voice->veState) {
    case EnvStateAttack:
        voice->veAttack += voice->veAttackDelta;

        if (voice->veAttack >= HBMSYN_FIXED(99)) {
            voice->veAttn = 0;
        } else {
            voice->veAttn = __HBMSYNAttackAttnTable[voice->veAttack >> 16];
        }

        if (voice->veAttn == 0) {
            voice->veState = EnvStateDecay;
        }
        break;

    case EnvStateDecay:
        voice->veAttn += voice->veDecay;

        if (voice->veAttn <= voice->veSustain) {
            voice->veAttn = voice->veSustain;
            voice->veState = EnvStateSustain;
        }

        if (voice->veAttn <= HBMSYN_FIXED(-720)) {
            voice->veState = EnvStateEnd;
            voice->synth->voice[voice->midiChannel][voice->keyNum] = NULL;
        }
        break;

    case EnvStateSustain:
        break;

    case EnvStateRelease:
        if (voice->veAttn <= HBMSYN_FIXED(-720)) {
            voice->veState = EnvStateEnd;
        } else {
            voice->veAttn += voice->veRelease;
        }
        break;
    }
}
