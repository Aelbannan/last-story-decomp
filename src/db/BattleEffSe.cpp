#include "db/BattleEffSe.h"

#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Loader.h"

// Reads /boot/battle_eff_se_table.csv (0x802078C4). The file name is descriptive.
static const char* const sFileName = "/boot/battle_eff_se_table.csv";

static db::BattleEffSe* sBattleEffSes;
static int sBattleEffSeNum;

extern "C" {

void fn_802078C4() {
    int size = 0;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    atn::Csv csv(data, size);
    int num = 0;
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != ';') {
            num++;
        }
    }
    sBattleEffSes = new (MEMORY_TAG_1, "", "", 0) db::BattleEffSe[num];
    sBattleEffSeNum = num;

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != ';') {
            db::BattleEffSe& record = sBattleEffSes[index];
            record.mId = atoi(cell);
            strncpy(record.mUnk004, csv.GetNextCell(), sizeof(record.mUnk004));
            strncpy(record.mUnk024, csv.GetNextCell(), sizeof(record.mUnk024));
            strncpy(record.mUnk044, csv.GetNextCell(), sizeof(record.mUnk044));
            strncpy(record.mUnk064, csv.GetNextCell(), sizeof(record.mUnk064));
            strncpy(record.mUnk084, csv.GetNextCell(), sizeof(record.mUnk084));
            strncpy(record.mUnk0A4, csv.GetNextCell(), sizeof(record.mUnk0A4));
            strncpy(record.mUnk0C4, csv.GetNextCell(), sizeof(record.mUnk0C4));
            strncpy(record.mUnk0E4, csv.GetNextCell(), sizeof(record.mUnk0E4));
            strncpy(record.mUnk104, csv.GetNextCell(), sizeof(record.mUnk104));
            record.mUnk124 = atoi(csv.GetNextCell());
            memset(record.mUnk128, 0, sizeof(record.mUnk128));
            cell = csv.GetNextCell();
            atn::CsvPipe pipe(cell, strlen(cell));
            for (int i = 0; i < 4; i++) {
                record.mUnk128[i] = atoi(pipe.GetNextCell());
            }
            index++;
        }
    }
    atn::Loader::sInstance->FreeFile(data);
}

int fn_80207C00() { return sBattleEffSeNum; }

const db::BattleEffSe* fn_80207C08(int index) {
    if (index < 0 || index >= sBattleEffSeNum) {
        return 0;
    }
    return &sBattleEffSes[index];
}

int fn_80207C34(const db::BattleEffSe* record, int number) {
    int result = 1;
    for (int i = 0; i < 4; i++) {
        if (number == record->mUnk128[i]) {
            result = 1;
            break;
        }
        if (record->mUnk128[i] != 0) {
            result = 0;
        }
    }
    return result;
}

}  // extern "C"
