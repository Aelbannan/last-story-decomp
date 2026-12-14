#include "atn/ValueNode.h"

namespace atn {

int ValueNode::GetType() {
    return 1;
}

float ValueNode::Eval() {
    return mValue;
}

ValueNode::~ValueNode() {}

}  // namespace atn
