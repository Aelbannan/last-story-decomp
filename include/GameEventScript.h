#pragma once
#ifndef GAMEEVENTSCRIPT_H
#define GAMEEVENTSCRIPT_H

#include <stdlib.h>

#include "GameScene.h"
#include "atn/ErrorMessage.h"
#include "GameTask.h"
#include "PlayerManager.h"
#include "atn/ColliBox.h"
#include "atn/Crc.h"
#include "atn/LH_Binary.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "gs/EventScript.h"
#include "std/basic_string.h"
#include "std/map.h"
#include "std/vector.h"

class CharaTask;

// sizeof 0x390. Creator 0x80393610, constructor 0x803936A4, destructor 0x80394320, vtable 0x8078B128.
// The names of the nested types except ExecResult and the function types are in LastWorld_tools.rso; which record they
// belong to is inferred. The commands are described in GameEventScript.cpp.
class GameEventScript : public atn::Task {
public:
    // Head of a loaded script file.
    struct IdAddress {
        int mId;       // +0x00
        int mAddress;  // +0x04, position in the file
    };
    struct ScriptFile {
        int mUnk00;                // +0x00
        int mCount;                // +0x04
        int mUnk08;                // +0x08
        IdAddress mIdAddresses[1];  // +0x0C, mCount elements
    };

    // Active page of an event area or of a character, sizeof 0xC, constructor 0x80395794.
    struct EventPageInfo {
        enum {
            FLAG_ENTERED = 1,
            FLAG_UNK2 = 2,
            FLAG_LEFT = 4,
            FLAG_INSIDE = 8,
            FLAG_NO_PAGE = 0x10,  // none of its pages is for the chapter, it is not updated
            FLAG_KEY = 0x20  // the key of the action would start it (0x8039AEB8)
        };

        EventPageInfo() : mPage(-1), mFlags(0), mLength(-1.0f) {}

        int mPage;            // +0x00, index in the list of pages, -1 for none
        unsigned int mFlags;  // +0x04
        float mLength;        // +0x08
    };

    // Character that the script moves to a point, sizeof 0x14.
    struct PointMoveInfo {
        CharaTask* mChara;               // +0x00
        gs::EventScript* mPage;    // +0x04
        const gs::ScriptCommand* mNext;  // +0x08, where the script goes on when the character has arrived
        int mTrigger;                    // +0x0C, value for mTriggerType
        int mId;                         // +0x10, value for mTriggerId
    };

    // State of the pages for the log, sizeof 0x18, constructor 0x803AB948.
    struct EventScriptState {
        EventScriptState() : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(-1), mUnk14(-1) {}

        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
        int mUnk08;  // +0x08
        int mUnk0C;  // +0x0C
        int mUnk10;  // +0x10
        int mUnk14;  // +0x14
    };

    // What the scripts have done with the map parts of a name, sizeof 0x08. The names are descriptive.
    struct MapPartsState {
        enum {
            FLAG_VALUE0 = 1,  // last value for the action 0
            FLAG_SET0 = 2,
            FLAG_VALUE1 = 4,  // last value for the action 1
            FLAG_SET1 = 8
        };

        unsigned int mName;   // +0x00, checksum of the name, 0 if the entry is free
        unsigned int mFlags;  // +0x04
    };

    // Where a command stores how the script goes on. The type name is descriptive.
    struct ExecResult {
        const gs::ScriptCommand* mNext;  // +0x00, 0 at the end of the page
        int mWait;                       // +0x04, the script goes on in the next frame
    };
    typedef void (GameEventScript::*ExecFunc)(ExecResult& result, const gs::ScriptCommand* command);

    GameEventScript(GameScene* scene, const char* name, int mapType, int arg3);
    virtual ~GameEventScript();  // slot 0, 0x80394320
    virtual bool Query();        // slot 1, 0x80394BA4
    virtual void LoopExecute();  // slot 2, 0x80398704
    virtual void Draw();         // slot 3, 0x8039BC6C

    static GameEventScript* SetTask(GameScene* scene, const char* name, int mapType, int arg3);  // 0x80393610

