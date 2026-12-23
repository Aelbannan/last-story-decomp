#include "MP/Table.h"

#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "GameSaveData.h"
#include "MP/Manager2.h"
#include "MP/SaveLoad.h"
#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/Csv.h"
#include "atn/Font.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/VoiceLength.h"


namespace MP {

void ItemTable::fn_805061CC(const char* data, unsigned int size) {
    atn::Csv csv(data, size);
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (*cell == ';' || strcmp(cell, "begin") != 0) {
            continue;
        }
        cell = csv.GetNextCell();
        if (strcmp(cell, "PVP") == 0) {
            int rank = 0;
            while (csv.NextLine()) {
                cell = csv.GetNextCell();
                if (*cell == ';') {
                    continue;
                }
                if (strcmp(cell, "end") == 0 || rank >= 6) {
                    break;
                }
                while (true) {
                    int no = atoi(csv.GetNextCell());
                    if (no <= 0 || mPvp[rank].full()) {
                        break;
                    }
                    mPvp[rank].push_back(no);
                }
                rank++;
            }
        } else if (strcmp(cell, "RAID") == 0) {
            int rank = 0;
            while (csv.NextLine()) {
                cell = csv.GetNextCell();
                if (*cell == ';') {
                    continue;
                }
                if (strcmp(cell, "end") == 0 || rank >= 6) {
                    break;
                }
                while (true) {
                    int no = atoi(csv.GetNextCell());
                    if (no <= 0 || mRaid[rank].full()) {
                        break;
                    }
                    mRaid[rank].push_back(no);
                }
                rank++;
            }
        } else {
            Group group;
            group.mNo = atoi(cell);
            int index = 0;
            while (csv.NextLine()) {
                cell = csv.GetNextCell();
                if (*cell == ';') {
                    continue;
                }
                if (strcmp(cell, "end") == 0 || index >= 32) {
                    break;
                }
                group.mItemIds[index] = atoi(csv.GetNextCell());
                group.mWeights[index] = atoi(csv.GetNextCell());
                if (group.mWeights[index] <= 0) {
                    group.mWeights[index] = 10;
                }
                index++;
            }
            mGroups.push_back(group);
        }
    }
}

const ItemTable::Group* ItemTable::fn_80506530(int no) const {
    return Find(no);
}

// Items of a group in random order.
static int fn_80506C14(atn::static_vector<int, 16>& order, const ItemTable::Group* group);

