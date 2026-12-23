#pragma once
#ifndef ATN_COLLIBASE_H
#define ATN_COLLIBASE_H

#include "atn/Vector3.h"
#include "atn/Sphere.h"

#include <string.h>

namespace atn {
class ColliBase;
struct ColliEntry;
class Task;

// Every live collision object. Member and class names are descriptive, not recovered.
class ColliList {
public:
    bool Add(ColliBase* colli);     // 0x8004CB70
    void Remove(ColliBase* colli);  // 0x8004CBB0

    static ColliList* GetInstance();  // 0x801404F8
    // Moves a sphere from start by move and finds what it hits first.
    int fn_8004D388(ColliEntry* result, const Vector3& start, const Vector3& move, float radius, unsigned int mask,
                    const ColliBase* ignore, int flag);  // 0x8004D388
    // Finds what the line from start to end hits first. The result may be null.
    int fn_8004ECC0(Vector3* hit, const Vector3& start, const Vector3& end, unsigned int mask, const ColliBase* ignore,
                    int flag);  // 0x8004ECC0
    int fn_8004ED34(ColliEntry* result, const Vector3& start, const Vector3& end, unsigned int mask,
                    const ColliBase* ignore, int flag);  // 0x8004ED34

    void SetUnk9034(int a) { mUnk9034 = a; }  // inlined in 0x80365C94, name descriptive

private:
    unsigned int mCount;      // +0x0000
    ColliBase* mItems[0x800]; // +0x0004
    unsigned int mCount2004;  // +0x2004
    ColliBase* mUnk2008[0x1C0B];  // +0x2008; its capacity is unknown
    int mUnk9034;             // +0x9034, 0 while a network game runs (0x80365C94)
};

struct ColliTransform {
    ColliTransform() {
        mField00 = 0;
        mField04 = 0;
        mField08 = 0;
        memset(mField0C, 0, sizeof(mField0C));
    }

    unsigned int GetAttributeId() const { return mField00; }  // inlined in 0x80140588

    unsigned int mField00;      // +0x00, attribute id, compared without a sign at 0x80320F58
    int mField04;               // +0x04
    int mField08;               // +0x08
    unsigned char mField0C[20]; // +0x0C
};
struct ColliPoint {
    float mX;
    float mY;
    float mZ;
};
// sizeof 0x18.
struct ColliSegment {
    Vector3 mStart;  // +0x00, copied as a Vector3 by the constructor of BattleCharaTask (0x800E2C64)
    Vector3 mEnd;    // +0x0C
};
// sizeof 0x1C.
struct ColliCapsuleShape : ColliSegment {
    float mRadius;  // +0x18
};
// sizeof 0x18.
struct ColliRay {
    Vector3 mOrigin;     // +0x00
    Vector3 mDirection;  // +0x0C, length 1
};
// Result of a collision query, sizeof 0x50. Layout from 0x8004ED34, which fills one; the
// constructor is inlined in 0x80184188 and 0x80184548.
struct ColliEntry {
    ColliEntry() : mTransform(0), mOwner(0), mUnk3C(0), mUnk40(0) {}

    // Inlined in 0x80140588 and 0x801426A4, the names are descriptive.
    bool IsAttribute(unsigned int attribute) const { return mTransform != 0 && mTransform->GetAttributeId() == attribute; }
    int GetAttribute() const { return mTransform != 0 ? mTransform->GetAttributeId() : -1; }

    int mUnk00;                  // +0x00
    Vector3 mUnk04;              // +0x04
    Vector3 mPosition;           // +0x10, hit position (0x80184188)
    Vector3 mUnk1C;              // +0x1C
    Vector3 mUnk28;              // +0x28
    ColliTransform* mTransform;  // +0x34, its first word is the attribute id (0x80184864)
    ColliBase* mOwner;           // +0x38
    unsigned int mUnk3C;         // +0x3C, bit flags (0x803084DC)
    int mUnk40;                  // +0x40
    Vector3 mUnk44;              // +0x44
};
// Position in the collision grid, sizeof 0x0C.
struct ColliGridPos {
    int mX;     // +0x00, -1: no position
    int mY;     // +0x04
    int mSize;  // +0x08
};
struct ColliVec {
    int mPad0;
    Vector3 mOrigin;  // +0x04
    unsigned char mPad1[12];
    float mW;
};
class ColliBase {
public:
    ColliBase(int type);
    virtual ~ColliBase();
    virtual int Collide1(ColliEntry* entry, int count, Sphere* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliSegment* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);

    bool fn_80056EB0(const ColliGridPos& position) const;  // 0x80056EB0: is this object near the position

    unsigned int GetFlags() const { return mFlags; }
    int fn_801A03F4() const { return (mFlags >> 1) & 1; }  // 0x801A03F4
    void SetFlags(unsigned int flags) { mFlags |= flags; }
    Task* GetOwner() const { return mOwner; }              // 0x801A0400
    void SetOwner(Task* owner) { mOwner = owner; }
    void SetAttribute(int attribute) { mData.mField04 = attribute; }
    void SetFlag(unsigned int flag, int on) {  // inlined at 0x80395C80, name descriptive
        if (on != 0) {
            mFlags |= flag;
        } else {
            mFlags &= ~flag;
        }
    }
    void SetAttributeId(unsigned int id) { mData.mField00 = id; }  // inlined at 0x80395C70, name descriptive
    void ClearFlags(unsigned int flags) { mFlags &= ~flags; }
    void SetEnable(int enable) {  // 0x80338CDC, the name is descriptive
        if (enable) {
            mFlags |= 0x80000000;
        } else {
            mFlags &= ~0x80000000;
        }
    }

protected:
    int mType;                 // +0x04 (3: ColliObject, 4: ColliTree)
    unsigned int mFlags;              // +0x08
    Task* mOwner;              // +0x0C
    int mGridX;                // +0x10
    int mGridY;                // +0x14
    int mGridZ;                // +0x18
    ColliTransform mData;      // +0x1C
};

}  // namespace atn

// The one ColliList; the original pointer name is unknown.
extern atn::ColliList* lbl_8087EE98;
inline atn::ColliList* fn_801404F8() { return lbl_8087EE98; }  // 0x801404F8

inline atn::ColliList* atn::ColliList::GetInstance() { return lbl_8087EE98; }

#endif  // ATN_COLLIBASE_H
