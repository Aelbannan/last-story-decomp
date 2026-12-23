#pragma once
#ifndef EM205OGRE_H
#define EM205OGRE_H

#include "SpecialEnemyBase.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1518 (operator new before 0x805A5814). Constructor 0x802B77AC, destructor 0x802BA898, vtable 0x807863B4.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em205Ogre : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14F8;

    Em205Ogre(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em205Ogre();                                 // slot 0  0x802BA898
    virtual bool Query();                                 // slot 1  0x802B7970
    virtual void LoopExecute();                           // slot 2  0x802B7CE0
    virtual void Draw();                                  // slot 3  0x802B7DE8
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x802B9BC8
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802B7E60
    virtual void InitDamageSphere();                      // slot 18 0x802B9DB4
    virtual void UpdateDamageSphere();                    // slot 19 0x802BA5E0
    virtual void StartGuarded(int a);                     // slot 29 0x802B7F04
    virtual bool GetWallSlashTarget(atn::Vector3& target) const;  // slot 42 0x802BA64C
    virtual boost::function<void(), std::allocator<void> > GetSpecialWallSlashFunc(CharaTask* chara);  // slot 43 0x802BA67C
    virtual void vfunc61();                               // slot 61 0x802B7F4C
    virtual void SetActionMode(int mode);                 // slot 62 0x802B7F94
    virtual void vfunc63();                               // slot 63 0x802B8398
    virtual void vfunc64();                               // slot 64 0x802B8AA4
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x802B7DEC

    CharaTask* mUnk14D4;            // +0x14D4, 0x802B8048
    atn::Vector3 mUnk14D8;          // +0x14D8, 0x802B80F4
    float mUnk14E4;                 // +0x14E4, 0x802B7818
    int mUnk14E8;                   // +0x14E8, 0x802B781C
    int mUnk14EC;                   // +0x14EC, 0x802B7820
    int mUnk14F0;                   // +0x14F0, 0x802B7824
    int mUnk14F4;                   // +0x14F4, 0x802B7828
    Unk14F8* mUnk14F8;              // +0x14F8, 0x802B782C
    int mUnk14FC;                   // +0x14FC, 0x802B7830
    int mUnk1500;                   // +0x1500, 0x802B7834
    int mUnk1504;                   // +0x1504, 0x802B7838
    atn::MindowsScopePtr mUnk1508;  // +0x1508, destroyed at 0x802BA8F0
    int mUnk150C;                   // +0x150C, 0x802B7840, possibly the folder returned by CreateFolder
    int mUnk1510;                   // +0x1510, 0x802B7DF0
    int mUnk1514;                   // +0x1514, 0x802B7844
};

#endif  // EM205OGRE_H
