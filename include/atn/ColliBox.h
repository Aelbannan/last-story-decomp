#pragma once
#ifndef ATN_COLLIBOX_H
#define ATN_COLLIBOX_H
#include "atn/ColliBase.h"

namespace atn {
struct ColliBoxBound {
    unsigned char mPad[0x3C];
};
struct ColliBoxPart {
    unsigned char mPad[0x40];
};

class ColliBox : public ColliBase {
public:
    virtual ~ColliBox() {}
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);

private:
    ColliBoxBound mBound;    // +0x3C
    ColliBoxPart mParts[12]; // +0x78
};
}  // namespace atn
#endif  // ATN_COLLIBOX_H
