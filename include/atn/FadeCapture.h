#ifndef ATN_FADECAPTURE_H
#define ATN_FADECAPTURE_H

#include "atn/Task.h"

namespace atn {

struct FadeCaptureMember {
    ~FadeCaptureMember();
    unsigned char mPad00[0x30];
};

struct FadeGlobal {
    unsigned char mPad00[0xA0];
    int mFieldA0;
};

struct FadeGlobal2 {
    unsigned char mPad00[0x3C];
    unsigned int mField3C;
    unsigned int mField40;
};

void FadeCaptureDraw(FadeGlobal* global, unsigned int color, FadeCaptureMember* member, float value);
extern FadeGlobal* gFadeGlobal;
extern FadeGlobal2* gFadeGlobal2;

class FadeCaptureBase : public Task {
public:
    virtual ~FadeCaptureBase() {
    }

protected:
    Task* mTask48;                  // +0x48
    int mTime4C;                    // +0x4C
    int mPad50;                     // +0x50
    int mDuration54;                // +0x54
    int mStart58;                   // +0x58
    unsigned char mPad5C[0x10];
    unsigned int mColorStart6C;     // +0x6C
    unsigned int mColorEnd70;       // +0x70
    float mFloat74;                 // +0x74
    int* mPtr78;                    // +0x78
};

class FadeCapture : public FadeCaptureBase {
public:
    virtual ~FadeCapture();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

private:
    FadeCaptureMember mMember7C;    // +0x7C
};

} // namespace atn

#endif // ATN_FADECAPTURE_H
