#include "atn/CosinusCurve.h"
#include "atn/SinusCurve.h"
extern "C" atn::Curve* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" const char lbl_8073113C[];
extern "C" float lbl_80880998;  // 0.0f
extern "C" float lbl_8088099C;  // 0.5f

namespace atn {

Curve* CosinusCurve::Integral() {
    Curve* pSinusRaw = __nw__FUl9MemoryTagPCcPCci(24, 1, lbl_8073113C, lbl_8073113C, 0);
    SinusCurve* pSinus = new (pSinusRaw) SinusCurve(mAmplitude / mFrequency, mFrequency, mPhase);
    Curve* pOld = m_pIntegral;
    m_pIntegral = pSinus;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pIntegral;
}

Curve* CosinusCurve::Derivative() {
    Curve* pSinusRaw = __nw__FUl9MemoryTagPCcPCci(24, 1, lbl_8073113C, lbl_8073113C, 0);
    SinusCurve* pSinus = new (pSinusRaw) SinusCurve(-mFrequency, mFrequency, mPhase);
    Curve* pOld = m_pDerivative;
    m_pDerivative = pSinus;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pDerivative;
}

}  // namespace atn
