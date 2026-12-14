#pragma once
#ifndef ATN_POLYNOMIAL2CURVE_H
#define ATN_POLYNOMIAL2CURVE_H

#include "atn/Curve.h"

namespace atn {

class Polynomial2Curve : public Curve {
public:
    virtual Curve* Integral();
    virtual Curve* Derivative();
    virtual float Eval(float t);
    virtual void Scale(float scale);

private:
    float mA;
    float mB;
    float mC;
};

}  // namespace atn

#endif  // ATN_POLYNOMIAL2CURVE_H
