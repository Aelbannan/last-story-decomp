#pragma once
#ifndef ATN_COLLIBASE_H
#define ATN_COLLIBASE_H

#include <string.h>

namespace atn {
struct ColliQuery {
    unsigned char mPad00[12];
    float mField0C; // +0x0C
};
class ColliBase;

// Every live collision object. Member and class names are descriptive, not recovered.
class ColliList {
public:
    bool Add(ColliBase* colli);     // 0x8004CB70
    void Remove(ColliBase* colli);  // 0x8004CBB0

private:
    unsigned int mCount;      // +0x0000
    ColliBase* mItems[0x800]; // +0x0004
    unsigned int mCount2004;  // +0x2004
    // A second pointer array follows at +0x2008; its capacity is unknown.
};

struct ColliTransform {
    ColliTransform() {
        mField00 = 0;
        mField04 = 0;
        mField08 = 0;
        memset(mField0C, 0, sizeof(mField0C));
    }

    int mField00;               // +0x00
    int mField04;               // +0x04
    int mField08;               // +0x08
    unsigned char mField0C[20]; // +0x0C
};
struct ColliPoint {
    float mX;
    float mY;
    float mZ;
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
struct ColliMatrix {
    void SetIdentity() {
        m[2][3] = 0.0f;
        m[2][1] = 0.0f;
        m[2][0] = 0.0f;
        m[1][3] = 0.0f;
        m[1][2] = 0.0f;
        m[1][0] = 0.0f;
        m[0][3] = 0.0f;
        m[0][2] = 0.0f;
        m[0][1] = 0.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }

    float m[3][4];
};
class ColliBase {
public:
    ColliBase(int type);
    virtual ~ColliBase();
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);

    unsigned int GetFlags() const { return mFlags; }
    void SetFlags(unsigned int flags) { mFlags |= flags; }

protected:
    int mType;                 // +0x04 (3: ColliObject, 4: ColliTree)
    unsigned int mFlags;              // +0x08
    int mField0C;              // +0x0C
    int mGridX;                // +0x10
    int mGridY;                // +0x14
    int mGridZ;                // +0x18
    ColliTransform mData;      // +0x1C
};

}  // namespace atn
#endif  // ATN_COLLIBASE_H
