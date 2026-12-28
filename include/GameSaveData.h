#pragma once
#ifndef GAMESAVEDATA_H
#define GAMESAVEDATA_H

#include <string.h>

#include "CharaStatus.h"
#include "CharaTask.h"
#include "Inventory.h"
#include "SetConfig.h"
#include "atn/Vector3.h"

namespace MP {
struct EquipData;
struct WeaponData;
}  // namespace MP

// Save data that is loaded at the start. The name is from LastWorld_tools.rso, sizeof 0x134A8 (memcpy 0x80365D14). The
// inline destructor in 0x80365708 shows the two classes; their names are unknown.
struct GameSaveData {
    // The next two are named in LastWorld_tools.rso, their members have descriptive names. sizeof 8.
    struct CharaLoadInfo {
        int mId;                  // +0x00, number of the character in the scene
        unsigned char mType;      // +0x04, 1 npc, 2 enemy, 3 friend
        unsigned char mIsAlive;   // +0x05, 0: the character is made without being shown (0x803C08A8)
        unsigned char mUnk06[2];  // +0x06, unknown
    };
    // The map of the saved game, sizeof 8; the header has a copy (0x803BE8C0). The names are descriptive.
    struct MapNo {
        unsigned char mType;   // +0x00
        unsigned char mSubId;  // +0x01
        unsigned short mId;    // +0x02
        int mUnk04;            // +0x04
    };
    // sizeof 0x4F58.
    struct MapInfo {
        enum { GLOBAL_FLAG_NUM = 0x1000, LOCAL_FLAG_NUM = 0x100, EVENT_MAX = 0x80, CHARA_MAX = 0x100, PARTS_NUM = 0x40 };

        // Part of the map that a script has changed, copy of GameEventScript::MapPartsState. sizeof 8.
        struct MapPartsState {
            unsigned int mName;   // +0x00, checksum of the name, 0 if the entry is free
            unsigned int mFlags;  // +0x04
        };

        MapInfo() : mSceneNo(0), mEventNum(0) {
            memset(mGlobalFlag, 0, sizeof(mGlobalFlag));
            memset(mLocalFlag, 0, sizeof(mLocalFlag));
        }

        void fn_803B9804();           // 0x803B9804: saves the flags, the map and the characters in it
        void fn_803B9C98();           // 0x803B9C98: loads the chapter and the global flags
        void fn_803B9D78();           // 0x803B9D78: loads the local flags, the events and the parts of the map
        const CharaLoadInfo* fn_803BA0CC(int type, int id) const;  // 0x803BA0CC: 0 if there is none
        void fn_803BA120(int type);   // 0x803BA120: type 2: only keeps what a new game takes over

        int mSceneNo;                           // +0x0000
        int mGlobalFlag[GLOBAL_FLAG_NUM];       // +0x0004
        int mLocalFlag[LOCAL_FLAG_NUM];         // +0x4004
        unsigned short mEvents[EVENT_MAX];      // +0x4404, numbers of the pages that were run
        unsigned short mEventNum;               // +0x4504
        CharaLoadInfo mCharas[CHARA_MAX];       // +0x4508
        unsigned short mCharaNum;               // +0x4D08
        MapNo mMapNo;                           // +0x4D0C
        unsigned int mPlayerId;                 // +0x4D14, CharaTask::mScriptID of the first player, -1 for none
        MapPartsState mMapParts[PARTS_NUM];     // +0x4D18
        unsigned char mUnk4F18[0x40];           // +0x4F18, unknown
    };
    // The players of the scene, sizeof 0x440. The names in this record are descriptive.
    struct Unk4F5C {
        enum { PLAYER_MAX = 16 };
        enum {
            FLAG_VALID = 1,
            FLAG_DEAD = 2,       // condition 5
            FLAG_HIDE = 4,       // hides at a wall
            FLAG_UNK8 = 8,       // CharaTask::mUnk54C 0x2000
            FLAG_POINT_MOVE = 0x10
        };
        // sizeof 0x44.
        struct Player {
            Player() : mFlags(0) {}

