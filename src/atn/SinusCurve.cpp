#include "atn/SinusCurve.h"
#include "atn/CosinusCurve.h"
extern "C" atn::Curve* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" const char lbl_8073113C[];
extern "C" float lbl_80880998;  // 0.0f
extern "C" float lbl_8088099C;  // 0.5f

struct CurveChildHolder {
    atn::Curve* mField00;
    atn::Curve* mField04;
};

extern "C" void fn_8005C594(atn::Curve*, int);

extern "C" void fn_8005C534(CurveChildHolder* obj) {
    if (obj != 0) {
        if (&obj->mField04 != 0) {
            fn_8005C594(obj->mField04, 1);
        }
        if (obj != 0) {
            fn_8005C594(obj->mField00, 1);
        }
        ::operator delete(obj);
    }
}

namespace atn {

Curve* SinusCurve::Integral() {
    Curve* pCosinusRaw = __nw__FUl9MemoryTagPCcPCci(24, 1, lbl_8073113C, lbl_8073113C, 0);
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
    Curve* pCosinusRaw = __nw__FUl9MemoryTagPCcPCci(24, 1, lbl_8073113C, lbl_8073113C, 0);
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
