#pragma once
#ifndef GMK_SWINGOBJECT_H
#define GMK_SWINGOBJECT_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "atn/ModelBase.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x3A8 (allocation in 0x803FE390). Vtable 0x8078D098.
// LastWorld_tools.rso also names gmk::SwingObjectInstance, probably what the elements of mUnk35C point to.
class SwingObject : public GimmickCommon {
public:
    // sizeof 0x24.
    struct Swing {
        Swing() : mWindVec(0.0f), mTwistPower(0.5f), mWindPowerRand(0.0f) {}

        float mWindPower;      // +0x00, debug label "wind_power"
        float mWindVec;        // +0x04, debug label "wind_vec"
        float mDegreeMin;      // +0x08, debug label "degree_min"
        float mDegreeMax;      // +0x0C, debug label "degree_max"
        float mMiddleBottom;   // +0x10, debug label "middle/bottom (%)"
        float mNodeTimeLag;    // +0x14, debug label "node_time_lag"
        float mTimeSpeed;      // +0x18, debug label "time_speed"
        float mTwistPower;     // +0x1C, debug label "twist_power"
        float mWindPowerRand;  // +0x20, debug label "wind_power_rand"
    };

    SwingObject(atn::Task* parent, int id, int no);  // inlined in SetTask
    SwingObject(atn::Task* parent, const gs::GimmickPoint* point);  // inlined in SetTask
    virtual ~SwingObject();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot13(atn::Scene* scene);
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot25(atn::MindowsFolder* folder);

    static SwingObject* SetTask(atn::Task* parent, int id, int no);  // 0x803FE390
    static SwingObject* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x803FE570

private:
    atn::ModelBase mModel;     // +0xF4
    int mUnk308;               // +0x308
    int mUnk30C;               // +0x30C
    int mUnk310;               // +0x310
    Swing mSwings[2];          // +0x314
    Swing* mUnk35C;            // +0x35C, points to an element of mSwings
    int mUnk360;               // +0x360
    int mUnk364;               // +0x364
    int mUnk368;               // +0x368
    float mUnk36C;             // +0x36C, 45
    float mUnk370;             // +0x370
    float mUnk374;             // +0x374
    float mUnk378;             // +0x378
    float mUnk37C;             // +0x37C
    float mUnk380;             // +0x380
    float mUnk384;             // +0x384
    int mAxis1;                // +0x388, debug label "axis1", 2
    int mAxis2;                // +0x38C, debug label "axis2", 1
    float mUnk390;             // +0x390
    bool mUnk394;              // +0x394
    atn::EfpFile mUnk398;      // +0x398
    unsigned char mUnk3A4[4];  // +0x3A4, unknown
};

}  // namespace gmk

#endif  // GMK_SWINGOBJECT_H