int ItemTable::fn_80506560(int mode, int index, int rank) const {
    const GameSaveData* save = lbl_8087F610->mSaveLoad->mUnk48;
    if (mode == 0 || mode == 1) {
        int no = 0;
        const Group* group = Find(mPvp[rank][no]);
        while (group != 0) {
            atn::static_vector<int, 16> order;
            fn_80506C14(order, group);
            for (unsigned int i = 0; i < order.size(); i++) {
                if (save != 0) {
                    int id = order[i];
                    int num = save->mUnk9E60.fn_803BD49C(id);
                    if (db::IsWeaponItemId(id)) {
                        for (int level = id + 1; level <= id + 4; level++) {
                            num += save->mUnk9E60.fn_803BD49C(level);
                        }
                    }
                    if (num <= 0) {
                        return order[i];
                    }
                }
            }
            no++;
            if (no >= mPvp[rank].size()) {
                break;
            }
            group = Find(mPvp[rank][no]);
        }

        group = Find(mPvp[rank][mPvp[rank].size() - 1]);
        int num = 0;
        for (int i = 0; i < 32; i++) {
            if (group->mItemIds[i] > 0) {
                num++;
            }
        }
        if (num > 0) {
            return group->mItemIds[rand() % num];
        }
    } else if (rank == 0) {
        int no = 0;
        const Group* group = Find(mRaid[index][no]);
        while (group != 0) {
            atn::static_vector<int, 16> order;
            fn_80506C14(order, group);
            for (unsigned int i = 0; i < order.size(); i++) {
                if (save != 0) {
                    int id = order[i];
                    int num = save->mUnk9E60.fn_803BD49C(id);
                    if (db::IsWeaponItemId(id)) {
                        for (int level = id + 1; level <= id + 4; level++) {
                            num += save->mUnk9E60.fn_803BD49C(level);
                        }
                    }
                    if (num <= 0) {
                        return order[i];
                    }
                }
            }
            no++;
            if (no >= mRaid[index].size() - 1) {
                break;
            }
            group = Find(mRaid[index][no]);
        }

        atn::static_vector<int, 64> items;
        group = Find(mRaid[index][mRaid[index].size() - 1]);
        for (int i = 0; i < 32; i++) {
            int id = group->mItemIds[i];
            if (id > 0) {
                for (int j = 0; j < 9; j++) {
                    items.push_back(id);
                }
            }
        }

        // The last list opens when everything in the other ones has been won.
        bool complete = true;
        for (int i = 0; i < 5; i++) {
            const Group* other = Find(mRaid[i][0]);
            int missing = 0;
            for (int j = 0; j < 32; j++) {
                int id = other->mItemIds[j];
                if (id > 0) {
                    int num = save->mUnk9E60.fn_803BD49C(id);
                    if (db::IsWeaponItemId(id)) {
                        for (int level = id + 1; level <= id + 6; level++) {
                            num += save->mUnk9E60.fn_803BD49C(level);
                        }
                    }
                    if (num <= 0) {
                        missing++;
                    }
                }
            }
            if (missing > 0) {
                complete = false;
                break;
            }
        }
        if (complete) {
            const Group* last = Find(mRaid[5][0]);
            for (int i = 0; i < 32; i++) {
                int id = last->mItemIds[i];
                if (id > 0) {
                    int num = save->mUnk9E60.fn_803BD49C(id);
                    if (db::IsWeaponItemId(id)) {
                        for (int level = id + 1; level <= id + 4; level++) {
                            num += save->mUnk9E60.fn_803BD49C(level);
                        }
                    }
                    if (num <= 0) {
                        items.push_back(id);
                    }
                }
            }
        }
        if (!items.empty()) {
            return items[rand() % items.size()];
        }
    }
    return 0;
}

static int fn_80506C14(atn::static_vector<int, 16>& order, const ItemTable::Group* group) {
    atn::static_vector<int, 16> items;
    for (int i = 0; i < 32; i++) {
        if (group->mItemIds[i] <= 0) {
            break;
        }
        if (!items.full()) {
            items.push_back(group->mItemIds[i]);
        }
    }
    if (items.empty()) {
        return 0;
    }
    order.clear();
    unsigned int num = items.size();
    for (unsigned int i = 0; i < num; i++) {
        unsigned int index = rand() % items.size();
        if (!order.full()) {
            order.push_back(items[index]);
        }
        items.erase(&items[index]);
    }
    return 1;
}

void PlayMessageTable::fn_80506D98(const char* data, unsigned int size) {
    atn::CsvU csv((const wchar_t*)data, size / sizeof(wchar_t));

    int length = 0;
    while (csv.NextLine()) {
        if (*csv.GetNextCell() != 0) {
            continue;
        }
        csv.GetNextCell();
        int category = atn::atoi(csv.GetNextCell()) - 1;
        if (0 > category || CATEGORY_ALL <= category) {
            continue;
        }
        length += wcslen(csv.GetNextCell()) + 1;
    }
    mText = new (MEMORY_TAG_1, "", "", 0) wchar_t[length];

    csv.SetData((const wchar_t*)data, size / sizeof(wchar_t));
    int position = 0;
    while (csv.NextLine()) {
        if (*csv.GetNextCell() != 0) {
            continue;
        }
        PlayMessage voice;
        char name[0x100];
        atn::Font::GetInstance()->ConvertSjis(name, csv.GetNextCell(), sizeof(name));
        voice.mSound = atn::AudioDevice::GetInstance()->fn_80049B74(name);
        int category = atn::atoi(csv.GetNextCell()) - 1;
        voice.mInfo.mSpeaker = category;
        if (0 > category || CATEGORY_ALL <= category) {
            continue;
        }
        const wchar_t* text = csv.GetNextCell();
        atn::swprintf(&mText[position], L"%s", text);
        voice.mText.mText = &mText[position];
        position += wcslen(text) + 1;
        voice.mInfo.mGroups = 0;
        for (int i = 0; i < CHARA_NUM; i++) {
            if (*csv.GetNextCell() != 0) {
                voice.mInfo.mGroups |= 1 << i;
            }
        }
        voice.mInfo.mUnk00 = atn::atoi(csv.GetNextCell());
        voice.mCharaId = fn_80209184(csv.GetNextCell());
        voice.mTime = fn_8021F3E8(name);
        mMessages[category].push_back(voice);
    }
}

