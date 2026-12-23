#pragma once
#ifndef GMK_ONOFF_H
#define GMK_ONOFF_H

#include "GimmickCommon.h"
#include "atn/ColliBox.h"
#include "atn/ColliObject.h"
#include "atn/ColliSphere.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/Matrix3x4.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x9B8 (allocation in 0x803F744C). Vtable 0x8078CD60.
class OnOff : public GimmickCommon {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk968;

    OnOff(atn::Task* parent, int id, int no);  // 0x803F75B8
    virtual ~OnOff();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual void Slot13(atn::Scene* scene);
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg);
    virtual void Slot17(atn::Task* chara);

    static OnOff* SetTask(atn::Task* parent, int id, int no);  // 0x803F744C
    static OnOff* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x803F74D0

private:
    atn::Model mModel;               // +0xF4
    int mUnk4C4;                     // +0x4C4
    atn::ColliObject mUnk4C8;        // +0x4C8
    int mUnk550;                     // +0x550
    atn::ColliBox mUnk554;           // +0x554
    int mUnk8CC;                     // +0x8CC
    atn::ColliSphere mUnk8D0;        // +0x8D0
    int mUnk91C;                     // +0x91C
    atn::EffFile mUnk920;            // +0x920
    atn::EfpFile mUnk92C;            // +0x92C
    atn::Matrix3x4 mUnk938;          // +0x938
    Unk968* mUnk968;                 // +0x968, returned by 0x8049D68C, a part of the map
    int mUnk96C;                     // +0x96C
    int mUnk970;                     // +0x970, motion number
    atn::Vector3 mUnk974;            // +0x974
    float mUnk980;                   // +0x980
    float mUnk984;                   // +0x984
    float mUnk988;                   // +0x988
    atn::Vector3 mUnk98C;            // +0x98C
    float mUnk998;                   // +0x998
    float mUnk99C;                   // +0x99C
    float mUnk9A0;                   // +0x9A0
    float mUnk9A4;                   // +0x9A4
    int mUnk9A8;                     // +0x9A8
    unsigned int mUnk9AC;            // +0x9AC
    const gs::GimmickPoint* mPoint;  // +0x9B0, only set by the SetTask that takes a point
    unsigned char mUnk9B4[4];        // +0x9B4, unknown
};

}  // namespace gmk

#endif  // GMK_ONOFF_H
