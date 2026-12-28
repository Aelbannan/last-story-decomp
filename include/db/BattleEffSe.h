#pragma once
#ifndef DB_BATTLEEFFSE_H
#define DB_BATTLEEFFSE_H

namespace db {

// Record of battle_eff_se_table.csv, sizeof 0x12C. Parser 0x802078C4. The name is descriptive.
struct BattleEffSe {
    int mId;                    // +0x000
    char mApplyEfp[0x20];       // +0x004, see BattleEffSe::GetApplyEfp
    char mLoopEfp[0x20];        // +0x024, see BattleEffSe::GetLoopEfp
    char mBulletEff[0x20];      // +0x044, see BattleEffSe::GetBulletEff
    char mExplodeEfp[0x20];     // +0x064, see BattleEffSe::GetExplodeEfp
    char mApplySe[0x20];        // +0x084
    char mLoopSe[0x20];         // +0x0A4
    char mBulletSe[0x20];       // +0x0C4
    char mCamera0[0x20];        // +0x0E4
    char mCamera1[0x20];        // +0x104
    int mUsedInTown;            // +0x124
    unsigned char mMapNos[4];   // +0x128, one column "a|b|c|d": the numbers it counts for, all if they are 0
};

}  // namespace db

void LoadBattleEffSe();                                         // 0x802078C4, name descriptive: reads /boot/battle_eff_se_table.csv
int GetBattleEffSeNum();                                        // 0x80207C00, name descriptive: number of records
const db::BattleEffSe* GetBattleEffSeByIndex(int index);        // 0x80207C08, name descriptive: 0 if there is none
int IsEffSeOfMap(const db::BattleEffSe* record, int number);    // 0x80207C34, name descriptive: does the record count for the number

#endif  // DB_BATTLEEFFSE_H
