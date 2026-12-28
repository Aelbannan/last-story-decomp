#ifndef AI_SCRIPT_SCRIPTLIBRARY_H
#define AI_SCRIPT_SCRIPTLIBRARY_H

#include "TeamAIManager.h"
#include "atn/Vector3.h"

class CharaTask;

// Functions that the AI scripts call (src/AI/Script/ScriptContext.cpp and src/AI/Script/ScriptLibrary.cpp). None of the
// original names is known, and neither is that of this header.

// Argument of an order: one word holding a number, a character or a string.
// The original type name is not known.
class ScriptArg {
public:
    ScriptArg(int value) : mInt(value) {}
    ScriptArg(CharaTask* chara) : mChara(chara) {}
    ScriptArg(const char* text) : mText(text) {}

    // Inlined in 0x8001AEDC, the names are descriptive.
    int GetInt() const { return mInt; }
    float GetFloat() const { return mInt; }
    CharaTask* GetChara() const { return mChara; }
    const char* GetText() const { return mText; }

private:
    union {
        int mInt;
        CharaTask* mChara;
        const char* mText;
    };
};

extern CharaTask* lbl_8087EE60;            // the character whose script runs
extern TeamAIManager::Team* lbl_8087EE64;  // its team

void fn_800142C4(CharaTask* chara);
void fn_800142CC(TeamAIManager::Team* team);
// Frames that are added to a waiting time while the character is slow, for a friend and for an enemy.
int fn_800142D4(const CharaTask* chara);
int fn_800143E8(const CharaTask* chara);

int GetScriptGlobalFlag(int flag);  // 0x8001A444, name descriptive: global flag of GameTask

// Lists of 16 characters; the unused places at the end are 0.
void fn_8001A464(CharaTask** list);                       // the members of the team
void fn_8001A510(CharaTask** list);                       // the characters on the same side and in the same area
void fn_8001A65C(CharaTask** list);                       // keeps those that can act
void fn_8001A788(CharaTask** list);                       // keeps the leaders of teams
void fn_8001A8A4(int kind, int order, CharaTask** list);  // keeps the one with the lowest (0) or highest (1) HP (0) or MP (1)
int fn_8001AC54(CharaTask** list);                        // HP of all of them together in percent

float fn_8001AD80(const CharaTask* a, const CharaTask* b);     // distance
float fn_8001ADE8(int point, const CharaTask* chara);          // distance to a gs::WarpPoint
CharaTask* fn_8001AEBC(int no);                                // the npc with this number
void fn_8001AEDC(int command, ScriptArg a, ScriptArg b, ScriptArg c, ScriptArg d);  // starts an action of CharaAIData
int fn_8001B4A4();                                             // movement speed in percent
void fn_8001B4CC(int speed);
void PlayScriptMotion(const char* name, const CharaTask* chara);  // 0x8001B508, name descriptive: plays a motion, at the neck of the other character
int fn_8001B5B4(const atn::Vector3* position, int b);          // GameScene::FindMovePoint

// Each looks for a HidePoint: anywhere, towards the target, beside it and away from it.
int fn_8001B5DC(const CharaTask* chara);
int fn_8001B634(const CharaTask* chara);
int fn_8001B714(const CharaTask* chara);
int fn_8001B984(const CharaTask* chara);
int fn_8001BA88(const CharaTask* chara, int point, float angle, float minLength, int c, float maxLength, int d);

int fn_8001BAA4(const CharaTask* chara, int bit);  // bit of CharaAIData::mActionFlag
void fn_8001BADC(CharaTask* chara, int bit);
int fn_8001BB04(const CharaTask* chara, int slot, const CharaTask* target);  // is the target too far for the skills of the slot
int HasEnoughMp(const CharaTask* chara, int slot);  // 0x8001BC38, name descriptive: has it enough MP
int fn_8001BC80(const CharaTask* chara, int slot);
int fn_8001BCB4(const CharaTask* chara, int slot);  // is there a skill
float fn_8001BD14(const CharaTask* chara);          // AiParam::mBattleMoveRange, mUnk34 and mUnk38 for its weapon
int fn_8001BE00(const CharaTask* chara);            // can it act
int fn_8001BE90(const CharaTask* chara);            // is it not frozen
int fn_8001BEB0(const CharaTask* chara);
int fn_8001BEE0(const CharaTask* chara);            // HP in percent
int fn_8001BF44(const CharaTask* chara, const CharaTask* other);
int fn_8001BF4C(const CharaTask* chara);
int fn_8001BF58(const CharaTask* chara);
int fn_8001BF64(const CharaTask* chara);            // number of the SkillEffects that act on it
int fn_8001C01C(const CharaTask* chara);
int fn_8001C038(const CharaTask* chara);
void fn_8001C068(CharaTask* chara, const char* text);  // text for the debug window

void fn_8001C088();                  // copies the state for the script
void fn_8001C1B4();                  // makes the scripts
void fn_8001C1B8();                  // deletes them
void fn_8001C1BC();
void fn_8001C1C0(const char* name);  // runs the script with this name

#endif  // AI_SCRIPT_SCRIPTLIBRARY_H
