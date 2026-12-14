#include "atn/VariableNode.h"

namespace atn {

int VariableNode::GetType() {
    return 2;
}

float VariableNode::Eval() {
    if (mValuePtr != 0) {
        return *mValuePtr;
    }
    return 0.0f;
}

VariableNode::~VariableNode() {}

}  // namespace atn
