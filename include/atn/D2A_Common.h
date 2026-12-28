#ifndef ATN_D2A_COMMON_H
#define ATN_D2A_COMMON_H

#include "atn/Color.h"
#include "atn/D2ARect.h"
#include "atn/D2A_Var.h"

namespace atn {

struct D2AParam {
    // 0x801FF75C
    D2AParam() : mField00(0.0f), mField04(0) {}

    float mField00; // +0x00
    int mField04;   // +0x04
};

// The constructor at 0x801FF8EC is the one the compiler makes.
struct D2AOutTransform {
    float mField00; // +0x00
    float mField04; // +0x04
    Color mColor;   // +0x08
};

class D2A_Common;
class D2A_Data;

typedef void (*D2ADrawCallback)(D2A_Common* common, Color* color, Color* optColor);

// Compiled formula that changes one value of a part, null if there is none. The names are descriptive.
struct D2AFormula {
    D2AFormula() : mCode(0) {}

    unsigned char* mCode;  // +0x00
};

class D2A_Common {
public:
    D2A_Common(D2A_Data* data, int index);  // 0x801EC158
    virtual ~D2A_Common();
    virtual void AddVariables();  // name descriptive
    virtual void Slot2();
    virtual void Slot3();
    virtual void Draw();
    virtual int IsLoading();  // name descriptive
    virtual void Slot6();

    void SetParent(D2A_Common* parent);
    int CheckRange() const;
    void Noop();
    // 0x801ED928, name descriptive: placement and color of the part on the screen, with those of its parents
    void CalcPlacement(D2ARect* rect, Color* color, D2AParam* param, D2AOutTransform* transform);
    // Adds the variables of this part to those of mData; called by the AddVariables overrides. The name is
    // descriptive.
    void AddCommonVariables();  // 0x801EC784

    unsigned int GetCrc() const { return mField04; }  // inlined in 0x804A660C, name descriptive

    unsigned int mField04;       // +0x04, CRC-32 of the name (0x801EFA78)
    unsigned short mField08;     // +0x08
    unsigned short mField0A;     // +0x0A
    unsigned short mField0C;     // +0x0C
    unsigned short mMode0E;      // +0x0E
    unsigned int mField10;       // +0x10
    float mField14;              // +0x14
    float mField18;              // +0x18
    d2a::VarPos mPos;            // +0x1C
    d2a::VarColor mColor;        // +0x5C: 0.0 to 255.0
    d2a::VarFloat mRotate;       // +0x90: degrees
    d2a::VarInt mBlend;          // +0xA0: blend mode, negative for a picture without colors (0x801FA360)
    float mCenterX;              // +0xB0: center of the rotation
    float mCenterY;              // +0xB4
    d2a::VarColor mShadowColor;  // +0xB8
    d2a::VarFloat mShadowLength; // +0xEC
    D2A_Data* mData;             // +0xFC
    D2A_Common* mParent;         // +0x100
    D2AFormula mPosFormulas[5];    // +0x104
    D2AFormula mColorFormulas[4];  // +0x118
    D2AFormula mRotateFormula;     // +0x128
};

} // namespace atn


#endif // ATN_D2A_COMMON_H
