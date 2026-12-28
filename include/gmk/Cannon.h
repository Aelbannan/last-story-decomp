#pragma once
#ifndef GMK_CANNON_H
#define GMK_CANNON_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "atn/static_string.h"

namespace gmk {

// sizeof 0x930 (allocation in 0x80408324). Vtable 0x8078D3C0.
class Cannon : public GimmickCommon {
public:
    Cannon(atn::Task* parent, int id, int no);  // 0x804083A8
    virtual ~Cannon();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static Cannon* SetTask(atn::Task* parent, int id, int no);  // 0x80408324

private:
    atn::Model mModel;                     // +0xF4
    atn::Model mModelCrush;                // +0x4C4
    atn::EfpFile mEfpShoot;                // +0x894
    atn::EfpFile mEfpCrush;                // +0x8A0
    int mShootWait;                        // +0x8AC, debug label "shootWait"
    int mShootWaitRand;                    // +0x8B0, debug label "shootWaitRand"
    int mUnk8B4;                           // +0x8B4
    atn::static_string<32, char> mUnk8B8;  // +0x8B8
    atn::static_string<32, char> mUnk8D8;  // +0x8D8
    atn::static_string<32, char> mUnk8F8;  // +0x8F8
    int mUnk918;                           // +0x918
    float mUnk91C;                         // +0x91C
    float mUnk920;                         // +0x920
    atn::Vector3 mWindDirection;           // +0x924, debug label "windDirection"
};

}  // namespace gmk

#endif  // GMK_CANNON_H
