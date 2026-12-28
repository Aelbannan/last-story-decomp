#ifndef ATN_BASENODE_H
#define ATN_BASENODE_H

namespace atn {

class BaseNode {
public:
    virtual ~BaseNode() {}
    virtual float Eval() = 0;
    virtual int GetType() const = 0;
};

}  // namespace atn

#endif  // ATN_BASENODE_H
