#ifndef ATN_FADECOLOR_H
#define ATN_FADECOLOR_H

#include "atn/FadeCapture.h"

namespace atn {

void FadeColorDrawGlobal(FadeGlobal* global, unsigned int color, float a, float b, float c, float d, float e);

// sizeof 0x80 (0x8006A278).
class FadeColor : public FadeCommon {
public:
    virtual ~FadeColor();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    // Creates the task; the parameters are those of FadeCapture::SetTask. The name is unknown.
    static FadeColor* fn_8006A250(Task* parent, int duration, unsigned int colorStart,
                                  unsigned int colorEnd);  // 0x8006A250

    int mUnk78;  // +0x78, 0; if it is set, the draw mode is 0x13
    int mUnk7C;  // +0x7C, not set by 0x8006A250
};

} // namespace atn

#endif // ATN_FADECOLOR_H