    void fn_80394C68();              // makes the lists for the areas and the characters of the scene
    void fn_80395848(int init);      // updates the pages of all areas and characters
    bool fn_80398530(const gs::EventScript* page) const;  // is the page for the current chapter
    void fn_80399148();              // starts the pages of the boxes
    void fn_80399734();              // starts the pages of the spheres
    void fn_8039AB10();              // looks for the box whose page the key of the action would start
    void fn_8039AF50();              // looks for the sphere
    void fn_8039B2BC();              // shows the marks of the boxes
    void fn_8039B7B0();              // shows the marks of the spheres
    void fn_8039BDB4(int index, const ScriptFile* file, unsigned int size);  // adds the addresses of a file to mAddresses
    bool fn_8039BF04(int type, int index, int op, int valueType, int value);  // changes a flag
    bool fn_8039C7F0(int type, int index, int op, int valueType, int value);  // tests a flag
    gs::EventScript* fn_8039CC24(int id);                                       // page with this number, 0 if none
    const gs::ScriptCommand* fn_8039CCB4(const gs::ScriptCommand* command) const;  // the command behind it
    bool fn_8039CCD0(const gs::ScriptCommand* command);  // is it a message again
    // Runs the page from a command; false if it goes on in the next frame.
    bool fn_8039CF8C(gs::EventScript* page, const gs::ScriptCommand* command);