void RankMarkTable::fn_80507314(const char* data, unsigned int size) {
    atn::Csv csv(data, size);
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (*cell == ';' || strcmp(cell, "begin") != 0) {
            continue;
        }
        cell = csv.GetNextCell();
        if (strcmp(cell, "title") == 0) {
            int num = atoi(csv.GetNextCell());
            mRanks.Create(num);
            while (csv.NextLine()) {
                cell = csv.GetNextCell();
                if (*cell == ';') {
                    continue;
                }
                if (strcmp(cell, "end") == 0) {
                    break;
                }
                int no = atoi(csv.GetNextCell()) - 1;
                if (no >= num) {
                    break;
                }
                Rank& rank = mRanks[no];
                rank.mNo = no;
                rank.mPoint = atoi(csv.GetNextCell());
                rank.mUnk0C = atoi(csv.GetNextCell());
                rank.mUnk10 = atoi(csv.GetNextCell());
            }
            for (unsigned int i = 0; i < mRanks.size(); i++) {
                Rank& rank = mRanks[i];
                if (i + 1 < mRanks.size()) {
                    rank.mRange = mRanks[i + 1].mPoint - rank.mPoint;
                } else {
                    rank.mRange = 0;
                }
            }
        } else if (strcmp(cell, "point") == 0) {
            int index = 0;
            while (csv.NextLine()) {
                cell = csv.GetNextCell();
                if (*cell == ';') {
                    continue;
                }
                if (strcmp(cell, "end") == 0) {
                    break;
                }
                csv.GetNextCell();
                for (int i = 2; i >= 0; i--) {
                    mPoints[index][i] = atoi(csv.GetNextCell());
                }
                index++;
            }
        }
    }
}

const RankMarkTable::Rank* RankMarkTable::fn_805075C8(int point) const {
    for (unsigned int i = 0; i < mRanks.size() - 1; i++) {
        const Rank& rank = mRanks[i];
        if (point < rank.mPoint) {
            return &rank;
        }
    }
    return &mRanks[mRanks.size() - 1];
}

const RankMarkTable::Rank* RankMarkTable::fn_80507614(int point) const {
    const Rank* rank = 0;
    for (unsigned int i = 0; i < mRanks.size() - 1; i++) {
        if (point < mRanks[i].mPoint) {
            break;
        }
        rank = &mRanks[i];
    }
    return rank;
}

int RankMarkTable::fn_80507658(int before, int after) const {
    const Rank* rankBefore = fn_805075C8(before);
    const Rank* rankAfter = fn_805075C8(after);
    return rankBefore != 0 && rankAfter != 0 && rankBefore != rankAfter;
}


int RankMarkTable::fn_805076FC(int mode, int index, int place) const {
    int column = MIN(MAX(place, 0), 2);
    if (mode == 0 || mode == 1) {
        return mPoints[0][column];
    }
    if (mode == 2) {
        return mPoints[index + 5][column];
    }
    return 0;
}

int RankMarkTable::fn_80507768(int point) const {
    return MIN(MAX(point, 0), 99999);
}

}  // namespace MP
