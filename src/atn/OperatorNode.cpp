#include "atn/OperatorNode.h"

extern "C" float lbl_80880CC0;
extern "C" double pow(double, double);
extern "C" double floor(double);

namespace atn {

int OperatorNode::GetType() {
    return 3;
}

float OperatorNode::Eval() {
    float lhs = mLeft ? mLeft->Eval() : lbl_80880CC0;
    float rhs = mRight ? mRight->Eval() : lbl_80880CC0;
    switch (mOp) {
    case '+':
        return lhs + rhs;
    case '-':
        return lhs - rhs;
    case '*':
        return lhs * rhs;
    case '/':
        return lhs / rhs;
    case 'm':
        return (float)((int)lhs % (int)rhs);
    case 'x':
        return (lhs > rhs) ? lhs : rhs;
    case 'n':
        return (lhs < rhs) ? lhs : rhs;
    case 'p':
        return (float)pow(lhs, rhs);
    case 'i':
        return (float)floor(lhs);
    default:
        return lbl_80880CC0;
    }
}

OperatorNode::~OperatorNode() {}

}  // namespace atn