            bool IsValid() const { return (mFlags & FLAG_VALID) == FLAG_VALID; }
            bool IsChara(const CharaTask* chara) const { return mId == chara->mScriptID; }

            unsigned short mFlags;       // +0x00
            unsigned char mBattleMode;   // +0x02, CharaAIData::mUnkC0
            signed char mArms;           // +0x03, index of the weapon, negative for none
            int mId;                     // +0x04, CharaTask::mScriptID
            atn::Vector3 mPosition;      // +0x08
            atn::Vector3 mRotation;      // +0x14
            int mAreaID;                 // +0x20, CharaAIData::mUnkB4
            unsigned short mMoveType;    // +0x24, CharaPointMove::mUnk44
            unsigned short mMoveFlags;   // +0x26, CharaPointMove::mUnk48
            int mMoveId;                 // +0x28, point or character to go to
            int mMoveDistance;           // +0x2C
            unsigned char mUnk30[0x14];  // +0x30, unknown
        };

        void fn_803BA408();        // 0x803BA408: saves them
        void fn_803BA620();  // 0x803BA620: loads them
        void Clear() {
            for (int i = 0; i < PLAYER_MAX; i++) {
                mPlayers[i].mFlags = 0;
            }
        }
        void InitNewGame(int type) {
            if (type == 2) {
                Clear();
            }
        }

        Player mPlayers[PLAYER_MAX];  // +0x00
    };
    // State of the party, sizeof 0xFC4, constructor 0x803BAA90. GameTask has another one.
    struct Unk539C {
        Unk539C();  // 0x803BAA90

        void fn_803BAAE0();        // 0x803BAAE0: saves the members
        void fn_803BAD6C();  // 0x803BAD6C: loads the ones that are in the scene
        // 0x803BAE54: which part of an armor is shown; false if the character is no member
        bool fn_803BAE54(MP::EquipData& data, int charaId, int slot) const;
        // Loads the members, inlined in 0x803BE590. The name is descriptive.
        void Load() const {
            if (Inventory::instance_ != 0) {
                for (unsigned int i = 0; i < Inventory::PARTY_MAX; i++) {
                    if ((mSavedMembers & (1 << i)) == 1 << i) {
                        Inventory::instance_->GetStatus(i).fn_8052C668(mStatus[i]);
                        Inventory::instance_->GetStatus(i).SetOwner(0);
                        Inventory::instance_->GetStatus(i).ClearBuffSPs();
                    }
                }
            }
        }
        // 0x804D6114, weak, the name is descriptive.
        CharaStatusBase* GetStatus(int index) {
            if ((mSavedMembers & (1U << index)) == 1U << index) {
                return &mStatus[index];
            }
            return 0;
        }
        // The third member starts again with the level of the first. The name is descriptive.
        void InitNewGame(int type) {
            if (type == 2) {
                mStatus[2].mGrowth.mLv = mStatus[0].mGrowth.mLv;
                mStatus[2].mNakedParam.mLv = mStatus[0].mNakedParam.mLv;
                mStatus[2].mBaseParam.mLv = mStatus[0].mBaseParam.mLv;
                mStatus[2].mTension = 1.0f;
            }
        }

        CharaStatusBase mStatus[7];  // +0x000, see CharaStatus.h
        unsigned int mSavedMembers;  // +0xFC0, one bit for each member that is saved
    };
    // The enemies of the scene, sizeof 0xB00. The names in this record are descriptive.
    struct Unk6360 {
        enum { ENEMY_MAX = 64 };
        enum {
            FLAG_VALID = 1,
            FLAG_DEAD = 2,
            FLAG_HIDE = 4,
            FLAG_UNK8 = 8,
            FLAG_UNK10 = 0x10,  // sets CharaTask::mUnk12A9_10
            FLAG_UNK20 = 0x20,  // sets CharaTask::mUnk12A9_40
            FLAG_UNK40 = 0x40   // sets CharaTask::mUnk12A6_80
        };
        // sizeof 0x2C.
        struct Enemy {
            Enemy() : mFlags(0) {}

