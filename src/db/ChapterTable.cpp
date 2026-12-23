#include "db/MapTable.h"

// Reads /boot/chapter_list.csv (0x80208144). The file name is descriptive.

static ChapterTable* sChapters;
static int sChapterNum;

namespace db {

const ChapterTable* GetChapterTable(int mapType, int mapNo) {
    for (int i = 0; i < sChapterNum; i++) {
        const ChapterTable& table = sChapters[i];
        if (table.mMapType == mapType && table.mMapNo == mapNo) {
            return &sChapters[i];
        }
    }
    return sChapters;
}

const ChapterTable* GetChapterTableInSubId(int mapType, int mapNo, int subNo) {
    for (int i = 0; i < sChapterNum; i++) {
        const ChapterTable& table = sChapters[i];
        if (table.mMapType == mapType && table.mMapNo == mapNo && table.mSubNo == subNo) {
            return &sChapters[i];
        }
    }
    return sChapters;
}

const ChapterTable* GetChapterTableByChapter(int chapter) {
    const ChapterTable* last = &sChapters[sChapterNum - 1];
    int firstChapter = sChapters->mChapter;
    int lastChapter = last->mChapter;
    if (chapter <= firstChapter) {
        return sChapters;
    }
    if (lastChapter <= chapter) {
        return last;
    }
    for (int i = 1; i < sChapterNum; i++) {
        if (sChapters[i].mChapter > chapter) {
            return &sChapters[i - 1];
        }
    }
    return sChapters;
}

const ChapterTable* GetChapterTableByIndex(int index) {
    if (index < 0 || sChapterNum <= index) {
        return 0;
    }
    return &sChapters[index];
}

int GetChapterTableSize() { return sChapterNum; }

}  // namespace db
