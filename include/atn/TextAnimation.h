#ifndef ATN_TEXTANIMATION_H
#define ATN_TEXTANIMATION_H

#include "atn/Task.h"

namespace atn {

class TextAnimation;

struct TextAnimElem {
    unsigned char mPad00[0x48];
};

void TextAnimDrawElem(TextAnimation* self, TextAnimElem* elem, int value, int index);

class TextAnimation : public Task {
public:
    virtual ~TextAnimation();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

private:
    TextAnimElem* mElems48;    // +0x48
    int mCount4C;              // +0x4C
    int mPad50;                // +0x50
    int* mValues54;            // +0x54
    int mCount58;              // +0x58
    int mPad5C;                // +0x5C
    unsigned char mPad60[0x24];
    int* mFlags84;             // +0x84
};

} // namespace atn

#endif // ATN_TEXTANIMATION_H
