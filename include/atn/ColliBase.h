#pragma once
#ifndef ATN_COLLIBASE_H
#define ATN_COLLIBASE_H

namespace atn {
struct ColliGlobalContext;
struct ColliQuery;
class ColliBase;
extern "C" ColliGlobalContext* lbl_8087EE98;
extern "C" void fn_8004CBB0(ColliGlobalContext* context, ColliBase* self);
struct ColliTransform {
    unsigned char mPad[32];
};
struct ColliShape {
    float mX;
    float mY;
    float mZ;
    float mW;
    unsigned char mPad[16];
};
struct ColliEntry {
    unsigned char mPad0[52];
    ColliTransform* mTransform;
    ColliBase* mOwner;
    unsigned char mPad1[20];
};
struct ColliVec {
    int mPad0;
    float mX;
    float mY;
    float mZ;
    unsigned char mPad1[12];
    float mW;
};
class ColliBase {
public:
    virtual ~ColliBase() {
        if (lbl_8087EE98 != 0) {
            fn_8004CBB0(lbl_8087EE98, this);
        }
    }
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);
protected:
    int mField04;              // +0x04
    int mFlags;                // +0x08
    int mField0C;              // +0x0C
    int mGridX;                // +0x10
    int mGridY;                // +0x14
    int mGridZ;                // +0x18
    ColliTransform mData;      // +0x1C
};

}  // namespace atn
#endif  // ATN_COLLIBASE_H
