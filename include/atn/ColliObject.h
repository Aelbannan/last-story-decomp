#pragma once
#ifndef ATN_COLLIOBJECT_H
#define ATN_COLLIOBJECT_H
#include "atn/ColliBase.h"
#include "atn/LoadHandle.h"

namespace atn {
class ColliObject : public ColliBase, public LoadHandle {
public:
    virtual ~ColliObject();
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);
};
}  // namespace atn
#endif  // ATN_COLLIOBJECT_H
