#pragma once
#ifndef GMK_FALLINGTOWER_H
#define GMK_FALLINGTOWER_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"
#include "atn/static_string.h"

namespace gmk {

// sizeof 0x5E0 (allocation in 0x8040FAC0). Vtable 0x8078D6E8.
class FallingTower : public GimmickCommon {
public:
    // A sine wave of the swaying. sizeof 0x0C. The name is descriptive.
    struct Wave {
        Wave() : mUnk00(0.0f), mUnk04(1.0f), mUnk08(0.0f) {}

        float Calc(float time) const;

        float mUnk00;  // +0x00, 0
        float mUnk04;  // +0x04, 1
        float mUnk08;  // +0x08, 0
    };

    FallingTower(atn::Task* parent, int id, int no);  // 0x8040FB44
    virtual ~FallingTower();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot26(int state);

    static FallingTower* SetTask(atn::Task* parent, int id, int no);  // 0x8040FAC0

private:
    void ChangeWave(int from, int to);
    void fn_8041044C();

    atn::Model mModel;                     // +0xF4
    atn::ColliObject mColli;               // +0x4C4
    atn::EfpFile mEfp;                     // +0x54C
    int mUnk558;                           // +0x558
    int mUnk55C;                           // +0x55C
    int mUnk560;                           // +0x560
    int mUnk564;                           // +0x564
    atn::static_string<32, char> mUnk568;  // +0x568
    float mUnk588;                         // +0x588, 1
    float mWaveBlend[2];                   // +0x58C
    Wave mWave[2][2];                      // +0x594
    unsigned char mUnk5C4[8];              // +0x5C4, unknown
    float mUnk5CC;                         // +0x5CC
    float mUnk5D0;                         // +0x5D0
    float mUnk5D4;                         // +0x5D4
    Wave* mUnk5D8;                         // +0x5D8, points to an element of mWave
    Wave* mUnk5DC;                         // +0x5DC, points to an element of mWave
};

}  // namespace gmk

#endif  // GMK_FALLINGTOWER_H
