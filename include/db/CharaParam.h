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
// name is inferred from db::GetCharaParam, the names of the members are descriptive. The first 0xC0 bytes are the block that
// 0x8012C6D4 copies into CharaStatusBase.
struct CharaParam : public CharaParamBase {
    // Values of mJob: "cX", "cF", "cM", "cH", "cA". Names from the tests IsJobFighter, IsJobMagic, IsJobHeal and
    // IsJobArcher of CharaStatus.
    enum {
        JOB_NONE = 0,     // counts as a fighter
        JOB_FIGHTER = 1,
        JOB_MAGIC = 2,
        JOB_HEAL = 3,
        JOB_ARCHER = 4
    };
    // 0x8020A3EC, inlined in 0x8013354C.
    CharaParam()
        : mNameCrc(0), mWeakPointMessageId(0), mGrowthCurveId(6), mUnkCC(0), mTreasureId(0), mAttribute(0), mRace(0),
          mJob(JOB_NONE), mSex(0),
          mUnk124(100.0f), mUnk128(100), mUnk12C(0), mUnk130(0), mMoveSpeed(1.0f), mUnk138(1.0f) {
        memset(mArmsCategories, 0, sizeof(mArmsCategories));
        memset(mArmsNumbers, 0, sizeof(mArmsNumbers));
        memset(mProtectorNumbers, 0, sizeof(mProtectorNumbers));
        for (int i = 0; i < 4; i++) {
            memset(&mSkillPacks[i], 0, sizeof(mSkillPacks[i]));
        }
    }

    unsigned int mNameCrc;           // +0xC0, atn::crc32 of column 1
    int mWeakPointMessageId;         // +0xC4, last column
    int mGrowthCurveId;              // +0xC8, 6 by default
    int mUnkCC;                      // +0xCC, never read
    int mTreasureId;                 // +0xD0
    signed char mArmsCategories[4];  // +0xD4, category of a weapon (0, 1 or 2), 3 if the column is empty
    int mArmsNumbers[4];             // +0xD8, number of that weapon
    SkillPack mSkillPacks[4];        // +0xE8, numbers of two skills (one column "a:b"), constructed at 0x8020A59C
    int mProtectorNumbers[5];        // +0x108, digits after two letters
    int mArmsType;                   // +0x11C
    signed char mAttribute;          // +0x120, index of "aN", "aI", "aF", "aW", "aE", "aH", "aD", "aS"
    signed char mRace;               // +0x121, index of "SP", "HM", "GG", "LZ", "UD", "GI", "BS", "RN", "MN", "DM"
    signed char mJob;                // +0x122, index of "cX", "cF", "cM", "cH", "cA"
    signed char mSex;                // +0x123, index of "sN", "sM", "sW", "sR"
    float mUnk124;                   // +0x124, 100.0f by default, never read
    int mUnk128;                     // +0x128, 100 by default, never read
    int mUnk12C;                     // +0x12C, never read
    int mUnk130;                     // +0x130, never read
    float mMoveSpeed;                // +0x134, 1.0f by default
    float mUnk138;                   // +0x138, 1.0f by default, never read
};

namespace db {

// Record of chara_id_table_xx.u16, sizeof 0x30. Parser 0x80208BE8. LastWorld_tools.rso has the class
// name with its namespace.
struct CharaIdTable {
    int mCharaId;               // +0x00, "xxNNN_NN": NNN * 100 + NN (0x80209184)
    const wchar_t* mName;       // +0x04
    const wchar_t* mShortName;  // +0x08, replaced by mName unless the language is Japanese
    char* mDebugName;           // +0x0C
    char* mFileName;            // +0x10
    char* mParamName;           // +0x14, name for db::GetCharaParam (0x8020A888)
    char* mMotionName;          // +0x18
    char* mMotCmdName;          // +0x1C
    char* mExtName;             // +0x20
    int mSpecialType;           // +0x24, result of 0x805A52F8 for the text of the column
    char* mVoiceName;           // +0x28
    int mFaceNo;                // +0x2C
};

}  // namespace db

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

    int mUnk00;            // +0x00, never read
    int mUnk04;            // +0x04, never read
    int mUnk08;            // +0x08, never read
    int mUnk0C;            // +0x0C, never read
    float mUnk10;          // +0x10, never read
    float mUnk14;          // +0x14, never read
    int mUnk18;            // +0x18, never read
    int mCanAttractHate;   // +0x1C
    int mUnk20;            // +0x20, never read
    float mUnk24;          // +0x24, never read
    int mHate;             // +0x28
    int mMinHate;          // +0x2C
    float mUnk30;          // +0x30, never read
    float mMaxDistance;    // +0x34
    float mUnk38;          // +0x38, never read
    float mUnk3C;          // +0x3C, never read
    int mUnk40;            // +0x40, never read
    int mUnk44;            // +0x44, never read
    int mAttractWaitTime;  // +0x48, AttractHateParam::mWaitTime
    int mAttractTime;      // +0x4C
    int mUnk50;            // +0x50, never read
    float mUnk54;          // +0x54, never read
    float mUnk58;          // +0x58, never read
    int mUnk5C;            // +0x5C, never read
    float mUnk60;          // +0x60, never read
    float mUnk64;          // +0x64, never read
    float mUnk68;          // +0x68, never read
};

