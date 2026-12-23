// Linear congruential generator with 64 bits of state.
#ifndef DWC_RANDOM_H
#define DWC_RANDOM_H

#include <types.h>

typedef struct DWCRandContext {
    u64 mValue;
    u64 mMul;
    u64 mAdd;
} DWCRandContext;

static inline void DWCi_InitRand(DWCRandContext* context, u64 seed) {
    context->mValue = seed;
    context->mMul = 0x5D588B656C078965;
    context->mAdd = 0x269EC3;
}

static inline u32 DWCi_Rand(DWCRandContext* context, u32 max) {
    context->mValue = context->mMul * context->mValue + context->mAdd;

    if (max == 0) {
        return (u32)(context->mValue >> 32);
    } else {
        return (u32)(((context->mValue >> 32) * max) >> 32);
    }
}

#endif
