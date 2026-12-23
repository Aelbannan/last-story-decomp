#ifndef ATN_D2A_MESSAGE_H
#define ATN_D2A_MESSAGE_H

#include "atn/D2A_Common.h"

namespace atn {

struct D2AMessagePart : public D2APartNode {
};

struct D2AMessageElement {
    unsigned int mField00;     // +0x00
    unsigned int mField04;     // +0x04
    unsigned char* mField08;   // +0x08

    ~D2AMessageElement();
};

struct D2AMessageHolder {
    D2AMessagePart mPart;
    D2AMessageElement mElements[1];
};

class D2A_Message : public D2A_Common {
public:
    virtual ~D2A_Message();
    virtual void Slot1();
    virtual void Slot3();
    virtual void Draw();

    unsigned short mField12C;            // +0x12C, passed to Font::GetFontSizeUnicode (0x804A5824)
    unsigned short mField12E;            // +0x12E, 1: the text is centered, 2: right-aligned
    float mField130;                     // +0x130, set by D2A_Task::fn_801F4DDC
    D2AMessageHolder mHolder;         // +0x134
};

} // namespace atn

#endif // ATN_D2A_MESSAGE_H
