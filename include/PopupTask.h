#pragma once
#ifndef POPUPTASK_H
#define POPUPTASK_H

#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"

namespace atn {
class D2A_Task;
class Matrix3x4;
}  // namespace atn

// sizeof 0x17D8. Creator 0x8054A6EC, constructor 0x8054A754, destructor 0x8054A924, vtable 0x80794A84.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class PopupTask : public atn::Task {
public:
    struct Unk94;

    // sizeof 0xB4, constructor 0x8054A858, destructor 0x8054A8E4.
    struct Unk50 {
        Unk50()
            : mUnk00(0), mUnk04(0.0f), mUnk08(0.0f), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0), mUnk1C(1),
              mUnk60(0.0f, 0.0f, 0.0f), mUnk6C(0.0f, 0.0f, 0.0f), mUnk78(0), mUnk7C(-1), mUnk80(-1), mUnk84(0),
              mUnk88(0), mUnk8C(0), mUnk90(0), mUnk94(0), mUnk98(0), mUnk9C(0), mUnkA0(0), mUnkA4(0), mUnkA8(0),
              mUnkAC(0), mUnkB0(0) {}

        struct Unk88;
        struct Unk90;
        struct Unk98;
        struct Unk9C;
        struct UnkA0;
        struct UnkA4;
        struct UnkA8;
        struct UnkAC;
        int mUnk00;           // +0x00, 0x8054B0F4
        float mUnk04;         // +0x04, 0x8054B1E0
        float mUnk08;         // +0x08, 0x8054B1E8
        int mUnk0C;           // +0x0C, 0x8054B1F0
        int mUnk10;           // +0x10, 0x8054B1F8
        int mUnk14;           // +0x14, 0x8054B200
        int mUnk18;           // +0x18, 0x8054B208
        int mUnk1C;           // +0x1C, 0x8054B210
        atn::static_string<32, wchar_t> mUnk20;  // +0x20, text
        atn::Vector3 mUnk60;  // +0x60, 0x8054B23C
        atn::Vector3 mUnk6C;  // +0x6C, 0x8054B250
        int mUnk78;           // +0x78, 0x8054B260
        int mUnk7C;           // +0x7C, 0x8054B268
        int mUnk80;           // +0x80, 0x8054B270
        int mUnk84;           // +0x84, 0x8054B278
        Unk88* mUnk88;        // +0x88, 0x8054B280
        int mUnk8C;           // +0x8C, 0x8054B288
        Unk90* mUnk90;        // +0x90, 0x8054B128
        Unk94* mUnk94;        // +0x94, 0x8054B118
        Unk98* mUnk98;        // +0x98, 0x8054B138
        Unk9C* mUnk9C;        // +0x9C, 0x8054B148
        UnkA0* mUnkA0;        // +0xA0, 0x8054B158
        UnkA4* mUnkA4;        // +0xA4, 0x8054B168
        UnkA8* mUnkA8;        // +0xA8, 0x8054B178
        UnkAC* mUnkAC;        // +0xAC, 0x8054B188
        const atn::Matrix3x4* mUnkB0;  // +0xB0, 0x8054B2D0, node that the text follows
    };

    // sizeof 0xC.
    struct Unk16D8 {
        unsigned char mUnk00[0x8];  // +0x00, unknown
        int mUnk08;                 // +0x08, 0x8054A7E8
    };

    // Popup with an animation, sizeof 0x108. 0x8054E52C returns the one of the task.
    struct Unk94 {
        unsigned char mUnk00[0x4];  // +0x000, unknown
        atn::D2A_Task* mUnk04;      // +0x004, data/d2anime/ui_combo.d2a
        Unk16D8 mUnk08[21];         // +0x008
        unsigned char mUnk104[0x4]; // +0x104, unknown
    };

    explicit PopupTask(atn::Task* parent);
    virtual ~PopupTask();        // slot 0, 0x8054A924
    virtual bool Query();        // slot 1, 0x8054B048
    virtual void LoopExecute();  // slot 2, 0x8054B0A0
    virtual void Draw();         // slot 3, 0x8054B328

    int mUnk48;                            // +0x48, 0x8054A790
    atn::static_vector<Unk50, 32> mUnk4C;  // +0x4C, count and elements of 0xB4 bytes
    Unk94 mUnk16D0;                        // +0x16D0
};

extern PopupTask* lbl_8087F8A8;

inline PopupTask* fn_8036635C() { return lbl_8087F8A8; }  // 0x8036635C, weak function

#endif  // POPUPTASK_H
