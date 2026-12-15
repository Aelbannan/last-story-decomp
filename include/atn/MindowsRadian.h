#pragma once
#ifndef ATN_MINDOWSRADIAN_H
#define ATN_MINDOWSRADIAN_H

#include "atn/MindowsCommon.h"

namespace atn {

class MindowsRadian : public MindowsCommon {
public:
    virtual ~MindowsRadian();
    virtual void ClearText();
    virtual void CommitText();
    virtual void Activate();
    virtual void Draw(MindowsDrawParam* param, int indent, int* rowCounter);

    float* mValue;     // +0x58
    float mMin;        // +0x5C
    float mMax;        // +0x60
    float mStep;       // +0x64
    char mText[64];    // +0x68
};

}  // namespace atn

#endif  // ATN_MINDOWSRADIAN_H
