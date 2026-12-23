#pragma once
#ifndef GMK_WINDYITEM_H
#define GMK_WINDYITEM_H

#include "GimmickCommon.h"
#include "Unk8032AF90.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/Matrix3x4.h"
#include "gmk/Unk8044D710.h"

namespace gmk {

// sizeof 0xF28 (allocation in 0x80436E34). Vtable 0x8078EF70.
class WindyItem : public GimmickCommon {
public:
    // sizeof 0x64.
    struct UnkF8 {
        UnkF8()
            : mUnk00(0.0f, 0.0f, 0.0f),
              mUnk0C(0.0f),
              mUnk10(0.0f, 0.0f, 0.0f),
              mUnk1C(0.0f),
              mUnk20(0.0f),
              mUnk24(0.0f) {}

        atn::Vector3 mUnk00;    // +0x00
        float mUnk0C;           // +0x0C
        atn::Vector3 mUnk10;    // +0x10
        float mUnk1C;           // +0x1C
        float mUnk20;           // +0x20
        float mUnk24;           // +0x24
        atn::Vector3 mUnk28;    // +0x28
        atn::Matrix3x4 mUnk34;  // +0x34
    };

    // sizeof 0x188. Constructor 0x80437054, destructor 0x8043711C.
    struct Unk288 {
        Unk288();
        ~Unk288();

        int mUnk00;             // +0x00
        atn::Matrix3x4 mUnk04;  // +0x04
        Unk8032AF90 mPath;      // +0x34
        float mUnk84;           // +0x84
        float mUnk88;           // +0x88
        int mUnk8C;             // +0x8C
        Unk8044D710 mUnk90;     // +0x90
        int mUnk184;            // +0x184
    };

    WindyItem(atn::Task* parent, int id, int no);  // 0x80436EB8
    virtual ~WindyItem();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot26(int state);

    static WindyItem* SetTask(atn::Task* parent, int id, int no);  // 0x80436E34

private:
    int mUnkF4;                // +0xF4
    UnkF8 mUnkF8[4];           // +0xF8
    Unk288 mUnk288[8];         // +0x288
    int mUnkEC8;               // +0xEC8
    int mUnkECC;               // +0xECC, 5
    int mUnkED0;               // +0xED0, 2
    int mUnkED4;               // +0xED4, -1
    int mUnkED8;               // +0xED8
    int mUnkEDC;               // +0xEDC, 300
    int mUnkEE0;               // +0xEE0, 90
    int mUnkEE4;               // +0xEE4
    int mUnkEE8;               // +0xEE8, 5
    int mUnkEEC;               // +0xEEC
    int mUnkEF0;               // +0xEF0, 1500
    float mUnkEF4;             // +0xEF4, 10
    UnkF8* mUnkEF8;            // +0xEF8, points to an element of mUnkF8
    int mUnkEFC;               // +0xEFC
    int mUnkF00;               // +0xF00, 300
    int mUnkF04;               // +0xF04, 10
    int mUnkF08;               // +0xF08
    atn::EfpFile mUnkF0C;      // +0xF0C
    atn::EffFile mUnkF18;      // +0xF18
    unsigned char mUnkF24[4];  // +0xF24, unknown
};

}  // namespace gmk

#endif  // GMK_WINDYITEM_H
