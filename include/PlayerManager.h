#pragma once
#ifndef PLAYERMANAGER_H
#define PLAYERMANAGER_H

#include "CharaManager.h"
#include "atn/MindowsScopePtr.h"

// sizeof 0x60 (allocation in 0x80549D90). Primary vtable 0x80794928, instance pointer 0x8087F8A0.
// LoopExecute and Draw are inherited from CharaManager<PlayerTask>.
// The names of the members are descriptive, unless a comment says something else.
class PlayerManager : public CharaManager<PlayerTask> {
public:
    explicit PlayerManager(atn::Task* parent);
    virtual ~PlayerManager();  // 0x80549E5C
    virtual bool Query();      // 0x80549EEC
    virtual void StartAll();   // 0x8054A004, slot 5: unpauses every player

    static PlayerManager* SetTask(atn::Task* parent);  // 0x80549D90, creates and returns instance_
    void CreatePlayer(int mapType);  // 0x80549F18, name descriptive
    void SetLeader(PlayerTask* player, int swapScriptId);  // 0x8054A0A0
    void DeleteMembers();  // 0x8054A39C, name descriptive

    PlayerTask* GetLeader() { return mHead; }  // 0x8000DCF4: SetLeader puts the leader at the top; name in LastWorld_tools.rso

    PlayerTask* fn_8000D9F0() const { return mFirstPlayer; }  // 0x8000D9F0

    PlayerTask* GetFirstPlayer() const { return mFirstPlayer; }  // inlined in 0x80370320, another function than fn_8000D9F0
    // Inlined in 0x80366E54; the name is descriptive.
    void SetMindows(int id) { FindByField50(id)->SetMindows(mMindowsFolder); }
    PlayerTask* GetPlayerByType(int no);  // 0x8054A340, name descriptive: player by number of the member, 0 if there is none

    atn::MindowsFolder* GetFolder() { return mMindowsFolder; }  // inlined at 0x803C0B48; the name is descriptive

    static PlayerManager* Order() { return instance_; }  // 0x8000D9E8, name in LastWorld_tools.rso, assigned by elimination
    static PlayerManager* instance_;  // 0x8087F8A0

private:
    PlayerTask* mFirstPlayer;            // +0x54, set to the list head when the first player is made (0x80549F18)
    atn::MindowsScopePtr mFolder;        // +0x58
    atn::MindowsFolder* mMindowsFolder;  // +0x5C, folder returned by CreateFolder("PlayerManager")
};

#endif  // PLAYERMANAGER_H
