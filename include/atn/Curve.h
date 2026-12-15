#pragma once
#ifndef ATN_CURVE_H
#define ATN_CURVE_H

template <typename T>
inline void*
operator new(unsigned long, T* p) {
    return p;
}

namespace atn {

class Curve {
public:
    Curve() : m_pIntegral(0), m_pDerivative(0) {}
    ~Curve() {
        if (m_pDerivative != 0) {
            delete m_pDerivative->m_pDerivative;
            delete m_pDerivative->m_pIntegral;
            ::operator delete(m_pDerivative);
        }
        if (m_pIntegral != 0) {
            delete m_pIntegral->m_pDerivative;
            delete m_pIntegral->m_pIntegral;
            ::operator delete(m_pIntegral);
        }
    }

    Curve* m_pIntegral;
    Curve* m_pDerivative;
};

}  // namespace atn

#endif  // ATN_CURVE_H
