#include "atn/Polynomial1Curve.h"
#include "atn/Polynomial2Curve.h"
#include "atn/ConstantCurve.h"
extern "C" atn::Curve* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" const char lbl_8073113C[];
extern "C" float lbl_80880998;  // 0.0f
extern "C" float lbl_8088099C;  // 0.5f

namespace atn {

Curve* Polynomial1Curve::Integral() {
    Curve* pPolynomial2Raw = __nw__FUl9MemoryTagPCcPCci(24, 1, lbl_8073113C, lbl_8073113C, 0);
    Polynomial2Curve* pPolynomial2 = new (pPolynomial2Raw) Polynomial2Curve(mA * lbl_8088099C, mB, lbl_80880998);
    Curve* pOld = m_pIntegral;
    m_pIntegral = pPolynomial2;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pIntegral;
}

Curve* Polynomial1Curve::Derivative() {
    Curve* pConstantRaw = __nw__FUl9MemoryTagPCcPCci(16, 1, lbl_8073113C, lbl_8073113C, 0);
    ConstantCurve* pConstant = new (pConstantRaw) ConstantCurve(mA);
    Curve* pOld = m_pDerivative;
    m_pDerivative = pConstant;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pDerivative;
}

}  // namespace atn
