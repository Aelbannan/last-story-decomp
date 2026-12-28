#pragma once
#ifndef DB_MAPTABLE_H
#define DB_MAPTABLE_H

// LastWorld_tools.rso has both class names with their namespace (db::MapIDTable, db::ChapterTable).

namespace db {

// Record of map_id_table_xx.u16, map_motion_table.csv and map_chara_list.csv, sizeof 0xCC.
// Constructor 0x802174E8, parsers 0x80216CD0 and 0x802174F4. The names of the members are descriptive.
struct MapIDTable {
    MapIDTable() : mCharaFlags(0) {}

    const char* mFileName;     // +0x00
    wchar_t mName[0x20];       // +0x04
    int mMapType;              // +0x44, letters of mFileName: 0 "wd", 1 "tw", 2 "dg", 3 "mp" (0x80216AFC)
    int mMapNo;                // +0x48, first number of mFileName
    int mSubNo;                // +0x4C, second number of mFileName
    int mUnk50;                // +0x50, never read
    int mMemberMax;                // +0x54
    int mReflectScale;                // +0x58
    char* mCameraFile;              // +0x5C
    char* mAmbientCameraFile;              // +0x60
    float mAmbientCameraRate;              // +0x64
    char* mSoundBank;              // +0x68
    char* mEfpName;            // +0x6C, ColliAttrManager loads it
    char* mTextureName;              // +0x70
    int mAttrIds[16];          // +0x74, for ColliAttrManager::LoadAttr
    unsigned int mCharaFlags;  // +0xB4, one bit for each of the 32 columns of map_motion_table.csv
    int* mCharaIds;               // +0xB8, numbers from map_chara_list.csv, ended by -1; 0 if there is no line
    int mLevelAdd;                // +0xBC
    int mLevelBase;                // +0xC0
    float mLevelRate;              // +0xC4
    int mShownLevel;           // +0xC8, level that the map of the menu shows
};

// Record of chapter_list.csv, sizeof 0x64. Constructor 0x802085B4, parser 0x80208144. The names of the members are
// descriptive.
struct ChapterTable {
    ChapterTable()
        : mChapter(0), mMapType(-1), mMapNo(0), mSubNo(0), mLevel(0), mAddLevel(0), mPrev(0), mNext(0) {}

    int mUnk00;           // +0x00, first column, never read
    int mChapter;         // +0x04, second column, ascending
    int mMapType;         // +0x08
    int mMapNo;           // +0x0C
    int mSubNo;           // +0x10
    char mName[0x40];     // +0x14, "debug" in the first record
    int mLevel;           // +0x54
    int mAddLevel;        // +0x58
    ChapterTable* mPrev;  // +0x5C
    ChapterTable* mNext;  // +0x60
};

// Splits a map name like "wd000_00".
int GetMapIdFromName(const char* name, int& mapType, int& mapNo, int& subNo);  // 0x80216AFC
MapIDTable* GetMapIdTableFromId(int mapType, int mapNo, int subNo);      // 0x8021771C, 0 if there is none

// 0x802085E0, the first record if there is none
const ChapterTable* GetChapterTable(int mapType, int mapNo);
const ChapterTable* GetChapterTableInSubId(int mapType, int mapNo, int subNo); // 0x80208634
const ChapterTable* GetChapterTableByChapter(int chapter);                     // 0x80208694
const ChapterTable* GetChapterTableByIndex(int index);                         // 0x80208714, 0 if there is none
int GetChapterTableSize();                                                     // 0x80208740

int GetMotionIdFromMotionName(const char* name);                               // 0x802180A8, -1 if there is none

}  // namespace db

void LoadChapterTable();  // 0x80208144, name descriptive: reads /boot/chapter_list.csv
void ParseMapName(const char* name, int* mapType, int* mapNo, int* subNo);  // 0x8020805C, name descriptive: splits a map name like "dg00__00"
void LoadMapIdTable();  // 0x80216CD0, name descriptive: reads /boot/map_id_table_xx.u16 and the other tables of the maps
void LoadMapCharaList();  // 0x802174F4, name descriptive: reads /boot/map_chara_list.csv

#endif  // DB_MAPTABLE_H
