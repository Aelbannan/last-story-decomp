#pragma once
#ifndef GMK_SAVEPOINT_H
#define GMK_SAVEPOINT_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "atn/ModelBase.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x348 (allocation in 0x80435CE4). Vtable 0x8078EED8.
class SavePoint : public GimmickCommon {
public:
    SavePoint(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no),
          mModel(9),
          mUnk32C(1),
          mUnk330(30.0f),
          mUnk334(0.0f),
          mPoint(0),
          mUnk33C(1),
          mUnk340(0) {
        mState = 0;
        mUnkE8 = 6;
        mUnkEC = 15;
    }
    virtual ~SavePoint();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg);
    virtual void Slot17(CharaTask* chara);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static SavePoint* SetTask(atn::Task* parent, int id, int no);  // 0x80435CE4
    static SavePoint* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80435DEC

private:
    void PlayEffect(const atn::EfpFile& efp);  // inlined in ScriptTrigger, descriptive name

    atn::ModelBase mModel;           // +0xF4
    atn::EfpFile mEfp[3];            // +0x308
    int mUnk32C;                     // +0x32C
    float mUnk330;                   // +0x330
    float mUnk334;                   // +0x334
    const gs::GimmickPoint* mPoint;  // +0x338, only set by the SetTask that takes a point
    int mUnk33C;                     // +0x33C
    int mUnk340;                     // +0x340
    unsigned char mUnk344[4];        // +0x344, unknown
};

}  // namespace gmk

#endif  // GMK_SAVEPOINT_H
