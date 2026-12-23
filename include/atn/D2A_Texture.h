#ifndef ATN_D2A_TEXTURE_H
#define ATN_D2A_TEXTURE_H

#include "atn/D2A_Common.h"
#include "atn/Texture.h"
#include "atn/Vector4.h"

namespace atn {

struct D2ATexturePart : public D2APartNode {
    unsigned char mPad0C[0x18]; // +0x0C
    float mField24;             // +0x24
    float mField28;             // +0x28
    float mField2C;             // +0x2C
    float mField30;             // +0x30
};

class D2A_Texture : public D2A_Common {
public:
    virtual ~D2A_Texture();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Draw();
    virtual int Slot5();
    virtual void Slot6();

    // Load another texture of the directory of the path. The other argument is always 1.
    int fn_801FD5A0(const char* path, int arg1);  // 0x801FD5A0
    int fn_801FDA20(const char* path, int arg1);  // 0x801FDA20
    void GetRect(D2ARect* rect, Vector4* uv);

    D2ATexturePart mPart12C;       // +0x12C
    D2ATexturePart mPart160;       // +0x160
    Texture mMaterial194; // +0x194
    Texture mMaterial1C4; // +0x1C4
    unsigned char* mFormulas[8];          // +0x1F4
};

} // namespace atn

#endif // ATN_D2A_TEXTURE_H
