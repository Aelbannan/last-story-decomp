#pragma once
#ifndef GAMETEXTMESSAGEWINDOW_H
#define GAMETEXTMESSAGEWINDOW_H

#include "atn/SoundHandle.h"
#include "atn/Task.h"

namespace atn {
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

// sizeof 0x1C0. Creator 0x803B612C, constructor 0x803B6190, destructor 0x803B6260, vtable 0x8078B460.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameTextMessageWindow : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk4C;

    explicit GameTextMessageWindow(atn::Task* parent);
    virtual ~GameTextMessageWindow();  // slot 0, 0x803B6260
    virtual bool Query();              // slot 1, 0x803B62C8
    virtual void LoopExecute();        // slot 2, 0x803B6324

    // Inlined in 0x803A5804, the name is descriptive.
    bool IsReady(float time) const { return mUnk50 == 0 || IsTimeOver(time); }
    int GetUnk50() const { return mUnk50; }  // the same
    bool IsTimeOver(float time) const { return time <= mUnk60; }

    atn::D2A_TaskInstanceBase<32, 8>* mUnk48;  // +0x48, 0x803B61C8
    Unk4C* mUnk4C;                             // +0x4C, 0x803B61CC
    int mUnk50;                                // +0x50, 0x803B61D0
    int mUnk54;                                // +0x54, 0x803B61D4
    int mUnk58;                                // +0x58, 0x803B61D8
    int mUnk5C;                                // +0x5C, 0x803B61DC
    float mUnk60;                              // +0x60, 0x803B61E0
    int mUnk64;                                // +0x64, 0x803B61E4
    float mUnk68;                              // +0x68, 0x803B61E8
    atn::SoundHandle mUnk6C;                   // +0x6C, constructed at 0x803B61EC
    bool mUnk70;                               // +0x70, 0x803B61F0
    bool mUnk71;                               // +0x71, 0x803B61FC
    int mUnk74;                                // +0x74, 0x803B6200
    int mUnk78;                                // +0x78, 0x803B6204
    int mUnk7C;                                // +0x7C, 0x803B6208
    int mUnk80;                                // +0x80, 0x803B620C
    int mUnk84;                                // +0x84, 0x803B6210
    int mUnk88;                                // +0x88, 0x803B6214
    bool mUnk8C;                               // +0x8C, 0x803B6218
    unsigned char mUnk8D[0x1F];                // +0x8D, unknown
    int mUnkAC;                                // +0xAC, 0x803B621C
    int mUnkB0;                                // +0xB0, 0x803B6220
    int mUnkB4;                                // +0xB4, 0x803B6224
    int mUnkB8[64];                            // +0xB8, indexed at 0x803B6854; length up to the next known member
    unsigned int mUnk1B8;                      // +0x1B8, 0x803B6228, bit flags
    unsigned char mUnk1BC[0x4];                // +0x1BC, unknown
};

#endif  // GAMETEXTMESSAGEWINDOW_H