            unsigned short mFlags;       // +0x00
            unsigned char mBattleMode;   // +0x02, CharaAIData::mUnkC0
            unsigned char mArms;         // +0x03, index of the weapon
            int mId;                     // +0x04, CharaTask::mScriptID
            int mAreaID;                 // +0x08, CharaAIData::mUnkB4
            unsigned char mUnk0C[0x20];  // +0x0C, unknown
        };

        void fn_803BAEF8();        // 0x803BAEF8: saves them
        void fn_803BB0E0();  // 0x803BB0E0: loads them
        void Clear() {
            for (int i = 0; i < ENEMY_MAX; i++) {
                mEnemies[i].mFlags = 0;
            }
        }
        void InitNewGame(int type) {
            if (type == 2) {
                Clear();
            }
        }

        Enemy mEnemies[ENEMY_MAX];  // +0x00
    };
    // The gimmicks of the scene, sizeof 0x3000. The names in this record are descriptive.
    struct Unk6E60 {
        enum { GIMMICK_MAX = 512 };
        enum { FLAG_VALID = 1 };
        // sizeof 0x18.
        struct Gimmick {
            Gimmick() : mFlags(0) {}

            int mId;                     // +0x00
            unsigned short mNo;          // +0x04
            unsigned char mFlags;        // +0x06
            unsigned char mState;        // +0x07
            unsigned char mUnk08[0x10];  // +0x08, unknown
        };

        void fn_803BB248();  // 0x803BB248: saves the kinds that keep their state
        void Clear() {
            for (int i = 0; i < GIMMICK_MAX; i++) {
                mGimmicks[i].mFlags = 0;
            }
        }
        void InitNewGame(int type) {
            if (type == 2) {
                Clear();
            }
        }
        void Load();

        Gimmick mGimmicks[GIMMICK_MAX];  // +0x00
    };
    // Items and equipment, sizeof 0x9548, saved by 0x803BC2D4.
    struct Unk9E60 {
        enum { ITEM_MAX = 0x600, OLD_ITEM_MAX = 0x400, OLD_ITEM2_MAX = 0x100, UNIT = 1000000 };

        // sizeof 8.
        struct Item {
            int mId;                 // +0x00
            unsigned char mNum;      // +0x04
            unsigned char mFlags;    // +0x05
            unsigned short mOrder;   // +0x06
        };
        // The same in the data before version 10, sizeof 0xC.
        struct OldItem {
            int mId;                 // +0x00
            unsigned short mNum;     // +0x04
            unsigned short mOrder;   // +0x06
            int mFlags;              // +0x08
        };

        void fn_803BB584();        // 0x803BB584: saves the inventory
        void fn_803BC2D4();        // 0x803BC2D4: loads it
        // 0x803BD0FC, 0x803BD22C: an armor and a weapon of a member; false if the character is no member
        bool fn_803BD0FC(MP::EquipData& data, int charaId, int slot) const;
        bool fn_803BD22C(MP::WeaponData& data, int charaId, int slot) const;
        int fn_803BD2B0(int itemId, int num);  // 0x803BD2B0: adds an item, 0 if there is no room
        int fn_803BD49C(int itemId) const;     // 0x803BD49C: number of an item with all its upgrades and the equipped ones
        void fn_803BD6C0(int type);            // 0x803BD6C0: type 2: takes the items away that a new game does not have

        enum { UNK94B4_NUM = 19 };

