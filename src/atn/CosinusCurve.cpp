#include "atn/CosinusCurve.h"

#include "MemoryTag.h"
#include "atn/SinusCurve.h"

namespace atn {

Curve* CosinusCurve::Integral() {
    mIntegral.reset(new (MEMORY_TAG_1, "", "", 0) SinusCurve(mAmplitude / mFrequency, mFrequency, mPhase));
    return mIntegral.get();
}

Curve* CosinusCurve::Derivative() {
    mDerivative.reset(new (MEMORY_TAG_1, "", "", 0) SinusCurve(-mFrequency, mFrequency, mPhase));
    return mDerivative.get();
}

}  // namespace atn
