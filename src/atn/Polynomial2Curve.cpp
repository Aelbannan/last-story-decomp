#include "atn/Polynomial2Curve.h"

#include "MemoryTag.h"
#include "atn/ConstantCurve.h"
#include "atn/Polynomial1Curve.h"

namespace atn {

Curve* Polynomial2Curve::Integral() {
    mIntegral.reset(new (MEMORY_TAG_1, "", "", 0) ConstantCurve(0.0f));
    return mIntegral.get();
}

Curve* Polynomial2Curve::Derivative() {
    mDerivative.reset(new (MEMORY_TAG_1, "", "", 0) Polynomial1Curve(mA * 0.5f, mB));
    return mDerivative.get();
}

float Polynomial2Curve::Eval(float t) const {
    return mA * (t * t) + mB * t + mC;
}

void Polynomial2Curve::Scale(float scale) {
    mA *= scale;
    mB *= scale;
    mC *= scale;
}

}  // namespace atn
