#pragma once
#ifndef INVENTORY_H
#define INVENTORY_H

#include <string.h>

#include "CharaStatus.h"
#include "atn/LH_Binary.h"
#include "atn/Vector4.h"
#include "atn/static_vector.h"
#include "db/EquipParam.h"
#include "db/Item.h"

class CharaTask;
class PlayerTask;

extern "C" int fn_8021150C(int id);  // index of an item, -1 if there is none

// Items, equipment and saved state of the party, sizeof 0xDFC4. The class name and the two method names are in
// LastWorld_tools.rso; member names are descriptive.
class Inventory {
public:
    enum { ITEM_MAX = 0x600, PARTY_MAX = 7 };

    // One owned item, sizeof 0x10; the type name is unknown.
    struct ItemStruct {
        ItemStruct() : mId(0), mNum(0), mOrder(0), mFlags(0) {}

        int mId;                // +0x00, -1: no item
        int mNum;               // +0x04
        unsigned short mOrder;  // +0x08, 0 for the item that came last
        unsigned int mFlags;    // +0x0C, 1: another table of upgrade rates (0x804439FC)
    };

    // Growth of a member, sizeof 0x7C, filled by 0x8013354C. The same members as CharaStatusBase +0x1A8 to +0x224,
    // which is cleared as one block too. The name is descriptive.
    struct Growth {
        Growth() { memset(this, 0, sizeof(*this)); }

        // Inlined in 0x80449ABC.
        Growth& operator+=(const Growth& other) {
            mUnk00 += other.mUnk00;
            mUnk04 += other.mUnk04;
            mUnk08 += other.mUnk08;
            mUnk0C += other.mUnk0C;
            mUnk10 += other.mUnk10;
            mUnk14 += other.mUnk14;
            mUnk18 += other.mUnk18;
            mUnk1C += other.mUnk1C;
            mUnk20 += other.mUnk20;
            for (int i = 0; i < 4; i++) {
                mUnk44[i] |= other.mUnk44[i];
            }
            return *this;
        }

        int mUnk00;               // +0x00
        int mUnk04;               // +0x04
        float mUnk08;             // +0x08
        float mUnk0C;             // +0x0C
        float mUnk10;             // +0x10
        float mUnk14;             // +0x14
        float mUnk18;             // +0x18
        float mUnk1C;             // +0x1C
        int mUnk20;               // +0x20
        int mUnk24[8];            // +0x24
        unsigned int mUnk44[4];   // +0x44, one bit for every number of a db::SkillGrowth
        unsigned int mUnk54[10];  // +0x54
    };

    // What one member has got, sizeof 0x90. Filled by 0x80449ABC.
    struct Unk6020 {
        Unk6020() : mPlayer(0), mUnk80(0), mUnk84(0), mUnk88(0), mUnk8C(0) {}

        PlayerTask* mPlayer;  // +0x00
        Growth mGrowth;       // +0x04
        int mUnk80;           // +0x80, share of mUnk6014
        int mUnk84;           // +0x84, share of mUnk6018
        int mUnk88;           // +0x88, sum of both
        int mUnk8C;           // +0x8C, result of 0x8013354C
    };

    // Something that 0x80445130 can draw, sizeof 0x0C. The names are descriptive.
    struct Candidate {
        Candidate(int id = 0, short num = 1, short rate = 10, const void* param = 0)
            : mId(id), mNum(num), mRate(rate), mParam(param) {}

        int mId;             // +0x00
        short mNum;          // +0x04
        short mRate;         // +0x06, share of the sum of all rates
        const void* mParam;  // +0x08, db::Item, ArmsParam or EquipParam, which have no common base class
    };
    typedef atn::static_vector<Candidate, 384> CandidateList;

    // Equipment of one member: armor by EquipParam::mCategory and two weapons, sizeof 0x40.
    struct Equipment {
        struct Slot {
            int mNumber;  // +0x00, EquipParam::mNumber or ArmsParam::mNumber, -1: empty
            int mUnk04;   // +0x04, colour or order; the constructor counts it up
        };

        Slot mArmor[4];   // +0x00
        Slot mWeapon[4];  // +0x20, 0x80444564 reads the first two
    };

    // sizeof 0x40, eight numbers and eight more. db 0x8020C000 has the first values.
    struct UnkD380 {
        UnkD380() {
            for (int i = 0; i < 8; i++) {
                mUnk00[i] = -1;
            }
            memset(mUnk20, 0, sizeof(mUnk20));
        }

        int mUnk00[8];
        int mUnk20[8];
    };

