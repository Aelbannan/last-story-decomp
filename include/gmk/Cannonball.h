#pragma once
#ifndef GMK_CANNONBALL_H
#define GMK_CANNONBALL_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "atn/SoundHandle.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace atn {
class ColliBase;
}  // namespace atn

namespace gmk {

class DropItem;

// sizeof 0x528 (allocation in 0x803F9F34). Vtable 0x8078CE90.
class Cannonball : public GimmickCommon {
public:
    Cannonball(atn::Task* parent, const gs::GimmickPoint* point);  // 0x803F9FA8
    virtual ~Cannonball();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg);
    virtual void Slot17(atn::Task* chara);
    virtual bool Slot22();
    virtual void Slot26(int state);

    float fn_803FB830() const;                                                 // 0x803FB830
    void fn_803FB870(const atn::Vector3& pos, CharaTask* attacker, int arg);   // 0x803FB870
    void fn_803FBC34(const atn::Vector3& pos);                                 // 0x803FBC34

    void SetUnk520(int a) { mUnk520 = a; }  // inlined in 0x80151448, weak at 0x803FAE84, the name is descriptive

    static Cannonball* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x803F9F34

    unsigned char GetUnk520() const { return mUnk520; }  // inlined in 0x804EB938, name unknown
    int GetUnk524() const { return mUnk524; }            // inlined in 0x801A0C54, name unknown
    void SetUnk524(int a) { mUnk524 = a; }               // inlined in 0x804EB938, name unknown

private:
    atn::Model mModel;               // +0xF4
    const gs::GimmickPoint* mPoint;  // +0x4C4
    CharaTask* mUnk4C8;              // +0x4C8
    const atn::ColliBase* mUnk4CC;   // +0x4CC
    int mUnk4D0;                     // +0x4D0
    float mUnk4D4;                   // +0x4D4
    atn::Vector3 mUnk4D8;            // +0x4D8
    atn::Vector3 mUnk4E4;            // +0x4E4
    int mUnk4F0;                     // +0x4F0
    int mUnk4F4;                     // +0x4F4
    int mUnk4F8;                     // +0x4F8
    int mUnk4FC;                     // +0x4FC
    atn::EfpFile mUnk500;            // +0x500
    atn::EfpFile mUnk50C;            // +0x50C
    atn::SoundHandle mUnk518;        // +0x518
    DropItem* mDropItem;             // +0x51C, child task, 0x803FA0B4
    unsigned char mUnk520;           // +0x520, 0xFF
    int mUnk524;                     // +0x524, -1
};

}  // namespace gmk

#endif  // GMK_CANNONBALL_H
