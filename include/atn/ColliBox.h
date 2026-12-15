#pragma once
#ifndef ATN_COLLIBOX_H
#define ATN_COLLIBOX_H
#include "atn/ColliBase.h"

namespace atn {
class ColliBox : public ColliBase {
public:
    virtual ~ColliBox();
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);
};
}  // namespace atn
#endif  // ATN_COLLIBOX_H
