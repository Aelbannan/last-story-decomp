#include "db/BgmIdTable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Loader.h"

// Reads /boot/bgm_id_table.csv (0x80207CC0). The file name is descriptive.
static const char* const sFileName = "/boot/bgm_id_table.csv";
static const char* const sNoName = "";

static BgmIdTable* sBgmIds;
static int sBgmIdNum;

extern "C" {

void fn_80207CC0() {
    atn::Csv csv;
    if (sBgmIds != 0) {
        return;
    }
    const char* cell;
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    csv.SetData(data, size);
    while (csv.NextLine()) {
        cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '#' && (int)strlen(cell) != 0 && atoi(cell) > 0) {
            sBgmIdNum++;
        }
    }
    sBgmIds = new (MEMORY_TAG_12, "", "", 0) BgmIdTable[sBgmIdNum];

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '#' && (int)strlen(cell) != 0 && atoi(cell) > 0) {
            BgmIdTable& table = sBgmIds[index];
            table.mId = atoi(csv.GetCell());
            sprintf(table.mName, "%s", csv.GetNextCell());
            csv.GetNextCell();
            table.mUnk24 = atoi(csv.GetNextCell());
            index++;
        }
    }
    atn::Loader::sInstance->FreeFile(data);
}

const char* fn_80207EE8(int id) {
    for (int i = 0; i < sBgmIdNum; i++) {
        if (id == sBgmIds[i].mId) {
            return sBgmIds[i].mName;
        }
    }
    return sNoName;
}

int fn_80207F34(int id) {
    for (int i = 0; i < sBgmIdNum; i++) {
        if (id == sBgmIds[i].mId) {
            return sBgmIds[i].mUnk24;
        }
    }
    return 0;
}

}  // extern "C"
