#pragma once
#ifndef ATN_COLLICAPSULE_H
#define ATN_COLLICAPSULE_H
#include "atn/ColliBase.h"

namespace atn {
class ColliCapsule : public ColliBase {
public:
    virtual ~ColliCapsule();
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);
};
}  // namespace atn
#endif  // ATN_COLLICAPSULE_H
