#include "atn/ConstantCurve.h"
#include "atn/Polynomial1Curve.h"
extern "C" atn::Curve* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" const char lbl_8073113C[];
extern "C" float lbl_80880998;  // 0.0f
extern "C" float lbl_8088099C;  // 0.5f

namespace atn {

Curve* ConstantCurve::Integral() {
    Curve* pPolynomial1Raw = __nw__FUl9MemoryTagPCcPCci(20, 1, lbl_8073113C, lbl_8073113C, 0);
    Polynomial1Curve* pPolynomial1 = new (pPolynomial1Raw) Polynomial1Curve(mValue, lbl_80880998);
    Curve* pOld = m_pIntegral;
    m_pIntegral = pPolynomial1;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pIntegral;
}

Curve* ConstantCurve::Derivative() {
    Curve* pConstantRaw = __nw__FUl9MemoryTagPCcPCci(16, 1, lbl_8073113C, lbl_8073113C, 0);
    ConstantCurve* pConstant = new (pConstantRaw) ConstantCurve(lbl_80880998);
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
