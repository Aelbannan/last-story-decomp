// The files of battle_eff_se_table.csv. The class name BattleEffSe is in LastWorld_tools.rso
// (GetApplyEfp__11BattleEffSeFi), and the file stands between BattleCharaTask.cpp and BattleResult.cpp in the link
// order, where that name belongs.
#include "BattleEffSe.h"

#include <stdio.h>
#include <string.h>

#include "MemoryTag.h"

static BattleEffSeFiles* sUnk8087F030;
static unsigned int sUnk8087F034;  // number of elements
static int sUnk8087D968 = 2;       // map type
static int sUnk8087F038;           // map id

void BattleEffSeFiles::fn_800EF3EC() {
    if (mLoaded != 0) {
        return;
    }
    mLoaded = 1;

    const char* name04 = mData->mUnk004;
    if (strcmp(name04, "") != 0) {
        mUnk04.LoadRequest(name04);
    }
    const char* name10 = mData->mUnk024;
    if (strcmp(name10, "") != 0) {
        mUnk10.LoadRequest(name10);
    }
    const char* name1C = mData->mUnk044;
    if (strcmp(name1C, "") != 0) {
        mUnk1C.LoadRequest(name1C);
    }
    const char* name28 = mData->mUnk064;
    if (strcmp(name28, "") != 0) {
        mUnk28.LoadRequest(name28);
    }
    const char* name34 = mData->mUnk0E4;
    if (strcmp(name34, "") != 0) {
        char path[256];
        sprintf(path, "/camera/battle/%s.xsca", name34);
        mUnk34.VFunc01(path);
    }
    const char* name3C = mData->mUnk104;
    if (strcmp(name3C, "") != 0) {
        char path[256];
        sprintf(path, "/camera/battle/%s.xsca", name3C);
        mUnk3C.VFunc01(path);
    }
}

void fn_800EF588(int mapType, int mapId) {
    if (sUnk8087F030 != 0) {
        delete[] sUnk8087F030;
        sUnk8087F030 = 0;
        sUnk8087F034 = 0;
    }
    sUnk8087D968 = mapType;
    sUnk8087F038 = mapId;
    sUnk8087F034 = fn_80207C00();
    sUnk8087F030 = new (MEMORY_TAG_1, "", "", 0) BattleEffSeFiles[sUnk8087F034];
    for (unsigned int i = 0; i < sUnk8087F034; i++) {
        BattleEffSeFiles& file = sUnk8087F030[i];
        file.mData = fn_80207C08(i);
        if (sUnk8087D968 == 1 && file.mData->mUnk124 == 0) {
            continue;
        }
        if (sUnk8087D968 == 2 && sUnk8087F038 < 255 && !fn_80207C34(file.mData, sUnk8087F038)) {
            continue;
        }
        file.fn_800EF3EC();
    }
}

void fn_800EF8DC() {
    if (sUnk8087F030 != 0) {
        delete[] sUnk8087F030;
        sUnk8087F030 = 0;
        sUnk8087F034 = 0;
    }
}

int fn_800EF91C() {
    for (unsigned int i = 0; i < sUnk8087F034; i++) {
        BattleEffSeFiles& file = sUnk8087F030[i];
        if (file.IsLoading()) {
            return 1;
        }
    }
    return 0;
}

void fn_800EFA18(int mapType, int mapId) {
    if (sUnk8087D968 == mapType && sUnk8087F038 == mapId) {
        return;
    }
    if (sUnk8087D968 == mapType && sUnk8087D968 == 1) {
        return;
    }
    sUnk8087D968 = mapType;
    sUnk8087F038 = mapId;
    for (unsigned int i = 0; i < sUnk8087F034; i++) {
        BattleEffSeFiles& file = sUnk8087F030[i];
        if (sUnk8087D968 == 1) {
            if (file.mData->mUnk124 == 0) {
                file.Release();
            }
        } else if (sUnk8087F038 < 255 && !fn_80207C34(file.mData, sUnk8087F038)) {
            file.Release();
        } else {
            file.fn_800EF3EC();
        }
    }
}

BattleEffSeFiles* fn_800EFB78(int id) {
    for (unsigned int i = 0; i < sUnk8087F034; i++) {
        if (id == sUnk8087F030[i].mData->mId) {
            return &sUnk8087F030[i];
        }
    }
    return 0;
}

const atn::EfpFile* BattleEffSe::GetApplyEfp(int id) {
    BattleEffSeFiles* file = fn_800EFB78(id);
    if (file != 0 && !file->mUnk04.IsLoading() && file->mUnk04.mHandle.GetName() != 0) {
        return &file->mUnk04;
    }
    return 0;
}

const atn::EfpFile* BattleEffSe::GetLoopEfp(int id) {
    BattleEffSeFiles* file = fn_800EFB78(id);
    if (file != 0 && !file->mUnk10.IsLoading() && file->mUnk10.mHandle.GetName() != 0) {
        return &file->mUnk10;
    }
    return 0;
}

const atn::EffFile* BattleEffSe::GetBulletEff(int id) {
    BattleEffSeFiles* file = fn_800EFB78(id);
    if (file != 0 && !file->mUnk1C.IsLoading() && file->mUnk1C.mField00 != 0) {
        return &file->mUnk1C;
    }
    return 0;
}

const atn::EfpFile* BattleEffSe::GetExplodeEfp(int id) {
    BattleEffSeFiles* file = fn_800EFB78(id);
    if (file != 0 && !file->mUnk28.IsLoading() && file->mUnk28.mField00 != 0) {
        return &file->mUnk28;
    }
    return 0;
}

const char* fn_800EFE3C(int id) {
    BattleEffSeFiles* file = fn_800EFB78(id);
    if (file != 0) {
        return file->mData->mUnk084;
    }
    return 0;
}

const char* fn_800EFEA0(int id) {
    BattleEffSeFiles* file = fn_800EFB78(id);
    if (file != 0) {
        return file->mData->mUnk0A4;
    }
    return 0;
}

const char* fn_800EFF04(int id) {
    BattleEffSeFiles* file = fn_800EFB78(id);
    if (file != 0) {
        return file->mData->mUnk0C4;
    }
    return 0;
}
