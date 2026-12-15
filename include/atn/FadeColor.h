#ifndef ATN_FADECOLOR_H
#define ATN_FADECOLOR_H

#include "atn/FadeCapture.h"

namespace atn {

void FadeColorDrawGlobal(FadeGlobal* global, unsigned int color, float a, float b, float c, float d, float e);

class FadeColor : public FadeCaptureBase {
public:
    virtual ~FadeColor();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

};

} // namespace atn

#endif // ATN_FADECOLOR_H
