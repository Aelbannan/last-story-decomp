#include "atn/SinusCurve.h"

#include "MemoryTag.h"
#include "atn/CosinusCurve.h"

namespace atn {

Curve* SinusCurve::Integral() {
    mIntegral.reset(new (MEMORY_TAG_1, "", "", 0) CosinusCurve(-mAmplitude / mFrequency, mFrequency, mPhase));
    return mIntegral.get();
}

Curve* SinusCurve::Derivative() {
    mDerivative.reset(new (MEMORY_TAG_1, "", "", 0) CosinusCurve(mFrequency, mFrequency, mPhase));
    return mDerivative.get();
}

}  // namespace atn
