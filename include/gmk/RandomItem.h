#pragma once
#ifndef GMK_RANDOMITEM_H
#define GMK_RANDOMITEM_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "atn/SimpleVector.h"
#include "gmk/Unk8044D710.h"

class CharaTask;

namespace gmk {

// sizeof 0x268 (allocation in 0x80432CF0). Vtable 0x8078EE40.
class RandomItem : public GimmickCommon {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk12C;

    // sizeof 0x1C. Constructor 0x804345E0.
    struct Unk08 {
        Unk08();

        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
        int mUnk08;  // +0x08
        int mUnk0C;  // +0x0C
        int mUnk10;  // +0x10
        int mUnk14;  // +0x14
        int mUnk18;  // +0x18
    };

    // sizeof 0x830. Constructor 0x804345C8, destructor 0x80432E50.
    struct Unk138 {
        Unk138();
        ~Unk138();

        int mUnk00;                       // +0x00
        int mUnk04;                       // +0x04
        atn::SimpleVector<Unk08> mUnk08;  // +0x08
        int mUnk14;                       // +0x14
        unsigned char mUnk18[0x800];      // +0x18, unknown
        float mUnk818;                    // +0x818
        int mUnk81C;                      // +0x81C
        int mUnk820;                      // +0x820
        int mUnk824;                      // +0x824
        int mUnk828;                      // +0x828
        int mUnk82C;                      // +0x82C
    };

    RandomItem(atn::Task* parent, int id, int no);  // 0x80432D74
    virtual ~RandomItem();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot26(int state);

    static RandomItem* SetTask(atn::Task* parent, int id, int no);  // 0x80432CF0

private:
    atn::EfpFile mUnkF4;                // +0xF4
    atn::EfpFile mUnk100;               // +0x100
    atn::EfpFile mUnk10C;               // +0x10C
    int mUnk118;                        // +0x118
    int mUnk11C;                        // +0x11C
    float mUnk120;                      // +0x120
    int mUnk124;                        // +0x124
    int mUnk128;                        // +0x128
    atn::SimpleVector<Unk12C> mUnk12C;  // +0x12C
    atn::SimpleVector<Unk138> mUnk138;  // +0x138
    CharaTask* mUnk144;                 // +0x144
    int mUnk148;                        // +0x148
    int mUnk14C;                        // +0x14C
    int mUnk150;                        // +0x150
    atn::Vector3 mUnk154;               // +0x154
    int mUnk160;                        // +0x160
    int mUnk164;                        // +0x164, 5
    int mUnk168;                        // +0x168
    Unk8044D710 mUnk16C;                // +0x16C
    int mUnk260;                        // +0x260
    unsigned char mUnk264[4];           // +0x264, unknown
};

}  // namespace gmk

#endif  // GMK_RANDOMITEM_H