namespace db {

// Record of ai_table.csv, sizeof 0x90. Parser 0x80204958; 0x80313544 copies a whole one. The name is in
// LastWorld_tools.rso, assigned by its use, like CharaIdTable for chara_id_table.csv.
struct AITable {
    int mCategory;             // +0x00, letters of column 1: 1 "np", 2 "em", 3 "fr" or "pc", 5 "gn"
    int mNumber;               // +0x04, digits of column 1
    char mName[0x20];          // +0x08
    float mNoticeBattleRange;  // +0x28
    float mNoticePlayerRange;  // +0x2C
    float mBattleMoveRange;    // +0x30, word "BattleMoveRange" (Em315Coffin)
    float mBattleMoveRange1;   // +0x34, mBattleMoveRange for the weapon category 1
    float mBattleMoveRange2;   // +0x38, mBattleMoveRange for the weapon category 2
    int mAttackTimeMean;       // +0x3C
    int mAttackTimeWidth;      // +0x40
    int mWaitTimeMean;         // +0x44
    int mWaitTimeWidth;        // +0x48
    float mSightRange;         // +0x4C
    float mSightAngle;         // +0x50
    float mActWaitFrame;       // +0x54, frames of CharaAIData::mActModeSub 1
    float mAttackRange;        // +0x58, drawn as a circle around the character
    float mUnk5C;              // +0x5C
    float mUnk60;              // +0x60
    float mParams[9];          // +0x64
    int mUnk88;                // +0x88
    int mUnk8C;                // +0x8C
};

CharaParam* GetCharaParam(const char* name);               // 0x8020A81C, the first record if there is none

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
    unsigned int mNameCrc;     // +0x00
    int mCount;                // +0x04, number of hits
    float mStart[4];           // +0x08, first frame of each hit
    float mEnd[4];             // +0x18, last frame of each hit
    int mHitEffectNos[4];      // +0x28
    int mDamageMotionNos[4];   // +0x38, motion number of db::GetMotionIdFromMotionName or -1
    int mDamageMotionNos2[4];  // +0x48, the same
};

// Types of the players. CanEquipWeapon tests the bits that LoadWeaponParam sets for the texts "elza", "yuris", "kanan",
// "quark", "seiren", "manamia" and "jackal"; the types from 7 on have no name.
enum {
    PLAYER_TYPE_ELZA = 0, PLAYER_TYPE_KANAN = 1, PLAYER_TYPE_QUARK = 2, PLAYER_TYPE_SEIREN = 3, PLAYER_TYPE_YURIS = 4,
    PLAYER_TYPE_MANAMIA = 5, PLAYER_TYPE_JACKAL = 6
};

int GetPlayerTypeFromCharaId(int id);                      // 0x80219558, -1 if it is no player character

}  // namespace db

// Copies at most 0x100 characters to buffer + position, stores the address and returns the next position.
int ReadTextCell(const wchar_t** text, const wchar_t* cell, wchar_t* buffer, int position);  // 0x802089C4, name descriptive
void LoadAITable();                                              // 0x80204958, name descriptive: reads /boot/ai_table.csv
void LoadCharaMotionParam();                                     // 0x80209300, name descriptive: reads /boot/chara_motion_param.csv
const db::MotionAttack* FindMotionAttack(const char* motionName);  // 0x802097C4, name descriptive: 0 if there is none
const db::MotionSpeed* FindMotionSpeed(const char* motionName);  // 0x802096A8, name descriptive: 0 if there is none
int GetCharaTypeFromName(const char* name);                      // 0x80208748, name descriptive: kind of an id name: 1 "np", "an", 2 "em", 3 "fr", 0 "pc", 5
int ConvertToSjis(char* dest, const wchar_t* text, int size);    // 0x802088A4, name descriptive: converts to Shift-JIS, returns the length
int ReadSjisCell(char** text, const wchar_t* cell, char* buffer, int position);  // 0x80208A3C, name descriptive: like 0x802089C4
int ReadTextCell(const char** text, const char* cell, char* buffer, int position);  // 0x80208B70, name descriptive: the same without converting
void LoadCharaIdTable();  // 0x80208BE0, name descriptive: reads /boot/chara_id_table_xx.u16
void LoadCharaIdTable(const char* fileName);  // 0x80208BE8, name descriptive
int GetCharaIdFromName(const char* name);  // 0x80209120, name descriptive: id of "xxNNN_NN": NNN * 100 + NN
int GetCharaIdFromName(const wchar_t* name);  // 0x80209184, name descriptive
bool GetCharaFilePath(char* path, const char* name);             // 0x802092C0, name descriptive: path of the character file
const db::CharaIdTable* GetCharaIdTableFromPlayerType(int playerType);  // 0x802091E8, name descriptive: 0 if there is none
void LoadCharaParam();                                           // 0x80209960, name descriptive: reads /boot/chara_param.csv
CharaParam* GetCharaParamFromPlayerType(int playerType);         // 0x8020A888, name descriptive: 0 if there is none
const HateParam* GetHateParam(int number);                       // 0x80210220, name descriptive: the first record if there is none
const db::AITable* FindAITable(int category, int number);        // 0x80204E04, name descriptive: 0 if there is none
const PlayerSkillParam* GetPlayerSkillParam(int playerType, int level);  // 0x80219160, name descriptive: 0 if there is none
const PlayerSkillParam* GetPlayerSkillParam(const CharaTask* chara);  // 0x80219074, name descriptive: the same for the type and level of the character
int GetPlayerSkillId(const CharaTask* chara, int index);         // 0x8021921C, name descriptive: id of PlayerSkillParam::mSkills at its level, or 0
void LoadPlayerParam();                                          // 0x80218BD4, name descriptive: reads /boot/player_param.csv
void LoadHateParam();                                            // 0x8020FDEC, name descriptive: reads /boot/hate_param.csv
const db::Skill* GetCharaSkill(const CharaTask* chara, int index);  // 0x80219344, name descriptive: of PlayerSkillParam::mSkills at its level, or 0

#endif  // DB_CHARAPARAM_H
