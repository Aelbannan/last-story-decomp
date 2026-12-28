#pragma once
#ifndef GMK_AUTOMATICDOOR_H
#define GMK_AUTOMATICDOOR_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"
#include "atn/Texture.h"
#include "atn/static_string.h"

namespace gmk {

// sizeof 0x6F8 (allocation in 0x803F471C). Vtable 0x8078CC30.
class AutomaticDoor : public GimmickCommon {
public:
    // Motions and effects of one kind of movement, the lines PARAM_CLOSE, PARAM_OPEN and PARAM_OPENHALF of the file.
    // sizeof 0x30. Constructor 0x803F4894, destructor 0x803F48E0. The name is descriptive.
    struct Param {
        int mUnk00[3];           // +0x00, -1
        atn::EfpFile mUnk0C[3];  // +0x0C
    };

    AutomaticDoor(atn::Task* parent, int id, int no);  // 0x803F47A0
    virtual ~AutomaticDoor();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual void Slot13(atn::Scene* scene);
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int Slot23(int kind);
    virtual void Slot26(int state);

    static AutomaticDoor* SetTask(atn::Task* parent, int id, int no);  // 0x803F471C

private:
    void fn_803F53E0();
    void ChangeMotion(int from, int to, int loop, float speed, float frame);  // 0x803F6448, name descriptive

    atn::Model mModel;                     // +0xF4
    atn::ColliObject mColli;               // +0x4C4
    atn::ColliObject mCollisionAfter;      // +0x54C
    float mUnk5D4;                         // +0x5D4
    float mUnk5D8;                         // +0x5D8
    int mUnk5DC;                           // +0x5DC
    int mUnk5E0;                           // +0x5E0
    int mUnk5E4;                           // +0x5E4
    int mUnk5E8;                           // +0x5E8
    int mKnobOffset;                       // +0x5EC
    int mUnk5F0;                           // +0x5F0
    int mUnk5F4;                           // +0x5F4, -1
    atn::Vector3 mUnk5F8;                  // +0x5F8
    float mUnk604;                         // +0x604
    int mColliImediate;                    // +0x608
    int mUnk60C;                           // +0x60C
    Param mUnk610[3];                      // +0x610
    atn::Texture mProjectEffect;  // +0x6A0, a texture
    int mUnk6D0;                           // +0x6D0
    atn::static_string<32, char> mBoundCenterNode;  // +0x6D4
    unsigned char mUnk6F4[4];              // +0x6F4, unknown
};

}  // namespace gmk

#endif  // GMK_AUTOMATICDOOR_H
