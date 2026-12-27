#pragma once
#ifndef DB_CHARAPARAM_H
#define DB_CHARAPARAM_H

#include "db/CharaParamBase.h"

#include <string.h>

class CharaTask;
namespace db {
struct Skill;
}

// Record of chara_param.csv, sizeof 0x13C. Constructor 0x8020A3EC, parser 0x80209960. The class
// name is inferred from db::GetCharaParam. The first 0xC0 bytes are the block that
// 0x8012C6D4 copies into CharaStatusBase.
struct CharaParam : public CharaParamBase {
    // 0x8020A3EC, inlined in 0x8013354C.
    CharaParam()
        : mNameCrc(0), mUnkC4(0), mUnkC8(6), mUnkCC(0), mUnkD0(0), mUnk120(0), mUnk121(0), mUnk122(0), mUnk123(0),
          mUnk124(100.0f), mUnk128(100), mUnk12C(0), mUnk130(0), mUnk134(1.0f), mUnk138(1.0f) {
        memset(mUnkD4, 0, sizeof(mUnkD4));
        memset(mUnkD8, 0, sizeof(mUnkD8));
        memset(mUnk108, 0, sizeof(mUnk108));
        for (int i = 0; i < 4; i++) {
            memset(&mUnkE8[i], 0, sizeof(mUnkE8[i]));
        }
    }

    unsigned int mNameCrc;       // +0xC0, atn::crc32 of column 1
    int mUnkC4;                  // +0xC4, last column
    int mUnkC8;                  // +0xC8, 6 by default
    int mUnkCC;                  // +0xCC
    int mUnkD0;                  // +0xD0
    signed char mUnkD4[4];       // +0xD4, category of a weapon (0, 1 or 2), 3 if the column is empty
    int mUnkD8[4];               // +0xD8, number of that weapon
    SkillPack mUnkE8[4];         // +0xE8, numbers of two skills (one column "a:b"), constructed at 0x8020A59C
    int mUnk108[5];              // +0x108, digits after two letters
    int mUnk11C;                 // +0x11C
    signed char mUnk120;         // +0x120, index in the first list of words of 0x8073EBC0
    signed char mUnk121;         // +0x121, index in the second list
    signed char mUnk122;         // +0x122, index in the third list
    signed char mUnk123;         // +0x123, index in the fourth list
    float mUnk124;               // +0x124, 100.0f by default
    int mUnk128;                 // +0x128, 100 by default
    int mUnk12C;                 // +0x12C
    int mUnk130;                 // +0x130
    float mUnk134;               // +0x134, 1.0f by default
    float mUnk138;               // +0x138, 1.0f by default
};

// Record of chara_id_table_xx.u16, sizeof 0x30. Parser 0x80208BE8. The name is inferred from
// db::GetCharaIdTableFromCharaId.
struct CharaIdTable {
    int mCharaId;               // +0x00, "xxNNN_NN": NNN * 100 + NN (0x80209184)
    const wchar_t* mName;       // +0x04
    const wchar_t* mShortName;  // +0x08, replaced by mName unless the language is Japanese
    char* mUnk0C;               // +0x0C
    char* mUnk10;               // +0x10
    char* mParamName;           // +0x14, name for db::GetCharaParam (0x8020A888)
    char* mUnk18;               // +0x18
    char* mUnk1C;               // +0x1C
    char* mUnk20;               // +0x20
    int mUnk24;                 // +0x24, result of 0x805A52F8 for the text of the column
    char* mUnk28;               // +0x28
    int mUnk2C;                 // +0x2C
};

// Record of player_param.csv, sizeof 0x88: what one player character has learned at one level.
// Constructor 0x80219018, parser 0x80218BD4. The table has 32 levels for each of 7 characters. The name is descriptive.
struct PlayerSkillParam {
    PlayerSkillParam() : mPlayerType(-1), mLevel(0) {
        memset(mLearned, 0, sizeof(mLearned));
        memset(mSkills, 0, sizeof(mSkills));
    }

    signed char mPlayerType;     // +0x00
    signed char mLevel;          // +0x01, the entry counts from this level on
    unsigned char mLearned[0x80];  // +0x02, 1 for every number of a SkillGrowth
    signed char mSkills[6];      // +0x82, numbers of SkillGrowth
};

// Record of hate_param.csv, sizeof 0x6C. Parser 0x8020FDEC. The name is descriptive.
struct HateParam {
    HateParam();  // 0x8021021C

    int mUnk00;    // +0x00
    int mUnk04;    // +0x04
    int mUnk08;    // +0x08
    int mUnk0C;    // +0x0C
    float mUnk10;  // +0x10
    float mUnk14;  // +0x14
    int mUnk18;    // +0x18
    int mUnk1C;    // +0x1C
    int mUnk20;    // +0x20
    float mUnk24;  // +0x24
    int mUnk28;    // +0x28
    int mUnk2C;    // +0x2C
    float mUnk30;  // +0x30
    float mUnk34;  // +0x34
    float mUnk38;  // +0x38
    float mUnk3C;  // +0x3C
    int mUnk40;    // +0x40
    int mUnk44;    // +0x44
    int mUnk48;    // +0x48
    int mUnk4C;    // +0x4C
    int mUnk50;    // +0x50
    float mUnk54;  // +0x54
    float mUnk58;  // +0x58
    int mUnk5C;    // +0x5C
    float mUnk60;  // +0x60
    float mUnk64;  // +0x64
    float mUnk68;  // +0x68
};

