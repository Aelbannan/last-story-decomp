#pragma once
#ifndef GMK_BRAZIER_H
#define GMK_BRAZIER_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"
#include "atn/SoundHandle.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x970 (allocation in 0x80406754). Vtable 0x8078D328.
class Brazier : public GimmickCommon {
public:
    Brazier(atn::Task* parent, int id, int no);  // 0x804068B8
    virtual ~Brazier();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int Slot15(GimmickDamageParam* param);
    virtual bool Slot22();

    static Brazier* SetTask(atn::Task* parent, int id, int no);  // 0x80406754
    static Brazier* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x804067D8

private:
    bool CheckCrush();  // inlined in LoopExecute, descriptive name
    void fn_80407D24();
    bool fn_80407E8C();

    atn::Model mModel;               // +0xF4
    atn::Model mUnk4C4;              // +0x4C4
    atn::ColliObject mColli;         // +0x894
    atn::EfpFile mUnk91C;            // +0x91C
    atn::EfpFile mUnk928;            // +0x928
    atn::EfpFile mUnk934;            // +0x934
    atn::SoundHandle mUnk940;        // +0x940
    atn::Vector3 mUnk944;            // +0x944
    float mUnk950;                   // +0x950
    float mUnk954;                   // +0x954
    int mUnk958;                     // +0x958
    int mUnk95C;                     // +0x95C
    int mUnk960;                     // +0x960
    const gs::GimmickPoint* mPoint;  // +0x964, only set by the SetTask that takes a point
    int mUnk968;                     // +0x968
    unsigned char mUnk96C[4];        // +0x96C, unknown
};

}  // namespace gmk

#endif  // GMK_BRAZIER_H
