#pragma once
#ifndef MP_SOFTKEYBOARD_H
#define MP_SOFTKEYBOARD_H

#include "atn/SoftKeyboardU.h"
#include "atn/Task.h"

namespace atn {
class D2A_Task;
}  // namespace atn

namespace MP {

// sizeof 0x25C0. Creator 0x80502978, constructor 0x805029E0, destructor 0x80504A44, vtable 0x80792D38.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class SoftKeyboard : public atn::Task {
public:
    explicit SoftKeyboard(atn::Task* parent);
    virtual ~SoftKeyboard();     // slot 0, 0x80504A44
    virtual bool Query();        // slot 1, 0x80504AB8
    virtual void LoopExecute();  // slot 2, 0x80504D50
    virtual void Draw();         // slot 3, 0x80505084

    atn::D2A_Task* mUnk48;          // +0x48, /data/d2anime/online_name_logo.d2a
    atn::D2A_Task* mUnk4C;          // +0x4C, /data/d2anime/online_name_base.d2a
    atn::D2A_Task* mUnk50[38];      // +0x50, /data/d2anime/online_name_key1.d2a
    atn::D2A_Task* mUnkE8[4];       // +0xE8, loop to 4 at 0x805051C0
    void SetText(const wchar_t* text) { mKeyboard.SetText(text); }  // inlined in 0x804AF520
    const wchar_t* GetText() const { return mKeyboard.GetText(); }  // inlined in 0x804B0A78

    atn::SoftKeyboardU mKeyboard;   // +0xF8, sizeof 0x24B4
    int mUnk25AC;                   // +0x25AC, 0x80502A58
    int mUnk25B0;                   // +0x25B0, 0x80502A64
    int mUnk25B4;                   // +0x25B4, 0x80502A6C
    int mUnk25B8;                   // +0x25B8, 0x80502A74
    unsigned char mUnk25BC[0x4];    // +0x25BC, unknown
};

}  // namespace MP

extern MP::SoftKeyboard* lbl_8087F860;

#endif  // MP_SOFTKEYBOARD_H
