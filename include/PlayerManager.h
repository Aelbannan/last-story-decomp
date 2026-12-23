#pragma once
#ifndef PLAYERMANAGER_H
#define PLAYERMANAGER_H

#include "CharaManager.h"
#include "atn/MindowsScopePtr.h"

// sizeof 0x60 (allocation in 0x80549D90). Primary vtable 0x80794928, instance pointer 0x8087F8A0.
// LoopExecute and Draw are inherited from CharaManager<PlayerTask>.
class PlayerManager : public CharaManager<PlayerTask> {
public:
    explicit PlayerManager(atn::Task* parent);
    virtual ~PlayerManager();  // 0x80549E5C
    virtual bool Query();      // 0x80549EEC
    virtual void VFunc05();    // 0x8054A004, slot 5: unpauses every player

    static PlayerManager* SetTask(atn::Task* parent);  // 0x80549D90, creates and returns instance_
    void SetLeader(PlayerTask* player, int arg1);  // 0x8054A0A0

    PlayerTask* fn_8000D9F0() const;  // 0x8000D9F0: returns mUnk54

    PlayerTask* fn_8054A340(int no);  // player by number of the member, 0 if there is none

    static PlayerManager* GetInstance() { return instance_; }  // 0x801A03E0, name descriptive
    static PlayerManager* instance_;  // 0x8087F8A0

private:
    PlayerTask* mUnk54;              // +0x54, set to the list head when the first player is made (0x80549F18)
    atn::MindowsScopePtr mFolder;    // +0x58
    atn::MindowsFolder* mUnk5C;      // +0x5C, folder returned by CreateFolder("PlayerManager")
};

// Returns PlayerManager::instance_. The name is unknown.
extern "C" PlayerManager* fn_8000D9E8();

#endif  // PLAYERMANAGER_H
