#include "atn/ConstantCurve.h"

#include "MemoryTag.h"
#include "atn/Polynomial1Curve.h"

namespace atn {

Curve* ConstantCurve::Integral() {
    mIntegral.reset(new (MEMORY_TAG_1, "", "", 0) Polynomial1Curve(mValue, 0.0f));
    return mIntegral.get();
}

Curve* ConstantCurve::Derivative() {
    mDerivative.reset(new (MEMORY_TAG_1, "", "", 0) ConstantCurve(0.0f));
    return mDerivative.get();
}

}  // namespace atn
