#include "atn/VariableNode.h"

extern "C" float lbl_80880CC0;

namespace atn {

int VariableNode::GetType() {
    return 2;
}

float VariableNode::Eval() {
    if (mValuePtr != 0) {
        return *mValuePtr;
    }
    return lbl_80880CC0;
}

VariableNode::~VariableNode() {}

}  // namespace atn
