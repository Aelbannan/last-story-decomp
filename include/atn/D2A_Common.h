#ifndef ATN_D2A_COMMON_H
#define ATN_D2A_COMMON_H

#include "atn/D2ARect.h"
#include "atn/SimpleVector.h"

namespace atn {

struct D2AColor {
    float mField00; // +0x00
    float mField04; // +0x04
    float mField08; // +0x08
    float mField0C; // +0x0C
};

struct D2AParam {
    float mField00; // +0x00
    int mField04;   // +0x04
};

struct D2AOutTransform {
    float mField00; // +0x00
    float mField04; // +0x04
    float mField08; // +0x08
    float mField0C; // +0x0C
    float mField10; // +0x10
    float mField14; // +0x14
};
struct D2ACurve;

}  // namespace atn

// Value of an animation curve; the second argument is kept in 0x8087EF80 while it is evaluated.
extern "C" float fn_800A6BD4(atn::D2ACurve* curve, float value);

namespace atn {

struct D2APartNode {
    unsigned int mField00;   // +0x00
    unsigned int mField04;   // +0x04
    unsigned char* mField08; // +0x08
};

struct D2ADataList {
    unsigned char mPad00[0x0C]; // +0x00
    unsigned int mCount;        // +0x0C
    unsigned int mPad10;        // +0x10
    D2APartNode** mPtr;         // +0x14
};

class D2A_Common;

typedef void (*D2ADrawCallback)(D2A_Common* common, D2AColor* color, D2AColor* optColor);

struct D2ACommonData {
    unsigned char mPad00[0x10];    // +0x00
    D2ADataList mList10;           // +0x10
    SimpleVector<D2APartNode*> mVec28;  // +0x28
    unsigned char mPad34[0x0C];    // +0x34
    SimpleVector<D2APartNode*> mVec40;  // +0x40
    unsigned char mPad4C[0x10];    // +0x4C
    float mField5C;                // +0x5C
    unsigned char mPad60[0x40];    // +0x60
    D2ADrawCallback mCallback;     // +0xA0
};

class D2A_Common {
public:
    virtual ~D2A_Common();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Draw();
    virtual int Slot5();
    virtual void Slot6();

    void SetParent(D2A_Common* parent);
    int CheckRange() const;
    void Noop();
    // Adds the parts of this object to the lists of mData; called by the Slot1 overrides. The name is unknown.
    void fn_801EC784();  // 0x801EC784

    unsigned int mField04;       // +0x04
    unsigned short mField08;     // +0x08
    unsigned short mField0A;     // +0x0A
    unsigned short mField0C;     // +0x0C
    unsigned short mMode0E;      // +0x0E
    unsigned int mField10;       // +0x10
    float mField14;              // +0x14
    float mField18;              // +0x18
    D2APartNode mPart1C;         // +0x1C
    unsigned char mPad28[0x20];  // +0x28
    D2ARect mRect48;             // +0x48
    D2APartNode mPart5C;         // +0x5C
    unsigned char mPad68[0x18];  // +0x68
    D2AColor mColor80;           // +0x80
    D2APartNode mPart90;         // +0x90
    float mField9C;              // +0x9C
    D2APartNode mPartA0;         // +0xA0
    int mFieldAC;                // +0xAC
    unsigned char mPadB0[0x8];   // +0xB0
    D2APartNode mPartB8;         // +0xB8
    unsigned char mPadC4[0x18];  // +0xC4
    float mFieldDC;              // +0xDC
    float mFieldE0;              // +0xE0
    float mFieldE4;              // +0xE4
    float mFieldE8;              // +0xE8
    D2APartNode mPartEC;         // +0xEC
    float mFieldF8;              // +0xF8
    D2ACommonData* mData;        // +0xFC
    D2A_Common* mParent;         // +0x100
    D2ACurve* mCurves[10];       // +0x104
};

} // namespace atn


#endif // ATN_D2A_COMMON_H
