#pragma once
#ifndef DB_LEVELEQUIP_H
#define DB_LEVELEQUIP_H

// Record of /boot/level_equip_table.csv, the equipment for tests by level, sizeof 0x24. The name is descriptive.
struct LevelEquip {
    int mWeaponIds[2];    // +0x00
    int mArmorIds[2][3];  // +0x08
    int mCrossbowId;      // +0x20
};

extern "C" {
void fn_8021414C();                                  // reads the file
// Probably db::GetLevelWeaponIdByLevel, GetLevelArmorIdByLevel and GetLevelCrossbowIdByLevel.
int fn_80214394(int level, int type);                // 0 if there is none
int fn_802143EC(int level, int type, int part);      // 0 if there is none
int fn_8021446C(int level, int type);                // the type is not used
}

#endif  // DB_LEVELEQUIP_H