    // State of a scene, sizeof 0x2D4.
    class Unk8450 {
    public:
        Unk8450();   // 0x803BB3C0
        ~Unk8450();  // 0x80119ECC

    private:
        // sizeof 0x14
        struct Entry {
            short mUnk00;  // +0x00, -1
            short mUnk02;  // +0x02, 0
            float mUnk04;  // +0x04, -1
            float mUnk08;  // +0x08, 1
            float mUnk0C;  // +0x0C, 1
            float mUnk10;  // +0x10, -1
        };

    public:
        // sizeof 0x2C8, 0x8044D034 returns a pointer to it.
        struct Unk00C {
            int mUnk000;                  // +0x000, -1
            Entry mUnk004[32];            // +0x004
            int mUnk284;                  // +0x284, 0
            short mUnk288;                // +0x288, 0
            unsigned char mUnk28A[0x3E];  // +0x28A, not written by the constructor
        };

        int mUnk000[3];  // +0x000, -1
        Unk00C mUnk00C;  // +0x00C
    };

    Inventory();  // 0x80442FF4

    static void fn_80442F10();  // 0x80442F10: creates instance_
    static void fn_80442F68();  // 0x80442F68: deletes it

    int fn_8044386C();           // 0x8044386C: is mFile still loading
    void fn_804438E0(int id);    // 0x804438E0: makes the item the newest one
    // 0x804439FC: adds num items and returns the number added. force: a weapon always succeeds; upgrade: the chance of
    // a weapon comes from its upgrade; limit: never more than ten of a weapon or armor. Names descriptive.
    int fn_804439FC(int id, int num, int force, int upgrade, int* success, int limit, int newest);
    int fn_8044441C(int id, int num);              // 0x8044441C: takes up to num items away, returns the number
    int GetItemNum(int id) const;                  // 0x804444E8, -1 if there is no such item
    int fn_8044453C(int index) const;              // 0x8044453C: the same by index
    int fn_80444564(int id) const;                 // 0x80444564: the same with the equipped ones
    ItemStruct* fn_80444744(int id);               // 0x80444744
    ItemStruct* GetItemStructForIndex(int index);  // 0x80444804
    // 0x80445130: replaces the ids 10001 to 10010 by an item that is drawn from a list. Returns 0 for all other ids.
    int fn_80445130(int& id, int& num, int a);
    int fn_80445F44(CandidateList& list, int id, int num, int a);  // 0x80445F44: makes that list, 0 without an item
    // 0x80448B80: is the current map between two maps ("dg001_02", "to_dg003" or "any"). The names are descriptive.
    int fn_80448B80(const char* from, const char* to);
    int fn_80448F9C(int id) const;                 // 0x80448F9C: chance in percent to get a weapon
    // 0x80444020: gives the contents of a treasure box; index -1 draws one. player: who opens it. The other pointers
    // return the item, its number and if it could be added.
    int fn_80444020(int treasureId, int showMessage, int index, const PlayerTask* player, int force, int* itemId,
                    int* num, int* success);
    int fn_804446BC(int kind, int value) const;    // 0x804446BC: id of the item with these mUnkBC and mUnkC4, or 0
    int fn_80444828(int no) const;                 // 0x80444828: id of the item with the name db 0x8020BD3C gives
    int fn_8044493C(int no) const;                 // 0x8044493C: the same with 0x8020BD78
    int fn_80444A50(int no) const;                 // 0x80444A50: the same with 0x8020BDAC
    int fn_80444B64(int id) const;                 // 0x80444B64: cell of the item in the icon texture
    int fn_80444BE8(const db::Item* item) const;   // 0x80444BE8: the same
    int fn_80444C48() const;                       // 0x80444C48: cell of an unknown item
    atn::Vector4 fn_80444C50(int cell) const;      // 0x80444C50: texture coordinates of the cell
    // Inlined in 0x804439FC. The names are descriptive.
    unsigned int GetItemFlag(int id) const {
        int index = fn_8021150C(id);
        if (index < 0 || ITEM_MAX <= index) {
            return 0;
        }
        return mItems[index].mFlags & 1;
    }
    // Inlined in 0x804439FC, almost the same as 0x8044D404.
    void AddLostItem(int id) {
        const db::Item* item = db::GetItem(id);
        if (item != 0 && item->mUnkBC == 2 && !mUnkDB2C.full()) {
            mUnkDB2C.push_back(id);
        }
    }

