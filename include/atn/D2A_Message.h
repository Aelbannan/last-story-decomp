#ifndef ATN_D2A_MESSAGE_H
#define ATN_D2A_MESSAGE_H

#include "atn/D2A_Common.h"

namespace atn {

class D2A_Message : public D2A_Common {
public:
    D2A_Message(D2A_Data* data, int index);
    virtual ~D2A_Message();
    virtual void AddVariables();
    virtual void Slot3();
    virtual void Draw();

    unsigned short mField12C;            // +0x12C, passed to Font::GetFontSizeUnicode (0x804A5824)
    unsigned short mField12E;            // +0x12E, 1: the text is centered, 2: right-aligned
    float mField130;                     // +0x130, set by D2A_Task::SetLineSpace
    d2a::VarString mText;                // +0x134
};

} // namespace atn

#endif // ATN_D2A_MESSAGE_H
