#pragma once
#ifndef UNK800EFB78_H
#define UNK800EFB78_H

#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Xsca.h"
#include "db/BattleEffSe.h"

// The files of one record of battle_eff_se_table.csv, sizeof 0x48. The type name is unknown.
struct Unk800EFB78 {
    Unk800EFB78() : mData(0), mLoaded(0) {}  // 0x800EF6BC

    void fn_800EF3EC();  // 0x800EF3EC: requests the files

    // The next two are inlined in 0x800EFA18 and 0x800EF91C, the names are descriptive.
    void Release() {
        if (mLoaded != 0) {
            mLoaded = 0;
            mUnk04.Destroy();
            mUnk10.Destroy();
            mUnk1C.Destroy();
            mUnk28.Destroy();
            mUnk34.Release();
            mUnk3C.Release();
        }
    }
    bool IsLoading() {
        if (mUnk04.IsLoading()) {
            return true;
        }
        if (mUnk10.IsLoading()) {
            return true;
        }
        if (mUnk1C.IsLoading()) {
            return true;
        }
        if (mUnk28.IsLoading()) {
            return true;
        }
        if (mUnk34.IsLoading()) {
            return true;
        }
        return mUnk3C.IsLoading();
    }

    const BattleEffSe* mData;  // +0x00
    atn::EfpFile mUnk04;       // +0x04, from BattleEffSe::mUnk004
    atn::EfpFile mUnk10;       // +0x10, from BattleEffSe::mUnk024
    atn::EffFile mUnk1C;       // +0x1C, from BattleEffSe::mUnk044, effect of a bullet
    atn::EfpFile mUnk28;       // +0x28, from BattleEffSe::mUnk064
    atn::LH_Xsca mUnk34;       // +0x34, from BattleEffSe::mUnk0E4, camera of a special attack
    atn::LH_Xsca mUnk3C;       // +0x3C, from BattleEffSe::mUnk104, camera of a special attack
    int mLoaded;               // +0x44
};

// id is BattleEffSe::mId, for example SkillBase::mUnkB0. All of them return 0 without a record; those for files also
// while the file is loading or if there is none.
extern "C" {
void fn_800EF588(int mapType, int mapId);     // creates the table and requests the files for the map
void fn_800EF8DC();                           // deletes the table
int fn_800EF91C();                            // are files of the table loading
void fn_800EFA18(int mapType, int mapId);     // releases and requests files for another map
Unk800EFB78* fn_800EFB78(int id);
const atn::EfpFile* fn_800EFBC4(int id);      // mUnk04
const atn::EfpFile* fn_800EFC64(int id);      // mUnk10
const atn::EffFile* fn_800EFD04(int id);      // mUnk1C
const atn::EfpFile* fn_800EFDA0(int id);      // mUnk28
const char* fn_800EFE3C(int id);              // BattleEffSe::mUnk084, name of a sound
const char* fn_800EFEA0(int id);              // BattleEffSe::mUnk0A4
const char* fn_800EFF04(int id);              // BattleEffSe::mUnk0C4, name of the sound of a shot
}

#endif  // UNK800EFB78_H