    // Commands: what they do when they are reached, and in every frame while they wait.
    void fn_8039D178(ExecResult& result, const gs::ScriptCommand* command);  // 0
    void fn_8039D1E8(ExecResult& result, const gs::ScriptCommand* command);  // 1
    void fn_8039D274(ExecResult& result, const gs::ScriptCommand* command);  // 1, wait
    void fn_8039D3E0(ExecResult& result, const gs::ScriptCommand* command);  // 2
    void fn_8039D4C4(ExecResult& result, const gs::ScriptCommand* command);  // 3
    void fn_8039D930(ExecResult& result, const gs::ScriptCommand* command);  // 4
    void fn_8039D99C(ExecResult& result, const gs::ScriptCommand* command);  // 4, wait
    void fn_8039D9B0(ExecResult& result, const gs::ScriptCommand* command);  // 5
    void fn_8039DA00(ExecResult& result, const gs::ScriptCommand* command);  // 5, wait
    void fn_8039DA10(ExecResult& result, const gs::ScriptCommand* command);  // 6
    void fn_8039DA38(ExecResult& result, const gs::ScriptCommand* command);  // 7
    void fn_8039DB2C(ExecResult& result, const gs::ScriptCommand* command);  // 7, wait
    void fn_8039E280(ExecResult& result, const gs::ScriptCommand* command);  // 8
    void fn_8039E328(ExecResult& result, const gs::ScriptCommand* command);  // 8, wait
    void fn_8039E80C(ExecResult& result, const gs::ScriptCommand* command);  // 9
    void fn_8039E834(ExecResult& result, const gs::ScriptCommand* command);  // 10
    void fn_8039E8A8(ExecResult& result, const gs::ScriptCommand* command);  // 11
    void fn_8039E9C4(ExecResult& result, const gs::ScriptCommand* command);  // 12
    void fn_8039E9D4(ExecResult& result, const gs::ScriptCommand* command);  // 13
    void fn_8039EA50(ExecResult& result, const gs::ScriptCommand* command);  // 14
    void fn_8039EACC(ExecResult& result, const gs::ScriptCommand* command);  // 15
    void fn_8039EBB8(ExecResult& result, const gs::ScriptCommand* command);  // 15, wait
    void fn_8039F08C(ExecResult& result, const gs::ScriptCommand* command);  // 16
    void fn_8039F600(ExecResult& result, const gs::ScriptCommand* command);  // 17
    void fn_8039F7D8(ExecResult& result, const gs::ScriptCommand* command);  // 18
    void fn_8039F878(ExecResult& result, const gs::ScriptCommand* command);  // 19
    void fn_803A0040(ExecResult& result, const gs::ScriptCommand* command);  // 20
    void fn_803A02C8(ExecResult& result, const gs::ScriptCommand* command);  // 21
    void fn_803A03A0(ExecResult& result, const gs::ScriptCommand* command);  // 22
    void fn_803A03C8(ExecResult& result, const gs::ScriptCommand* command);  // 23
    void fn_803A04C0(ExecResult& result, const gs::ScriptCommand* command);  // 24
    void fn_803A0520(ExecResult& result, const gs::ScriptCommand* command);  // 25
    void fn_803A064C(ExecResult& result, const gs::ScriptCommand* command);  // 26
    void fn_803A08D4(ExecResult& result, const gs::ScriptCommand* command);  // 27
    void fn_803A0AB8(ExecResult& result, const gs::ScriptCommand* command);  // 28
    void fn_803A0B1C(ExecResult& result, const gs::ScriptCommand* command);  // 29
    void fn_803A0B80(ExecResult& result, const gs::ScriptCommand* command);  // 30
    void fn_803A0BE4(ExecResult& result, const gs::ScriptCommand* command);  // 31
    void fn_803A0C48(ExecResult& result, const gs::ScriptCommand* command);  // 32
    void fn_803A0CAC(ExecResult& result, const gs::ScriptCommand* command);  // 33
    void fn_803A0D10(ExecResult& result, const gs::ScriptCommand* command);  // 34
    void fn_803A0D74(ExecResult& result, const gs::ScriptCommand* command);  // 35
    void fn_803A0F4C(ExecResult& result, const gs::ScriptCommand* command);  // 36
    void fn_803A1B20(ExecResult& result, const gs::ScriptCommand* command);  // 37
    void fn_803A1DB0(ExecResult& result, const gs::ScriptCommand* command);  // 37, wait
    void fn_803A2154(ExecResult& result, const gs::ScriptCommand* command);  // 38
    void fn_803A2210(ExecResult& result, const gs::ScriptCommand* command);  // 39
    void fn_803A2378(ExecResult& result, const gs::ScriptCommand* command);  // 39, wait
    void fn_803A24A4(ExecResult& result, const gs::ScriptCommand* command);  // 40
    void fn_803A2600(ExecResult& result, const gs::ScriptCommand* command);  // 40, wait
    void fn_803A26F4(ExecResult& result, const gs::ScriptCommand* command);  // 41
    void fn_803A2E20(ExecResult& result, const gs::ScriptCommand* command);  // 41, wait
    void fn_803A330C(ExecResult& result, const gs::ScriptCommand* command);  // 42
    void fn_803A3444(ExecResult& result, const gs::ScriptCommand* command);  // 43
    void fn_803A362C(ExecResult& result, const gs::ScriptCommand* command);  // 43, wait
    void fn_803A3654(ExecResult& result, const gs::ScriptCommand* command);  // 44
    void fn_803A36D8(ExecResult& result, const gs::ScriptCommand* command);  // 44, wait
    void fn_803A372C(ExecResult& result, const gs::ScriptCommand* command);  // 45
    void fn_803A39F8(ExecResult& result, const gs::ScriptCommand* command);  // 46
    void fn_803A3AB4(ExecResult& result, const gs::ScriptCommand* command);  // 46, wait
    void fn_803A3BF4(ExecResult& result, const gs::ScriptCommand* command);  // 47
    void fn_803A3CA8(ExecResult& result, const gs::ScriptCommand* command);  // 48
    void fn_803A3D20(ExecResult& result, const gs::ScriptCommand* command);  // 49
    void fn_803A3FFC(ExecResult& result, const gs::ScriptCommand* command);  // 50
    void fn_803A4400(ExecResult& result, const gs::ScriptCommand* command);  // 51
    void fn_803A4474(ExecResult& result, const gs::ScriptCommand* command);  // 52
    void fn_803A450C(ExecResult& result, const gs::ScriptCommand* command);  // 53
    void fn_803A4568(ExecResult& result, const gs::ScriptCommand* command);  // 54
    void fn_803A47A4(ExecResult& result, const gs::ScriptCommand* command);  // 55
    void fn_803A48A8(ExecResult& result, const gs::ScriptCommand* command);  // 56
    void fn_803A49F4(ExecResult& result, const gs::ScriptCommand* command);  // 56, wait
    void fn_803A4A7C(ExecResult& result, const gs::ScriptCommand* command);  // 57
    void fn_803A5118(ExecResult& result, const gs::ScriptCommand* command);  // 58
    void fn_803A5384(ExecResult& result, const gs::ScriptCommand* command);  // 59
    void fn_803A54C0(ExecResult& result, const gs::ScriptCommand* command);  // 60
    void fn_803A5650(ExecResult& result, const gs::ScriptCommand* command);  // 61
    void fn_803A5804(ExecResult& result, const gs::ScriptCommand* command);  // 62
    void fn_803A59D4(ExecResult& result, const gs::ScriptCommand* command);  // 62, wait
    void fn_803A5A10(ExecResult& result, const gs::ScriptCommand* command);  // 63
    void fn_803A5A8C(ExecResult& result, const gs::ScriptCommand* command);  // 64
    void fn_803A5CDC(ExecResult& result, const gs::ScriptCommand* command);  // 65
    void fn_803A5F14(ExecResult& result, const gs::ScriptCommand* command);  // 66
    void fn_803A5F88(ExecResult& result, const gs::ScriptCommand* command);  // 67
    void fn_803A5FF8(ExecResult& result, const gs::ScriptCommand* command);  // 68
    void fn_803A61CC(ExecResult& result, const gs::ScriptCommand* command);  // 69
    void fn_803A61F4(ExecResult& result, const gs::ScriptCommand* command);  // 70
    void fn_803A6230(ExecResult& result, const gs::ScriptCommand* command);  // 71
    void fn_803A6324(ExecResult& result, const gs::ScriptCommand* command);  // 72
    void fn_803A6410(ExecResult& result, const gs::ScriptCommand* command);  // 73
    void fn_803A66B0(ExecResult& result, const gs::ScriptCommand* command);  // 74
    void fn_803A6744(ExecResult& result, const gs::ScriptCommand* command);  // 75
    void fn_803A68B8(ExecResult& result, const gs::ScriptCommand* command);  // 76
    void fn_803A6B9C(ExecResult& result, const gs::ScriptCommand* command);  // 77
    void fn_803A6CDC(ExecResult& result, const gs::ScriptCommand* command);  // 78
    void fn_803A6E24(ExecResult& result, const gs::ScriptCommand* command);  // 79
    void fn_803A6F68(ExecResult& result, const gs::ScriptCommand* command);  // 80
    void fn_803A6F90(ExecResult& result, const gs::ScriptCommand* command);  // 81
    void fn_803A7124(ExecResult& result, const gs::ScriptCommand* command);  // 82
    void fn_803A7954(ExecResult& result, const gs::ScriptCommand* command);  // 83
    void fn_803A7BB0(ExecResult& result, const gs::ScriptCommand* command);  // 84
    void fn_803A7C28(ExecResult& result, const gs::ScriptCommand* command);  // 85
    void fn_803A7CC0(ExecResult& result, const gs::ScriptCommand* command);  // 86
    void fn_803A7D94(ExecResult& result, const gs::ScriptCommand* command);  // 86, wait
    void fn_803A7EB8(ExecResult& result, const gs::ScriptCommand* command);  // 87
    void fn_803A7FBC(ExecResult& result, const gs::ScriptCommand* command);  // 88
    void fn_803A81F8(ExecResult& result, const gs::ScriptCommand* command);  // 89
    void fn_803A8284(ExecResult& result, const gs::ScriptCommand* command);  // 90
    void fn_803A83FC(ExecResult& result, const gs::ScriptCommand* command);  // 91
    void fn_803A8464(ExecResult& result, const gs::ScriptCommand* command);  // 92
    void fn_803A8470(ExecResult& result, const gs::ScriptCommand* command);  // 92, wait
    void fn_803A90E8(ExecResult& result, const gs::ScriptCommand* command);  // 93
    void fn_803A9138(ExecResult& result, const gs::ScriptCommand* command);  // 94
    void fn_803A914C(ExecResult& result, const gs::ScriptCommand* command);  // 94, wait
    void fn_803A9558(ExecResult& result, const gs::ScriptCommand* command);  // 95
    void fn_803A956C(ExecResult& result, const gs::ScriptCommand* command);  // 95, wait
    void fn_803A98C4(ExecResult& result, const gs::ScriptCommand* command);  // 96
    void fn_803A98EC(ExecResult& result, const gs::ScriptCommand* command);  // 96, wait
    void fn_803A9C40(ExecResult& result, const gs::ScriptCommand* command);  // 97
    void fn_803A9DBC(ExecResult& result, const gs::ScriptCommand* command);  // 97, wait
    void fn_803AA5E4(ExecResult& result, const gs::ScriptCommand* command);  // 98
    void fn_803AA82C(ExecResult& result, const gs::ScriptCommand* command);  // 99
    void fn_803AA954(ExecResult& result, const gs::ScriptCommand* command);  // 100
    void fn_803AAA74(ExecResult& result, const gs::ScriptCommand* command);  // 101
    void fn_803AAAE4(ExecResult& result, const gs::ScriptCommand* command);  // 102
    void fn_803AAC60(ExecResult& result, const gs::ScriptCommand* command);  // 103
    void fn_803AAD58(ExecResult& result, const gs::ScriptCommand* command);  // 104
    void fn_803AADCC(ExecResult& result, const gs::ScriptCommand* command);  // 105
    void fn_803AAF74(ExecResult& result, const gs::ScriptCommand* command);  // 106
    void fn_803AB06C(ExecResult& result, const gs::ScriptCommand* command);  // 107
    void fn_803AB144(ExecResult& result, const gs::ScriptCommand* command);  // 108
    void fn_803AB1B0(ExecResult& result, const gs::ScriptCommand* command);  // 108, wait
    void fn_803AB1F4(ExecResult& result, const gs::ScriptCommand* command);  // 109
    void fn_803AB26C(ExecResult& result, const gs::ScriptCommand* command);  // 109, wait
    void fn_803AB328(ExecResult& result, const gs::ScriptCommand* command);  // 110
    void fn_803AB368(ExecResult& result, const gs::ScriptCommand* command);  // 110, wait