        int mMoney;                                  // +0x0000
        Inventory::UnkD380 mSavedColors[16];         // +0x0004
        OldItem mOldItems2[OLD_ITEM2_MAX];           // +0x0404, items 0x400 to 0x4FF before version 10
        Inventory::UnkD380 mColors[7];               // +0x1004
        CostumeEditParamSet mCostumeEditParams[28];  // +0x11C4
        union {
            Item mItems[ITEM_MAX];             // +0x60F4
            OldItem mOldItems[OLD_ITEM_MAX];   // before version 10
        };
        Inventory::Equipment mEquipment[7];     // +0x90F4
        unsigned short mOverflowItems[0x100];   // +0x92B4, ids of the items that could not be added, minus 100000
        signed char mPlayerTypes[UNK94B4_NUM];  // +0x94B4, Inventory::mPlayerTypes
        int mUnk94C8;                           // +0x94C8, GameTask::mUnk5744
        unsigned char mUnk94CC[0x7C];           // +0x94CC, unknown
    };
    // The settings of the player, sizeof 0xFC. The names in this record are descriptive.
    struct Unk133A8 {
        enum { MAGIC = 0xDEADBEEF, FLAG_ALWAYS_BIRDVIEW = 1 };

        Unk133A8() { memset(mUnk8C, 0, sizeof(mUnk8C)); }

        void fn_803BD79C();  // 0x803BD79C: loads them
        void Save();
        void InitNewGame(int type) {
            if (type == 2) {
                mEventUI.mEventSkipType = 1;
                mEventUI.mEventCameraControl = 1;
            }
        }

        unsigned int mMagic;                      // +0x00
        unsigned int mFlags;                      // +0x04
        SetConfig::ControllerConfig mController;  // +0x08
        SetConfig::CameraConfig mCamera;          // +0x24
        SetConfig::BattleUIConfig mBattleUI;      // +0x3C
        SetConfig::EventUIConfig mEventUI;        // +0x5C
        SetConfig::SoundConfig mSound;            // +0x78
        int mBrightness;                          // +0x88
        unsigned char mUnk8C[0x70];               // +0x8C, unknown
    };

    GameSaveData();  // 0x803BDB60

    void fn_803BDEE4();        // 0x803BDEE4: saves the game
    void fn_803BE550();        // 0x803BE550: sets the checksum
    void fn_803BE590();        // 0x803BE590: loads what does not depend on the scene
    void fn_803BE670();  // 0x803BE670: loads the state of the map
    void fn_803BE6B8();  // 0x803BE6B8: loads the characters and the gimmicks
    void fn_803BE850();        // 0x803BE850: empty
    int fn_803BE854() const;   // 0x803BE854: is the checksum wrong; 0 before version 12

    // Checksum of everything before mCrc.
    unsigned int CalcCrc() const;

    Unk539C* GetStatusInfo() { return &mStatusInfo; }        // 0x804D6140, weak, the name is descriptive
    Unk9E60* GetInventoryInfo() { return &mInventoryInfo; }  // inlined in 0x804E46E4

    // Inlined in 0x803BDEE4, the name is descriptive.
    void InitNewGame(int type) {
        mMap.fn_803BA120(type);
        mPlayerInfo.InitNewGame(type);
        mStatusInfo.InitNewGame(type);
        mEnemyInfo.InitNewGame(type);
        mGimmickInfo.InitNewGame(type);
        mInventoryInfo.fn_803BD6C0(type);
        mConfigInfo.InitNewGame(type);
    }

    int mIsSaved;                    // +0x0000, 1 when the game was saved
    MapInfo mMap;                    // +0x0004
    Unk4F5C mPlayerInfo;             // +0x4F5C
    Unk539C mStatusInfo;             // +0x539C
    Unk6360 mEnemyInfo;              // +0x6360
    Unk6E60 mGimmickInfo;            // +0x6E60
    Unk9E60 mInventoryInfo;          // +0x9E60
    Unk133A8 mConfigInfo;            // +0x133A8
    unsigned int mCrc;               // +0x134A4
};

#endif  // GAMESAVEDATA_H
