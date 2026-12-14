#ifndef ATN_VARIABLENODE_H
#define ATN_VARIABLENODE_H

#include "atn/BaseNode.h"

namespace atn {

class VariableNode : public BaseNode {
public:
    virtual ~VariableNode();
    virtual float Eval();
    virtual int GetType();

private:
    float* mValuePtr;
};

}  // namespace atn

#endif  // ATN_VARIABLENODE_H
