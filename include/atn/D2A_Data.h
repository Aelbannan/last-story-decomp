#ifndef ATN_D2A_DATA_H
#define ATN_D2A_DATA_H

#include "atn/Crc.h"
#include "atn/D2A_Common.h"
#include "atn/SimpleVector.h"

namespace atn {

namespace d2a {

// Animated variables of a layout. The class names, the six lists and their order come from
// LastWorld_tools.rso (the last VarBase<...> template argument is the list number).
struct VarCurve;  // values by frame, read by 0x801F0544
struct VarFloat;
struct VarPos;
struct VarColor;
struct VarUv;
struct VarString;
struct VarInt;

struct VarFloat {
    unsigned int mCrc;  // +0x00, of the name
    VarCurve* mKeys;    // +0x04
    int mKeyNum;        // +0x08
};

// sizeof 0x48. Names inside a layout are stored as the CRC-32 of the text.
class VarManager {
public:
    VarFloat* fn_801FEB9C(const char* name);     // 0x801FEB9C, searches mFloats
    VarString* GetVariableString(const char* name);  // 0x801FEC74, name descriptive

    // The index selects a component: x or y, or r, g, b, a. Unknown names are ignored.
    void SetVariableFloatCrc(unsigned int crc, float value);             // 0x801FECE0
    void SetVariablePosCrc(unsigned int crc, float value, int index);    // 0x801FED24
    void SetVariableUvCrc(unsigned int crc, float value, int index);     // 0x801FED70
    void SetVariableColorCrc(unsigned int crc, float value, int index);  // 0x801FEDBC
    void SetVariableStringCrc(unsigned int crc, const wchar_t* text);    // 0x801FEE08
    void SetVariableIntCrc(unsigned int crc, int value);                 // 0x801FEEFC
    void fn_801FEF40(int frame);  // 0x801FEF40: evaluates the curves of the variables

    // Inlined everywhere; the names are descriptive.
    void SetVariableFloat(const char* name, float value) { SetVariableFloatCrc(atn::crc32(name), value); }
    void SetVariablePos(const char* name, float value, int index) {
        SetVariablePosCrc(atn::crc32(name), value, index);
    }
    void SetVariableUv(const char* name, float value, int index) { SetVariableUvCrc(atn::crc32(name), value, index); }
    void SetVariableColor(const char* name, float value, int index) {
        SetVariableColorCrc(atn::crc32(name), value, index);
    }
    void SetVariableInt(const char* name, int value) { SetVariableIntCrc(atn::crc32(name), value); }
    void SetVariableString(const char* name, const wchar_t* text) {
        SetVariableStringCrc(atn::crc32(name), text);
    }

private:
    SimpleVector<VarFloat*> mFloats;    // +0x00
    SimpleVector<VarPos*> mPositions;   // +0x0C, searched by 0x801FED24
    SimpleVector<VarUv*> mUvs;          // +0x18, searched by 0x801FED70
    SimpleVector<VarColor*> mColors;    // +0x24, searched by 0x801FEDBC
    SimpleVector<VarString*> mStrings;  // +0x30, searched by 0x801FEC74 and 0x801FEE08
    SimpleVector<VarInt*> mInts;        // +0x3C
};

}  // namespace d2a

struct D2A_DataAnim {
    unsigned char mPad00[4]; // +0x00
    float mField04;          // +0x04
    float mField08;          // +0x08
    float mField0C;          // +0x0C
};

struct D2A_DataChildren {
    unsigned int mCount;      // +0x00
    unsigned int mCapacity;   // +0x04
    D2A_Common** mPtr;        // +0x08
};

// A loaded layout, sizeof 0xA8.
class D2A_Data {
public:
    D2A_Data();
    virtual ~D2A_Data();
    virtual void Update();
    virtual void Draw();
    virtual void Release();


    int fn_801EF9B4();   // 0x801EF9B4
    void fn_801EFB00();  // 0x801EFB00
    D2A_Common* GetPart(unsigned int crc);  // 0x801EFA78, 0 if there is no such part; the name is descriptive

    D2A_DataChildren mChildren;   // +0x04
    d2a::VarManager mVars;        // +0x10
    float mLastFrame;             // +0x58, length of the animation
    float mFrame;                 // +0x5C
    unsigned char mPad60[0x28];   // +0x60
    unsigned int mCount88;        // +0x88
    D2A_DataAnim* mAnims;         // +0x8C
    unsigned int mField90;        // +0x90
    unsigned int mField94;        // +0x94
    unsigned int mField98;        // +0x98
    D2ADrawCallback mCallback9C;  // +0x9C, changes the color of a text before it is drawn (0x804A39EC)
    unsigned int mFieldA0[2];     // +0xA0
};

} // namespace atn

#endif // ATN_D2A_DATA_H
