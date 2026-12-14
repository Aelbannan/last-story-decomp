#ifndef ATN_VALUENODE_H
#define ATN_VALUENODE_H

#include "atn/BaseNode.h"

namespace atn {

class ValueNode : public BaseNode {
public:
    virtual ~ValueNode();
    virtual float Eval();
    virtual int GetType();

private:
    float mValue;
};

}  // namespace atn

#endif  // ATN_VALUENODE_H
