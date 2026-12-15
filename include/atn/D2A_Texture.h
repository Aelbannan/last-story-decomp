#ifndef ATN_D2A_TEXTURE_H
#define ATN_D2A_TEXTURE_H

#include "atn/D2A_Common.h"
#include "atn/FadeCapture.h"

namespace atn {

struct D2ATexturePart : public D2APartNode {
    unsigned char mPad0C[0x18]; // +0x0C
    float mField24;             // +0x24
    float mField28;             // +0x28
    float mField2C;             // +0x2C
    float mField30;             // +0x30
};

typedef FadeCaptureMember D2ATextureMaterial;

class D2A_Texture : public D2A_Common {
public:
    virtual ~D2A_Texture();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Draw();
    virtual int Slot5();
    virtual void Slot6();

    void GetRect(D2ARect* rect, D2AColor* color);

    D2ATexturePart mPart12C;       // +0x12C
    D2ATexturePart mPart160;       // +0x160
    D2ATextureMaterial mMaterial194; // +0x194
    D2ATextureMaterial mMaterial1C4; // +0x1C4
    D2ACurve* mCurves[8];          // +0x1F4
};

} // namespace atn

#endif // ATN_D2A_TEXTURE_H