    void fn_8039F9A4(CharaTask* chara, const gs::ScriptCommand* command);  // information about a character
    void fn_8039FBFC(CharaTask* chara, const gs::ScriptCommand* command);  // changes it
    void fn_803AB37C(const CharaTask* chara);  // removes it from mPointMoves
    void fn_803AB428(const atn::SimpleArray<EventScriptState>& states);  // writes the changed pages to the log
    void fn_803AB96C(int isGlobal, int index, int oldValue, int newValue);  // writes a flag set from outside to the log
    bool fn_803ABFD4(const CharaTask* chara);  // removes it from mPointMoves, false if it is not there
    // Numbers of places and characters near the player that the camera can look at.
    int fn_803AC088();
    int fn_803AC230();
    // Does the camera point at the character. The line it looks along is stored if the pointer is not null.
    bool fn_803AC3D8(const CharaTask* chara, atn::ColliSegment* line, int checkTime, float length);
    bool fn_803AC708();                        // does the camera point at a sphere with a hidden page
    bool fn_803AC978(const CharaTask* chara);  // has the character a page that the camera can start
    void fn_803ACD08();              // stops the event
    // Does the sphere touch the box or the event sphere with this index; with linked also those that belong to it.
    bool fn_803ACE18(int index, const atn::Sphere& sphere, int linked);
    bool fn_803ACF88(int index, const atn::Sphere& sphere, int linked);
    bool fn_803ACD50(int id);        // has the page a condition of the type -2
    CharaTask* fn_803AD05C(int type, int id);  // the character that a command names

