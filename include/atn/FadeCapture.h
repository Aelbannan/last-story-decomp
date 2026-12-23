#ifndef ATN_FADECAPTURE_H
#define ATN_FADECAPTURE_H

#include "atn/FadeCommon.h"
#include "atn/Texture.h"

namespace atn {

struct FadeGlobal {
    unsigned char mPad00[0xA0];
    int mFieldA0;
};

struct FadeGlobal2 {
    unsigned char mPad00[0x3C];
    unsigned int mField3C;
    unsigned int mField40;
};

void FadeCaptureDraw(FadeGlobal* global, unsigned int color, Texture* texture, float value);
extern FadeGlobal* gFadeGlobal;
extern FadeGlobal2* gFadeGlobal2;

// sizeof 0xB0 (0x8006A5DC). SetTask is in LastWorld_tools.rso.
class FadeCapture : public FadeCommon {
public:
    virtual ~FadeCapture();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    static FadeCapture* SetTask(Task* parent, int duration, unsigned int colorStart, unsigned int colorEnd,
                                int arg4);  // 0x8006A5A8
    void fn_8006A900();                                        // 0x8006A900: captures the screen
    void SetUnk78(int value) { mUnk78 = value; }               // inlined in 0x8051F7D4, name descriptive

    // Public: GameTask sets it (0x8036E430).
    int mUnk78;           // +0x78, 0xE
    Texture mMember7C;    // +0x7C
    int mUnkAC;           // +0xAC, 0
};

} // namespace atn

#endif // ATN_FADECAPTURE_H
