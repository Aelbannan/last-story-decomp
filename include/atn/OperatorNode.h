#ifndef ATN_OPERATORNODE_H
#define ATN_OPERATORNODE_H

#include "atn/BaseNode.h"

namespace atn {

class OperatorNode : public BaseNode {
public:
    virtual ~OperatorNode();
    virtual float Eval();
    virtual int GetType();

    char GetOperator() const { return mOp; }
    BaseNode* GetLeft() const { return mLeft; }
    BaseNode* GetRight() const { return mRight; }

private:
    char mOp;
    BaseNode* mLeft;
    BaseNode* mRight;
};

}  // namespace atn

#endif  // ATN_OPERATORNODE_H
