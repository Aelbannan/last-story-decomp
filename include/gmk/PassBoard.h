#pragma once
#ifndef GMK_PASSBOARD_H
#define GMK_PASSBOARD_H

#include "GimmickCommon.h"
#include "atn/ColliBox.h"

namespace gmk {

// sizeof 0x928 (allocation in 0x8042D628). Vtable 0x8078EA40.
class PassBoard : public GimmickCommon {
public:
    // sizeof 0x08.
    struct Unk864 {
        struct Unk00;  // real type unknown

        Unk864() : mUnk00(0), mUnk04(0) {}

        Unk00* mUnk00;           // +0x00, read at +0x3C, +0x4C and +0x5C (0x8042D9BC)
        atn::Matrix3x4* mUnk04;  // +0x04, argument of PSMTXMultVec (0x8042D9E0)
    };

    PassBoard(atn::Task* parent, int id, int no);  // inlined in SetTask
    virtual ~PassBoard();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static PassBoard* SetTask(atn::Task* parent, int id, int no);  // 0x8042D628

private:
    atn::Model mModel;         // +0xF4
    atn::ColliBox mColli;      // +0x4C4
    float mUnk83C;             // +0x83C
    float mUnk840;             // +0x840
    float mUnk844;             // +0x844
    float mUnk848;             // +0x848
    float mUnk84C;             // +0x84C
    float mUnk850;             // +0x850
    atn::Vector3 mUnk854;      // +0x854
    int mUnk860;               // +0x860
    Unk864 mUnk864[5];         // +0x864
    char mUnk88C[128];         // +0x88C, material name
    float mUnk90C[4];          // +0x90C
    unsigned char mUnk91C[4];  // +0x91C, unknown
    float mUnk920;             // +0x920
    unsigned char mUnk924[4];  // +0x924, unknown
};

}  // namespace gmk

#endif  // GMK_PASSBOARD_H