    static int fn_80444CF8(wchar_t* text, int id, int num, int showName);  // 0x80444CF8: message for a found item
    static int fn_80444EFC(const PlayerTask* player);                      // 0x80444EFC: money in a treasure box
    unsigned int fn_8044909C() const;              // 0x8044909C: flags for db 0x8021E5A4
    void fn_804490E0(const db::Item* item, int no);  // 0x804490E0: uses a learned item on member no
    // 0x804491F4: calculates two rewards from a level. rate multiplies both, base is added to the first. The names
    // are descriptive.
    static void fn_804491F4(int& first, int& second, int level, int num, int base, float rate);
    // 0x80449448: changes them by the difference between the level of a member and another level.
    static void fn_80449448(int& first, int& second, int playerLevel, int level);
    // 0x80449A18: adds the rewards to mUnk6014 and mUnk6018
    void fn_80449A18(const CharaTask* attacker, int level, int num, int base, float rate);
    void fn_80449ABC(const CharaTask* attacker, int level);  // 0x80449ABC: gives them to the players

    void fn_8044D028();                       // 0x8044D028: clears mUnk601C
    Unk8450::Unk00C* fn_8044D034(int index);  // 0x8044D034: from mUnk8450, 0 if there is none
    // The equipment of a member, by the id of the character or by the number no of the member.
    void fn_8044D060(int slot, int number, int a, int charaId);      // 0x8044D060: sets an armor
    void fn_8044D0DC(int slot, int number, int a, int no);           // 0x8044D0DC: the same
    void fn_8044D104(int slot, int number, int color, int charaId);  // 0x8044D104: sets a weapon
    void fn_8044D184(int slot, int number, int color, int no);       // 0x8044D184: the same
    int fn_8044D1A4(int slot, int charaId) const;  // 0x8044D1A4: Slot::mUnk04 of an armor, -1 for another character
    int fn_8044D208(int slot, int charaId);        // 0x8044D208: number of an armor
    int fn_8044D3A0(int slot, int charaId) const;  // 0x8044D3A0: number of a weapon
    // The items that could not be added.
    void fn_8044D404(const int& id);        // 0x8044D404: adds one if it is a weapon
    void fn_8044D490(int index);            // 0x8044D490: removes one
    void fn_8044D4F0();                     // 0x8044D4F0: removes all
    int fn_8044D500(int index) const;       // 0x8044D500: id of one, -1 if there is none
    int fn_8044D530(int index) const;       // 0x8044D530: the same
    int fn_8044D560() const;                // 0x8044D560: their number
    void fn_8044D56C(int index);            // 0x8044D56C: gets one back
    void fn_8044D678(int money);            // 0x8044D678: adds money
    void fn_8044D6AC(int money);            // 0x8044D6AC: takes money
    void fn_8044D6E0(int money);            // 0x8044D6E0: sets the money



    static Inventory* instance_;  // 0x8087F4F0

    ItemStruct mItems[ITEM_MAX];                  // +0x0000
    int mMoney;                                   // +0x6000, 1000 at the start, at most 999999
    int mUnk6004[2];                              // +0x6004
    int mUnk600C[2];                              // +0x600C
    int mUnk6014;                                 // +0x6014
    int mUnk6018;                                 // +0x6018
    atn::static_vector<Unk6020, 8> mUnk601C;      // +0x601C
    int mUnk64A0[19];                             // +0x64A0, 0 to 18
    CharaStatus mStatus[PARTY_MAX];               // +0x64EC
    Equipment mEquipment[PARTY_MAX];              // +0x8290
    Unk8450 mUnk8450[28];                         // +0x8450
    UnkD380 mUnkD380[PARTY_MAX];                  // +0xD380
    UnkD380 mUnkD540[16];                         // +0xD540
    UnkD380 mUnkD940[PARTY_MAX];                  // +0xD940
    atn::LH_Binary mFile;                         // +0xDB00
    int mUnkDB08;                                 // +0xDB08, 1 when mFile is not needed any more
    int mUnkDB0C;                                 // +0xDB0C
    int mUnkDB10;                                 // +0xDB10
    int mUnkDB14;                                 // +0xDB14, the next three are set
    int mMapType;                                 // +0xDB18, for db::GetChapterTable
    int mMapNo;                                   // +0xDB1C
    int mUnkDB20;                                 // +0xDB20
    int mUnkDB24;                                 // +0xDB24
    int mUnkDB28;                                 // +0xDB28
    atn::static_vector<int, 256> mUnkDB2C;        // +0xDB2C, items that could not be added
    Unk6020 mUnkDF30;                             // +0xDF30
    int mUnkDFC0;                                 // +0xDFC0
};

#endif  // INVENTORY_H
