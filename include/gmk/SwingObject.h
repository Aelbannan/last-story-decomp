#pragma once
#ifndef GMK_SWINGOBJECT_H
#define GMK_SWINGOBJECT_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/ModelBase.h"
#include "atn/ModelInstance.h"
#include "boost/scoped_array.hpp"
#include "gs/GimmickPoint.h"

namespace atn {
struct Locator;
}  // namespace atn

namespace gmk {

// sizeof 0x3A8 (allocation in 0x803FE390). Vtable 0x8078D098.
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

// Swinging object of a map that shares its model, sizeof 0x138 (allocation in 0x804985E4). The name is in the RSO,
// as the element of the atn::SimpleArray of MapPartsGimmickLoc. The members repeat those of SwingObject.
class SwingObjectInstance {
public:
    SwingObjectInstance(int id, int no, const atn::Locator* locator, int flags);  // 0x803FFD10

    int fn_803FFF40();   // 0x803FFF40: 1 once everything is loaded
    void fn_804003E0();  // 0x804003E0: moves the object
    void fn_804006E0();  // 0x804006E0: draws the model

    // Weak functions in the game, the names are descriptive.
    atn::ModelInstance* GetInstance() { return &mInstance; }                       // 0x80498F08
    void SetLightMap(const atn::Texture* texture) { mInstance.mLightMap = texture; }  // 0x80498F0C

    void SetScene(atn::Scene* scene) { mInstance.mScene = scene; }  // inlined in 0x80499D60, name descriptive

    atn::ModelInstance mInstance;                  // +0x000
    atn::LH_Binary mFile;                          // +0x088
    int mUnk90;                                    // +0x090: 0, step of 0x803FFF40
    const atn::Locator* mLocator;                  // +0x094
    boost::scoped_array<atn::Matrix3x4> mMatrices;  // +0x098: one for each node
    atn::Matrix3x4* mNodeMatrices[3];              // +0x09C: elements of mMatrices, for the nodes mNodes
    SwingObject::Swing mSwings[2];                 // +0x0A8
    SwingObject::Swing* mSwing;                    // +0x0F0: points to an element of mSwings
    int mNodes[3];                                 // +0x0F4
    float mUnk100;                                 // +0x100: 45
    float mUnk104;                                 // +0x104
    float mUnk108;                                 // +0x108: random, 1 to 5
    float mUnk10C;                                 // +0x10C
    float mUnk110;                                 // +0x110
    float mUnk114;                                 // +0x114
    float mUnk118;                                 // +0x118: random start time
    int mAxis1;                                    // +0x11C: 2
    int mAxis2;                                    // +0x120: 1
    float mUnk124;                                 // +0x124
    atn::EfpFile mEffect;                          // +0x128
    int mFlags;                                    // +0x134: 1 no swinging, 2 no effect (0x803FFF40)
};

}  // namespace gmk

#endif  // GMK_SWINGOBJECT_H
