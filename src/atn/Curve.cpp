#include "atn/SinusCurve.h"
#include "atn/CosinusCurve.h"
#include "atn/ConstantCurve.h"
#include "atn/Polynomial1Curve.h"
extern "C" double sin(double);
extern "C" double cos(double);

namespace atn {

void Polynomial1Curve::Scale(float scale) {
    mA *= scale;
    mB *= scale;
}

float Polynomial1Curve::Eval(float t) const {
    return mA * t + mB;
}

void ConstantCurve::Scale(float scale) {
    mValue *= scale;
}

float ConstantCurve::Eval(float t) const {
    return mValue;
}

void CosinusCurve::Scale(float scale) {
    mAmplitude *= scale;
}

float CosinusCurve::Eval(float t) const {
    return mAmplitude * (float)cos(mFrequency * t + mPhase);
}

void SinusCurve::Scale(float scale) {
    mAmplitude *= scale;
}

float SinusCurve::Eval(float t) const {
    return mAmplitude * (float)sin(mFrequency * t + mPhase);
}

}  // namespace atn
