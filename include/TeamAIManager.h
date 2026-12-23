#pragma once
#ifndef TEAMAIMANAGER_H
#define TEAMAIMANAGER_H

#include "TeamAI.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"

// Owner of the teams that enemies and allies act in. sizeof 0x98, created by 0x805B3518 with the constructor
// inlined, primary vtable 0x80797790.
class TeamAIManager : public atn::Task {
public:
    typedef TeamAI Team;  // one team

    static TeamAIManager* SetTask(atn::Task* parent);  // 0x805B3518, creates the instance when needed

    explicit TeamAIManager(atn::Task* parent);
    virtual ~TeamAIManager();    // slot 0, 0x805B342C
    virtual bool Query();        // slot 1, 0x805B3424
    virtual void LoopExecute();  // slot 2, 0x805B3860
    virtual void Draw();         // slot 3, 0x805B41A8

    bool fn_805B38A0(const TeamAI* team) const;  // 0x805B38A0: is it in the first list
    const atn::SimpleArray<TeamAI>& GetTeams() const { return mTeams; }  // inlined in 0x805B27A4, descriptive

    static TeamAIManager* instance_;  // 0x8087FA00

    // Inlined in 0x803B9804, the names are descriptive.
    unsigned int GetTeamNum() const { return mTeams.size(); }
    const Team& GetTeam(unsigned int index) const { return mTeams[index]; }

private:
    static int mUnk8087FA04;  // cleared by the constructor

    atn::SimpleArray<TeamAI> mTeams;  // +0x48
    TeamAI* mUnk50;                 // +0x50: head of the list of the teams, one element without a team
    TeamAI* mFirst;                 // +0x54: first team
    int mUnk58;                     // +0x58
    int mUnk5C;                     // +0x5C
    int mUnk60;                     // +0x60
    atn::MindowsScopePtr mMindows;  // +0x64
    int mDebugMode;                 // +0x68: menu entry "DebugMode"
    int mUnk6C;                     // +0x6C: used by Draw
    atn::LH_Binary mUnk70;          // +0x70
    atn::LH_Binary mUnk78;          // +0x78
    atn::LH_Binary mUnk80[3];       // +0x80
};

#endif  // TEAMAIMANAGER_H
