#include "atn/Polynomial2Curve.h"
#include "atn/ConstantCurve.h"
#include "atn/Polynomial1Curve.h"

namespace atn {

extern "C" atn::Curve* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" const char lbl_8073113C[];
extern "C" float lbl_80880998;
extern "C" float lbl_8088099C;

Curve* Polynomial2Curve::Integral() {
    Curve* pConstantRaw = __nw__FUl9MemoryTagPCcPCci(16, 1, lbl_8073113C, lbl_8073113C, 0);
    ConstantCurve* pConstant = new (pConstantRaw) ConstantCurve(lbl_80880998);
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
    Curve* pPolynomial1Raw = __nw__FUl9MemoryTagPCcPCci(20, 1, lbl_8073113C, lbl_8073113C, 0);
    Polynomial1Curve* pPolynomial1 = new (pPolynomial1Raw) Polynomial1Curve(mA * lbl_8088099C, mB);
    Curve* pOld = m_pDerivative;
    m_pDerivative = pPolynomial1;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pDerivative;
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
