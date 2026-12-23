#pragma once
#ifndef MP_D2ACOMMONDIALOG_H
#define MP_D2ACOMMONDIALOG_H

#include "atn/D2A_Task.h"

namespace MP {

// Partial layout, from 0x804AC79C, 0x804ACAF8 and 0x804ACDBC.
class D2ACommonDialog : public atn::Task {
public:
    virtual ~D2ACommonDialog();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    bool IsClosed() const { return mUnk4C == 0; }  // 0x804D6000

    int mUnk48;                // +0x48
    int mUnk4C;                // +0x4C, 0 while closed, 4 or 5 once answered
    int mUnk50;                // +0x50, layout in use
    atn::D2A_Task* mUnk54[6];  // +0x54
};

}  // namespace MP

extern MP::D2ACommonDialog* lbl_8087F588;

#endif  // MP_D2ACOMMONDIALOG_H
