#pragma once
#ifndef GMK_FLYOBJMANAGER_H
#define GMK_FLYOBJMANAGER_H

#include "GimmickCommon.h"
#include "atn/ColliSphere.h"
#include "atn/SimpleArray.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x620 (allocation in 0x80427EB4). Vtable 0x8078E508.
class FlyObjManager : public GimmickCommon {
public:
    // sizeof 0x450. Constructor 0x80427730, destructor 0x80427804.
    struct Unit {
        Unit();
        ~Unit();

        // Inline/helper methods; names are descriptive.
        void Reset(const atn::Vector3& pos, const atn::Vector3& vel) {
            mUnk448 = 1;
            mUnk424 = pos;
            mUnk43C = vel;
            mColli.ClearFlags(1);
            mColli.SetFlags(8);
            mColli.SetOwner(mUnk00);
        }
        void Start();
        bool IsLoading() { return mModel.IsLoading() != 0; }
        atn::Vector3 GetPosition() const { return mUnk424; }
        void fn_80427870();  // 0x80427870

        atn::Task* mUnk00;        // +0x00
        atn::ColliSphere mColli;  // +0x04
        float mUnk50;             // +0x50
        atn::Model mModel;        // +0x54
        atn::Vector3 mUnk424;     // +0x424
        atn::Vector3 mUnk430;     // +0x430
        atn::Vector3 mUnk43C;     // +0x43C
        int mUnk448;              // +0x448, 1
        int mUnk44C;              // +0x44C
    };

    FlyObjManager(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80427F28
    virtual ~FlyObjManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot6();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int Slot15(GimmickDamageParam* param);

    static FlyObjManager* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80427EB4

private:
    char mModelName[256];            // +0xF4
    char mUnk1F4[2][256];            // +0x1F4
    char mUnk3F4[2][256];            // +0x3F4
    atn::SimpleArray<Unit> mUnits;   // +0x5F4
    int mUnk5FC;                     // +0x5FC
    float mColliRadius;              // +0x600
    float mUnk604;                   // +0x604
    atn::Vector3 mUnk608;            // +0x608
    const gs::GimmickPoint* mPoint;  // +0x614
    int mUnk618;                     // +0x618
    int mUnk61C;                     // +0x61C
};

}  // namespace gmk

#endif  // GMK_FLYOBJMANAGER_H
