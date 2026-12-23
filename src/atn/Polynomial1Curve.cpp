#include "atn/Polynomial1Curve.h"

#include "MemoryTag.h"
#include "atn/ConstantCurve.h"
#include "atn/Polynomial2Curve.h"

namespace atn {

Curve* Polynomial1Curve::Integral() {
    mIntegral.reset(new (MEMORY_TAG_1, "", "", 0) Polynomial2Curve(mA * 0.5f, mB, 0.0f));
    return mIntegral.get();
}

Curve* Polynomial1Curve::Derivative() {
    mDerivative.reset(new (MEMORY_TAG_1, "", "", 0) ConstantCurve(mA));
    return mDerivative.get();
}

}  // namespace atn
