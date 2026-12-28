#pragma once
#ifndef GMK_CHARALIGHT_H
#define GMK_CHARALIGHT_H

#include "GimmickCommon.h"
#include "atn/CoverageMap.h"
#include "atn/Vector2.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x1A0 (allocation in 0x80422610). Vtable 0x8078E2A8.
class CharaLight : public GimmickCommon {
public:
    // Light of one state, debug label "StateParam:%d". sizeof 0x0C. The name is descriptive.
    struct StateParam {
        StateParam() : mUnk00(0.0f), mSize(0.0f, 0.0f) {}

        float mUnk00;        // +0x00
        atn::Vector2 mSize;  // +0x04, debug labels "SizeX" and "SizeZ"
    };

    CharaLight(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80422684
    virtual ~CharaLight();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static CharaLight* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80422610

private:
    const gs::GimmickPoint* mPoint;  // +0xF4
    atn::CoverageMap mLight;         // +0xF8
    CharaTask* mUnk148;              // +0x148
    int mUnk14C;                     // +0x14C
    float mUnk150;                   // +0x150
    StateParam mStateParam[5];       // +0x154
    atn::Vector2 mUnk190;            // +0x190, previous size
    atn::Vector2 mSize;              // +0x198, debug labels "SizeX" and "SizeZ"
};

}  // namespace gmk

#endif  // GMK_CHARALIGHT_H
