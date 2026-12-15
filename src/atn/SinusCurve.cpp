#include "atn/SinusCurve.h"
#include "atn/CosinusCurve.h"
extern "C" atn::Curve* fn_80084320(unsigned int, int, const char*, const char*, int);
extern "C" const char lbl_8073113C[];
extern "C" float lbl_80880998;  // 0.0f
extern "C" float lbl_8088099C;  // 0.5f

namespace atn {

Curve* SinusCurve::Integral() {
    Curve* pCosinusRaw = fn_80084320(24, 1, lbl_8073113C, lbl_8073113C, 0);
    CosinusCurve* pCosinus = new (pCosinusRaw) CosinusCurve(-mAmplitude / mFrequency, mFrequency, mPhase);
    Curve* pOld = m_pIntegral;
    m_pIntegral = pCosinus;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pIntegral;
}

Curve* SinusCurve::Derivative() {
    Curve* pCosinusRaw = fn_80084320(24, 1, lbl_8073113C, lbl_8073113C, 0);
    CosinusCurve* pCosinus = new (pCosinusRaw) CosinusCurve(mFrequency, mFrequency, mPhase);
    Curve* pOld = m_pDerivative;
    m_pDerivative = pCosinus;
    if (pOld != 0) {
        delete pOld->m_pDerivative;
        delete pOld->m_pIntegral;
        ::operator delete(pOld);
    }
    return m_pDerivative;
}

}  // namespace atn