// Record of ai_table.csv, sizeof 0x90. Parser 0x80204958; 0x80313544 copies a whole one. The name is descriptive.
struct AiParam {
    int mCategory;     // +0x00, letters of column 1: 1 "np", 2 "em", 3 "fr" or "pc", 5 "gn"
    int mNumber;       // +0x04, digits of column 1
    char mName[0x20];  // +0x08
    float mUnk28;      // +0x28
    float mUnk2C;      // +0x2C
    float mUnk30;      // +0x30
    float mUnk34;      // +0x34
    float mUnk38;      // +0x38
    int mUnk3C;        // +0x3C
    int mUnk40;        // +0x40
    int mUnk44;        // +0x44
    int mUnk48;        // +0x48
    float mUnk4C;      // +0x4C
    float mUnk50;      // +0x50
    float mUnk54;      // +0x54
    float mUnk58;      // +0x58
    float mUnk5C;      // +0x5C
    float mUnk60;      // +0x60
    float mUnk64[9];   // +0x64
    int mUnk88;        // +0x88
    int mUnk8C;        // +0x8C
};

// Record that 0x8021CF08 returns: an AiParam::mNumber for every kind of character (0x801546F4). The name is descriptive.
struct AiNumbers {
    int mUnk00;     // +0x00
    int mUnk04;     // +0x04
    int mUnk08[7];  // +0x08, index is CharaTask::fn_8015487C
};

namespace db {

const CharaParam* GetCharaParam(const char* name);         // 0x8020A81C, the first record if there is none

const CharaIdTable* GetCharaIdTableFromCharaId(int id);    // 0x8020924C, 0 if there is none
const CharaIdTable* GetCharaIdTableFromIndex(int index);   // 0x80209294
int GetCharaIdTableSize();                                 // 0x802092F8

int GetCharaIdFromPlayerType(int type);                    // 0x80219544
// Playing speed of a motion, sizeof 0x8. The type name is descriptive.
struct MotionSpeed {
    unsigned int mNameCrc;  // +0x00
    float mSpeed;           // +0x04
};

// Hits of an attack motion, sizeof 0x58. The type name is descriptive.
struct MotionAttack {
    unsigned int mNameCrc;  // +0x00
    int mCount;             // +0x04, number of hits
    float mStart[4];        // +0x08, first frame of each hit
    float mEnd[4];          // +0x18, last frame of each hit
    int mUnk28[4];          // +0x28
    int mUnk38[4];          // +0x38, motion number of db::GetMotionIdFromMotionName or -1
    int mUnk48[4];          // +0x48, the same
};

int GetPlayerTypeFromCharaId(int id);                      // 0x80219558, -1 if it is no player character

}  // namespace db

extern "C" {
int fn_802089C4(const wchar_t** text, const wchar_t* cell, wchar_t* buffer, int position);  // see db/Skill.h
void fn_80204958();                                              // reads /boot/ai_table.csv
void fn_80209300();                                              // reads /boot/chara_motion_param.csv
const db::MotionAttack* fn_802097C4(const char* motionName);     // 0 if there is none
const db::MotionSpeed* fn_802096A8(const char* motionName);      // 0 if there is none
int fn_80208748(const char* name);                               // kind of an id name: 1 "np", "an", 2 "em", 3 "fr", 0 "pc", 5
int fn_802088A4(char* dest, const wchar_t* text, int size);      // converts to Shift-JIS, returns the length
int fn_80208A3C(char** text, const wchar_t* cell, char* buffer, int position);  // like 0x802089C4 of db/Skill.h
int fn_80208B70(const char** text, const char* cell, char* buffer, int position);     // the same without converting
void fn_80208BE0();                                              // reads /boot/chara_id_table_xx.u16
void fn_80208BE8(const char* fileName);
int fn_80209120(const char* name);                               // id of "xxNNN_NN": NNN * 100 + NN
int fn_80209184(const wchar_t* name);
bool fn_802092C0(char* path, const char* name);                  // path of the character file
const CharaIdTable* fn_802091E8(int playerType);                 // 0 if there is none
void fn_80209960();                                              // reads /boot/chara_param.csv
const CharaParam* fn_8020A888(int playerType);                   // 0 if there is none
const HateParam* fn_80210220(int number);                        // the first record if there is none
const AiParam* fn_80204E04(int category, int number);            // 0 if there is none
const PlayerSkillParam* fn_80219160(int playerType, int level);  // 0 if there is none
const PlayerSkillParam* fn_80219074(const CharaTask* chara);     // the same for the type and level of the character
int fn_8021921C(const CharaTask* chara, int index);              // id of PlayerSkillParam::mSkills at its level, or 0
void fn_80218BD4();                                              // reads /boot/player_param.csv
void fn_8020FDEC();                                              // reads /boot/hate_param.csv
const db::Skill* fn_80219344(const CharaTask* chara, int index);  // of PlayerSkillParam::mSkills at its level, or 0
}

#endif  // DB_CHARAPARAM_H
