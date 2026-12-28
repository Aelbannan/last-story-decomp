// The files of battle_eff_se_table.csv. The class name BattleEffSe is in LastWorld_tools.rso
// (GetApplyEfp__11BattleEffSeFi), and the file stands between BattleCharaTask.cpp and BattleResult.cpp in the link
// order, where that name belongs.
#include "BattleEffSe.h"

#include <stdio.h>
#include <string.h>

#include "MemoryTag.h"

static BattleEffSeFiles* sFiles;  // 0x8087F030, name descriptive: the files
static unsigned int sFileNum;  // 0x8087F034, name descriptive: number of elements
static int sMapType = 2;       // 0x8087D968, name descriptive: map type
static int sMapId;           // 0x8087F038, name descriptive: map id

void BattleEffSeFiles::LoadRequest() {
    if (mLoaded != 0) {
        return;
    }
    mLoaded = 1;

    const char* name04 = mData->mApplyEfp;
    if (strcmp(name04, "") != 0) {
        mApplyEfp.LoadRequest(name04);
    }
    const char* name10 = mData->mLoopEfp;
    if (strcmp(name10, "") != 0) {
        mLoopEfp.LoadRequest(name10);
    }
    const char* name1C = mData->mBulletEff;
    if (strcmp(name1C, "") != 0) {
        mBulletEff.LoadRequest(name1C);
    }
    const char* name28 = mData->mExplodeEfp;
    if (strcmp(name28, "") != 0) {
        mExplodeEfp.LoadRequest(name28);
    }
    const char* name34 = mData->mCamera0;
    if (strcmp(name34, "") != 0) {
        char path[256];
        sprintf(path, "/camera/battle/%s.xsca", name34);
        mCamera0.LoadRequest(path);
    }
    const char* name3C = mData->mCamera1;
    if (strcmp(name3C, "") != 0) {
        char path[256];
        sprintf(path, "/camera/battle/%s.xsca", name3C);
        mCamera1.LoadRequest(path);
    }
}

void CreateBattleEffSe(int mapType, int mapId) {
    if (sFiles != 0) {
        delete[] sFiles;
        sFiles = 0;
        sFileNum = 0;
    }
    sMapType = mapType;
    sMapId = mapId;
    sFileNum = GetBattleEffSeNum();
    sFiles = new (MEMORY_TAG_1, "", "", 0) BattleEffSeFiles[sFileNum];
    for (unsigned int i = 0; i < sFileNum; i++) {
        BattleEffSeFiles& file = sFiles[i];
        file.mData = GetBattleEffSeByIndex(i);
        if (sMapType == 1 && file.mData->mUsedInTown == 0) {
            continue;
        }
        if (sMapType == 2 && sMapId < 255 && !IsEffSeOfMap(file.mData, sMapId)) {
            continue;
        }
        file.LoadRequest();
    }
}

void DeleteBattleEffSe() {
    if (sFiles != 0) {
        delete[] sFiles;
        sFiles = 0;
        sFileNum = 0;
    }
}

int IsLoadingBattleEffSe() {
    for (unsigned int i = 0; i < sFileNum; i++) {
        BattleEffSeFiles& file = sFiles[i];
        if (file.IsLoading()) {
            return 1;
        }
    }
    return 0;
}

void ChangeBattleEffSeMap(int mapType, int mapId) {
    if (sMapType == mapType && sMapId == mapId) {
        return;
    }
    if (sMapType == mapType && sMapType == 1) {
        return;
    }
    sMapType = mapType;
    sMapId = mapId;
    for (unsigned int i = 0; i < sFileNum; i++) {
        BattleEffSeFiles& file = sFiles[i];
        if (sMapType == 1) {
            if (file.mData->mUsedInTown == 0) {
                file.Release();
            }
        } else if (sMapId < 255 && !IsEffSeOfMap(file.mData, sMapId)) {
            file.Release();
        } else {
            file.LoadRequest();
        }
    }
}

BattleEffSeFiles* FindBattleEffSe(int id) {
    for (unsigned int i = 0; i < sFileNum; i++) {
        if (id == sFiles[i].mData->mId) {
            return &sFiles[i];
        }
    }
    return 0;
}

const atn::EfpFile* BattleEffSe::GetApplyEfp(int id) {
    BattleEffSeFiles* file = FindBattleEffSe(id);
    if (file != 0 && !file->mApplyEfp.IsLoading() && file->mApplyEfp.mHandle.GetName() != 0) {
        return &file->mApplyEfp;
    }
    return 0;
}

const atn::EfpFile* BattleEffSe::GetLoopEfp(int id) {
    BattleEffSeFiles* file = FindBattleEffSe(id);
    if (file != 0 && !file->mLoopEfp.IsLoading() && file->mLoopEfp.mHandle.GetName() != 0) {
        return &file->mLoopEfp;
    }
    return 0;
}

const atn::EffFile* BattleEffSe::GetBulletEff(int id) {
    BattleEffSeFiles* file = FindBattleEffSe(id);
    if (file != 0 && !file->mBulletEff.IsLoading() && file->mBulletEff.mField00 != 0) {
        return &file->mBulletEff;
    }
    return 0;
}

const atn::EfpFile* BattleEffSe::GetExplodeEfp(int id) {
    BattleEffSeFiles* file = FindBattleEffSe(id);
    if (file != 0 && !file->mExplodeEfp.IsLoading() && file->mExplodeEfp.mField00 != 0) {
        return &file->mExplodeEfp;
    }
    return 0;
}

const char* GetApplySe(int id) {
    BattleEffSeFiles* file = FindBattleEffSe(id);
    if (file != 0) {
        return file->mData->mApplySe;
    }
    return 0;
}

const char* GetLoopSe(int id) {
    BattleEffSeFiles* file = FindBattleEffSe(id);
    if (file != 0) {
        return file->mData->mLoopSe;
    }
    return 0;
}

const char* GetShotSe(int id) {
    BattleEffSeFiles* file = FindBattleEffSe(id);
    if (file != 0) {
        return file->mData->mBulletSe;
    }
    return 0;
}