    void fn_803957F0(int id);  // clears FLAG_UNK2 of the character with this id
    // Are the conditions of the page true, or only those for global flags.
    bool fn_80398590(const gs::EventScript* page, int onlyGlobal);

    // Entry of the map parts with this checksum, a free one if there is none yet; 0 if all are used.
    MapPartsState* FindMapPartsState(const char* mapPartsName) {
        int free = -1;
        MapPartsState* state = 0;
        unsigned int name = atn::crc32(mapPartsName);
        for (int i = 0; i < 64; i++) {
            if (name == mUnk154[i].mName) {
                state = &mUnk154[i];
                break;
            }
            if (mUnk154[i].mName == 0 && free == -1) {
                free = i;
            }
        }
        if (state == 0 && free >= 0) {
            state = &mUnk154[free];
            state->mName = name;
        }
        return state;
    }

    // The number of the page that counts now, -1 if there is none. The name is descriptive.
    template <typename T>
    int GetPageNo(const T& place);
    // Has the place a page for the chapter. The name is descriptive.
    template <typename T>
    bool HasPage(const T& place);

    // The same for the characters of the three managers. The names are descriptive.
    template <typename Manager>
    void UpdatePages(const atn::SimpleArray<gs::NpcSetPoint>& points, atn::SimpleArray<EventPageInfo>& infos,
                     atn::SimpleArray<EventScriptState>& states, Manager* manager, int type, int init,
                     PlayerTask* player);
    template <typename Manager>
    void FindKeyPage(Manager* manager, const atn::SimpleArray<gs::NpcSetPoint>& points,
                     atn::SimpleArray<EventPageInfo>& infos, int type);
    template <typename Manager>
    void ShowMarks(Manager* manager, const atn::SimpleArray<gs::NpcSetPoint>& points,
                   atn::SimpleArray<EventPageInfo>& infos, int type);
    template <typename Manager>
    void StartPages(Manager* manager, const atn::SimpleArray<gs::NpcSetPoint>& points,
                    atn::SimpleArray<EventPageInfo>& infos, int type);
    template <typename T>
    int CountPlaces(const atn::SimpleArray<T>& places, atn::SimpleArray<EventPageInfo>& infos, PlayerTask* player,
                    const atn::Vector3& position, int ignore, float length);
    template <typename T>
    int CountCharas(const atn::SimpleArray<T>& points, atn::SimpleArray<EventPageInfo>& infos, int type,
                    PlayerTask* player, const atn::Vector3& position, int ignore, float length);

