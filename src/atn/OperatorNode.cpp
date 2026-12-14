#include "atn/OperatorNode.h"

extern "C" double fn_8068AEB0(double, double);
extern "C" double fn_8068A918(double);

namespace atn {

int OperatorNode::GetType() {
    return 3;
}

float OperatorNode::Eval() {
    float lhs = mLeft ? mLeft->Eval() : 0.0f;
    float rhs = mRight ? mRight->Eval() : 0.0f;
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
        return (float)fn_8068AEB0(lhs, rhs);
    case 'i':
        return (float)fn_8068A918(lhs);
    default:
        return 0.0f;
    }
}

OperatorNode::~OperatorNode() {}

}  // namespace atn
