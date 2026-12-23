#pragma once
#ifndef TEAMAIMANAGER_H
#define TEAMAIMANAGER_H

#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"

class CharaTask;

// Owner of the teams that enemies and allies act in. sizeof 0x98, created by 0x805B3518 with the constructor
// inlined, primary vtable 0x80797790.
class TeamAIManager : public atn::Task {
public:
    // Record of the scene file, only the members with an access are listed.
    struct Unk218 {
        int mUnk00;                  // +0x00
        int mUnk04;                  // +0x04, compared by 0x805B38B8
        unsigned char mUnk08[0x84];  // +0x08, unknown
        CharaTask* mUnk8C;           // +0x8C, its leader (0x80103600)
    };

    // One team, sizeof 0x37C, constructor 0x805B37FC. Its class name is unknown.
    struct Team {
        Team();

        Team** mUnk00;                // +0x000: list that it is linked into (0x805B3658)
        int mUnk04;                   // +0x004
        Team* mPrev;                  // +0x008
        Team* mNext;                  // +0x00C
        unsigned char mUnk010[0x200]; // +0x010
        int mUnk210;                  // +0x210: 0
        int mUnk214;                  // +0x214: 31
        const Unk218* mUnk218;        // +0x218: 0
        unsigned char mUnk21C[0x20];  // +0x21C
        unsigned char mUnk23C;        // +0x23C: 0
        unsigned char mSide;          // +0x23D: 0xFF, 2 or 3 after 0x805AE270
        unsigned char mUnk23E;        // +0x23E: 0
        unsigned char mUnk23F;        // +0x23F: 0
        unsigned char mUnk240;        // +0x240: 0
        unsigned char mUnk241;        // +0x241: 0
        unsigned char mUnk242;        // +0x242
        unsigned char mUnk243;        // +0x243: 0
        unsigned char mUnk244;        // +0x244: 0
        unsigned char mUnk245;        // +0x245: 2
        int mUnk248;                  // +0x248: 0
        unsigned char mUnk24C;        // +0x24C: 0, number of the members
        CharaTask* mUnk250[72];       // +0x250: members (0x803A48A8)
        int mUnk370;                  // +0x370: 0
        int mUnk374;                  // +0x374: 31
        int mUnk378;                  // +0x378
    };

    static TeamAIManager* SetTask(atn::Task* parent);  // 0x805B3518, creates the instance when needed

    explicit TeamAIManager(atn::Task* parent);
    virtual ~TeamAIManager();    // slot 0, 0x805B342C
    virtual bool Query();        // slot 1, 0x805B3424
    virtual void LoopExecute();  // slot 2, 0x805B3860
    virtual void Draw();         // slot 3, 0x805B41A8

    static TeamAIManager* instance_;  // 0x8087FA00

private:
    static int mUnk8087FA04;  // cleared by the constructor

    atn::SimpleArray<Team> mTeams;  // +0x48
    Team* mUnk50;                   // +0x50: head of the list of the teams, one element without a team
    Team* mFirst;                   // +0x54: first team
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
