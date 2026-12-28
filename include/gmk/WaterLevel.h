#pragma once
#ifndef GMK_WATERLEVEL_H
#define GMK_WATERLEVEL_H

#include "GimmickCommon.h"
#include "atn/ColliBox.h"
#include "atn/EfpFile.h"

namespace gmk {

// sizeof 0x890 (allocation in 0x8042E36C). Vtable 0x8078EAD8.
class WaterLevel : public GimmickCommon {
public:
    WaterLevel(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no),
          mModel(8, 0x20),
          mUnk848(0.0f),
          mUnk84C(0.0f),
          mUnk850(0.0f),
          mUnk854(0.0f),
          mUnk858(0.0f),
          mUnk85C(0.0f),
          mUnk860(0.0f, 0.0f, 0.0f),
          mUnk878(0),
          mUnk87C(-1) {
        mState = 0;
    }
    virtual ~WaterLevel();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static WaterLevel* SetTask(atn::Task* parent, int id, int no);  // 0x8042E36C

private:
    // Inlined in LoopExecute, which the order of the stack shows. The name is descriptive.
    void UpdateColli() {
        const atn::Matrix3x4* mtx = mModel.GetNodeMatrix(mUnk87C);
        atn::Vector3 pos;
        pos = mUnk4C4;
        if (mtx != 0) {
            pos = mtx->GetTranslation();
        }
        pos.x += mUnk848;
        pos.y += mUnk84C;
        pos.z += mUnk850;
        mColli.fn_800575BC(pos, mRotation, mUnk860);
        mColli.SetFlags(1);
    }

    atn::Model mModel;     // +0xF4
    atn::Vector3 mUnk4C4;  // +0x4C4
    atn::ColliBox mColli;  // +0x4D0
    float mUnk848;         // +0x848
    float mUnk84C;         // +0x84C
    float mUnk850;         // +0x850
    float mUnk854;         // +0x854
    float mUnk858;         // +0x858
    float mUnk85C;         // +0x85C
    atn::Vector3 mUnk860;  // +0x860
    atn::EfpFile mEfp;     // +0x86C
    int mUnk878;           // +0x878
    int mUnk87C;           // +0x87C, node number, -1
    atn::Vector3 mUnk880;  // +0x880
    float mUnk88C;         // +0x88C
};

}  // namespace gmk

#endif  // GMK_WATERLEVEL_H
