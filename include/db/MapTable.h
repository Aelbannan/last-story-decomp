#pragma once
#ifndef DB_MAPTABLE_H
#define DB_MAPTABLE_H

// LastWorld_tools.rso has both class names with their namespace (db::MapIDTable, db::ChapterTable).

namespace db {

// Record of map_id_table_xx.u16, map_motion_table.csv and map_chara_list.csv, sizeof 0xCC.
// Constructor 0x802174E8, parsers 0x80216CD0 and 0x802174F4. The names of the members are descriptive.
struct MapIDTable {
    MapIDTable() : mMotionFlags(0) {}
    // Bits of mMotionFlags, translations of the column titles of map_motion_table.csv.
    enum {
        MOTION_FLAG_CLIFFHANGER = 0x1,          // 「クリフハンガー」
        MOTION_FLAG_PRY_DOOR = 0x2,             // 「扉こじ開け」
        MOTION_FLAG_COFFIN = 0x4,               // 「棺から出てくる」
        MOTION_FLAG_BAT = 0x8,                  // 「コウモリ」
        MOTION_FLAG_WALL_MOVE = 0x10,           // 「壁移動」
        MOTION_FLAG_CRAWL = 0x20,               // 「四つん這い」
        MOTION_FLAG_BLACK_SKELETON = 0x40,      // 「黒スケルトン」
        MOTION_FLAG_WAR_LION = 0x80,            // 「ウォーライオン」
        MOTION_FLAG_UNDERGROUND_QUEEN = 0x100,  // 「地底の女王」
        MOTION_FLAG_FOREST_SPIDER = 0x200,      // 「神秘の森クモ」
        MOTION_FLAG_JILL = 0x400,               // 「ジル」
        MOTION_FLAG_COCOON_DEMON = 0x800,       // 「繭の魔神」
        MOTION_FLAG_LAST_ZANGURG = 0x1000,      // 「ラストザングルグ」
        MOTION_FLAG_LAST_QUARK = 0x2000         // 「ラストクォーク」
    };

    const char* mFileName;     // +0x00
    wchar_t mName[0x20];       // +0x04
    int mMapType;              // +0x44, letters of mFileName: 0 "wd", 1 "tw", 2 "dg", 3 "mp" (0x80216AFC)
    int mMapNo;                // +0x48, first number of mFileName
    int mSubNo;                // +0x4C, second number of mFileName
    int mChapter;              // +0x50, column 「Chapter」, never read
    int mMemberMax;                // +0x54, column 「再訪メンバー数」 of map_id_table_xx.u16
    int mReflectScale;                // +0x58, column 「反射」 of map_id_table_xx.u16
    char* mCameraFile;              // +0x5C, column 「カメラ」 of map_id_table_xx.u16
    char* mAmbientCameraFile;              // +0x60, column 「環境カメラモーション」 of map_id_table_xx.u16
    float mAmbientCameraRate;              // +0x64, column 「環境カメラ適用率」 of map_id_table_xx.u16
    char* mSoundBank;              // +0x68, column 「SEバンク」 of map_id_table_xx.u16
    char* mEfpName;            // +0x6C, column 「環境キャラエフェクト」, ColliAttrManager loads it
    char* mTextureName;              // +0x70, column 「マップ絵」 of map_id_table_xx.u16
    int mAttrIds[16];          // +0x74, column 「colliAttr1」 to 「colliAttr16」, for ColliAttrManager::LoadAttr
    unsigned int mMotionFlags;  // +0xB4, MOTION_FLAG_: motions that the map needs
    int* mCharaIds;               // +0xB8, numbers from map_chara_list.csv, ended by -1; 0 if there is no line
    int mLevelAdd;                // +0xBC, column 「ランクオフセット」 of map_sub_id_table.csv
    int mRevisitLevelAdd;          // +0xC0, column 「再訪ランクオフセット」 of map_sub_id_table.csv
    float mRevisitLevelRate;       // +0xC4, column 「再訪ランク倍率」 of map_sub_id_table.csv
    int mRevisitShownLevel;    // +0xC8, column 「再訪表示難易度」, the map of the menu shows it
};

// Record of chapter_list.csv, sizeof 0x64. Constructor 0x802085B4, parser 0x80208144. The names of the members are
// descriptive.
struct ChapterTable {
    ChapterTable()
        : mChapter(0), mMapType(-1), mMapNo(0), mSubNo(0), mLevel(0), mAddLevel(0), mPrev(0), mNext(0) {}

    int mAct;             // +0x00, column 「Act」, first column, never read
    int mChapter;         // +0x04, column 「チャプター」, second column, ascending
    int mMapType;         // +0x08
    int mMapNo;           // +0x0C
    int mSubNo;           // +0x10
    char mName[0x40];     // +0x14, "debug" in the first record
    int mLevel;           // +0x54, column 「想定ＬＶ」 of chapter_list.csv
    int mAddLevel;        // +0x58, column 「敵ＲＫオフセット」 of chapter_list.csv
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
// 0x8020805C, name descriptive: splits a map name like "dg00__00"
void ParseMapName(const char* name, int* mapType, int* mapNo, int* subNo);
// 0x80216CD0, name descriptive: reads /boot/map_id_table_xx.u16 and the other tables of the maps
void LoadMapIdTable();
void LoadMapCharaList();  // 0x802174F4, name descriptive: reads /boot/map_chara_list.csv

#endif  // DB_MAPTABLE_H
