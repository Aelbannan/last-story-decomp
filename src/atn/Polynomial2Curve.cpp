#include "atn/Polynomial2Curve.h"
#include "atn/ConstantCurve.h"
#include "atn/Polynomial1Curve.h"

namespace atn {

Curve* Polynomial2Curve::Integral() {
    ConstantCurve* pConstant = new ConstantCurve(0.0f);
    Curve* pOld = m_pIntegral;
    m_pIntegral = pConstant;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pIntegral;
}

Curve* Polynomial2Curve::Derivative() {
    Polynomial1Curve* pPolynomial1 = new Polynomial1Curve(mA * 0.5f, mB);
    Curve* pOld = m_pDerivative;
    m_pDerivative = pPolynomial1;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pDerivative;
}

float Polynomial2Curve::Eval(float t) {
    return mA * (t * t) + mB * t + mC;
}

void Polynomial2Curve::Scale(float scale) {
    mA *= scale;
    mB *= scale;
    mC *= scale;
}

}  // namespace atn
