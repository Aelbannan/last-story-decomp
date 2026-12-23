#include "db/TreasureBoxParam.h"

#include <stdlib.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Loader.h"

// Reads the list of the treasure boxes. The file name is descriptive.

static const char* const sFileName = "/boot/treasure_list.csv";

static db::TreasureBoxParam* sTable;
static int sTableNum;

extern "C" {

void fn_8021EB04() {
    atn::Csv csv;
    if (sTable != 0) {
        return;
    }
    int size;
    char* data = atn::Loader::GetInstance()->ReadFile(sFileName, &size, 0x20);
    csv.SetData(data, size);
    while (csv.NextLine()) {
        if (csv.GetNextCell()[0] == 0) {
            sTableNum++;
        }
    }
    sTable = new (MEMORY_TAG_12, "", "", 0) db::TreasureBoxParam[sTableNum];

    int index = 0;
    csv.SetData(data, size);
    while (csv.NextLine()) {
        if (csv.GetNextCell()[0] == 0) {
            db::TreasureBoxParam* param = &sTable[index];
            param->mUnk00 = atoi(csv.GetNextCell());
            csv.GetNextCell();
            param->mGimmickNo = atoi(csv.GetNextCell());
            param->mUnk08 = atoi(csv.GetNextCell());
            param->mFlagNo = atoi(csv.GetNextCell());
            index++;
        }
    }
    atn::Loader::GetInstance()->FreeFile(data);
}

// GetTreasureBoxParam__2dbFi in LastWorld_tools.rso.
const db::TreasureBoxParam* fn_8021ECD0(int id) {
    const db::TreasureBoxParam* param = sTable;
    for (int i = 0; i < sTableNum; i++, param++) {
        if (param->mUnk00 == id) {
            return param;
        }
    }
    return 0;
}

}  // extern "C"