    // The names of the inline functions are descriptive.
    // The key of the action does not start a page now.
    static bool IsEventFlagSet() {
        return GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xA1E) != 0;
    }
    bool IsKeyDisabled() const { return mUnkE0 > 0 || IsEventFlagSet(); }
    int IsKeyPressed() const;
    CharaTask* FindCharaOfType(int type, int id) const;
    PlayerTask* GetLeader() const {
        return mUnkDC != 0 ? PlayerManager::instance_->GetHead() : PlayerManager::instance_->FindByField50(1);
    }
    int GetFlag(int type, int index) const {
        if (GameTask::instance_ == 0) {
            return 0;
        }
        return type == 1 ? GameTask::instance_->GetGlobalFlag(index) : GameTask::instance_->GetLocalFlag(index);
    }
    int GetValue(int type, int value) const {
        if (GameTask::instance_ == 0) {
            return 0;
        }
        if (type == 2) {
            return GameTask::instance_->GetGlobalFlag(value);
        } else if (type == 1) {
            return GameTask::instance_->GetLocalFlag(value);
        } else if (type == 3) {
            return rand() % value + 1;
        }
        return value;
    }
    // The player cannot act while the bit is set. The names of the two are descriptive.
    static void LockPlayer() {
        PlayerTask* player = PlayerManager::GetInstance() != 0 ? PlayerManager::GetInstance()->GetHead() : 0;
        if (player != 0) {
            player->mUnk54C |= 0x10;
        }
    }
    static void UnlockPlayer() {
        PlayerTask* player = PlayerManager::GetInstance() != 0 ? PlayerManager::GetInstance()->GetHead() : 0;
        if (player != 0) {
            player->mUnk54C &= ~0x10;
        }
    }
    bool SetFlag(int type, int index, int value) {
        GameTask* game = GameTask::instance_;
        if (game == 0) {
            return false;
        }
        int log = mUnk37C;
        mUnk37C = 0;
        if (type == 1) {
            game->SetGlobalFlag(index, value, 0);
        } else {
            game->SetLocalFlag(index, value);
        }
        mUnkF0 = 1;
        mUnk37C = log;
        return true;
    }
    const gs::ScriptCommand* GetEnd(gs::EventScript* page) const {
        unsigned int count = page->GetCommandCount();
        const gs::ScriptCommand* command = page->GetCommands();
        for (unsigned int i = 0; i < count; i++) {
            command = fn_8039CCB4(command);
        }
        return command;
    }
    // The end (69) of the block that a condition (68) starts. Inlined in 0x803A5FF8 and 0x803AADCC, the name is
    // descriptive.
    const gs::ScriptCommand* FindEnd(const gs::ScriptCommand* command) const {
        const gs::ScriptCommand* end = GetEnd(mUnk94);
        int depth = 0;
        command = fn_8039CCB4(command);
        while (command != end) {
            if (!command->IsSkipped()) {
                if (command->mId == 68) {
                    depth++;
                } else if (command->mId == 69) {
                    if (depth <= 0) {
                        break;
                    }
                    depth--;
                }
            }
            command = fn_8039CCB4(command);
        }
        return command;
    }
    const gs::ScriptCommand* FindLabel(gs::EventScript* page, int label) const;
    void CloseMessage(const gs::ScriptCommand* next);
    bool IsTrue(int id, const gs::ScriptCondition* condition) {
        if (condition->mType < 0) {
            return mUnk138.find(id) == mUnk138.end();
        }
        return fn_8039C7F0(condition->mType, condition->mIndex, condition->mOperator, condition->mValueType,
                           condition->mValue);
    }
    // Remembers a page that has a condition for that.
    void SetPageStarted(gs::EventScript* page) {
        for (int i = 0; i < page->mConditionCount; i++) {
            if (page->mConditions[i].mType < 0) {
                mUnk138[page->mId] = true;
                break;
            }
        }
    }

    // Inlined in 0x803B6324; the name is descriptive.
    const gs::ScriptCommand* GetCurrentCommand() const { return mUnk8C != 0 ? mUnk90 : 0; }

    atn::LH_Binary mFiles[3];                          // +0x48, script of the map and additional ones
    int mPageCount;                                    // +0x60, of all files
    const ScriptFile* mUnk64[3];                       // +0x64, buffers of mFiles
    const IdAddress* mUnk70[3];                        // +0x70, tables of mFiles
    std::map<int, int> mAddresses;                     // +0x7C, number of a page and its position in the file
    GameScene* mScene;                                 // +0x88
    int mUnk8C;                                        // +0x8C, a page runs
    const gs::ScriptCommand* mUnk90;                   // +0x90, current command
    gs::EventScript* mUnk94;                           // +0x94, current page
    CharaTask* mUnk98;                                 // +0x98, the character whose page runs
    int mUnk9C;                                        // +0x9C, what started the page, index of the names at 0x8074EFC8
    int mUnkA0;                                        // +0xA0, number of the area or the character
    int mUnkA4;                                        // +0xA4, index of the page
    int mUnkA8;                                        // +0xA8, a message is shown
    const gs::ScriptCommand* mUnkAC;                   // +0xAC, command after an answer
    int mUnkB0;                                        // +0xB0, frame counter
    int mUnkB4;                                        // +0xB4, frames that the command has waited
    int mUnkB8;                                        // +0xB8
    int mUnkBC;                                        // +0xBC
    int mUnkC0;                                        // +0xC0
    int mUnkC4;                                        // +0xC4
    int mUnkC8;                                        // +0xC8, unknown
    int mUnkCC;                                        // +0xCC, unknown
    int mUnkD0;                                        // +0xD0
    int mUnkD4;                                        // +0xD4, -1 at first
    int mUnkD8;                                        // +0xD8, frames
    int mUnkDC;                                        // +0xDC, the first player is the leader, not the player 1
    int mUnkE0;                                        // +0xE0, timer
    CharaTask* mUnkE4;                                 // +0xE4
    int mUnkE8;                                        // +0xE8, number of the event that runs
    int mUnkEC;                                        // +0xEC
    int mUnkF0;                                        // +0xF0, a flag was changed
    EventPageInfo* mUnkF4;                             // +0xF4
    int mUnkF8;                                        // +0xF8
    atn::SimpleArray<EventPageInfo> mBoxes;            // +0xFC
    atn::SimpleArray<atn::ColliBox> mColliBoxes;       // +0x104
    atn::SimpleArray<EventPageInfo> mSpheres;          // +0x10C
    atn::SimpleArray<EventPageInfo> mNpcs;             // +0x114
    atn::SimpleArray<EventPageInfo> mEnemies;          // +0x11C
    atn::SimpleArray<EventPageInfo> mFriends;          // +0x124
    std::vector<PointMoveInfo> mPointMoves;            // +0x12C
    // Inlined in 0x803B9D78, the name is descriptive.
    std::map<int, bool>& GetPages() { return mUnk138; }
    std::map<int, bool> mUnk138;                       // +0x138, numbers of the pages that were run
    atn::SimpleArray<atn::SimpleVector<int> > mUnk144;  // +0x144, for each box the boxes that belong to it
    atn::SimpleArray<atn::SimpleVector<int> > mUnk14C;  // +0x14C, the same for the spheres
    MapPartsState mUnk154[64];                         // +0x154, cleared by the constructor
    atn::SimpleArray<EventScriptState> mUnk354;        // +0x354
    atn::SimpleArray<EventScriptState> mUnk35C;        // +0x35C
    atn::SimpleArray<EventScriptState> mUnk364;        // +0x364, for mNpcs
    atn::SimpleArray<EventScriptState> mUnk36C;        // +0x36C, for mEnemies
    atn::SimpleArray<EventScriptState> mUnk374;        // +0x374, for mFriends
    int mUnk37C;                                       // +0x37C, write the log
    int mUnk380;                                       // +0x380
    std::vector<std::string> mLog;                     // +0x384
};

#endif  // GAMEEVENTSCRIPT_H
