#pragma once
#ifndef ATN_COLLITREE_H
#define ATN_COLLITREE_H
#include "atn/ColliBase.h"
#include "atn/LoadHandle.h"

namespace atn {
class ColliTree : public ColliBase, public LoadHandle {
public:
    virtual ~ColliTree();
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);
};
}  // namespace atn
#endif  // ATN_COLLITREE_H
