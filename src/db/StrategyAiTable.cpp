#include "db/StrategyAiTable.h"

#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Loader.h"

// Reads the behaviour of the party by strategy. The file name is descriptive.

static const char* const sFileName = "/boot/strategy_ai_table.csv";
static const char* const sTypes[] = {"ATTACK", "GUARD", 0};

static StrategyAi* sTable;
static int sTableNum;

// The name is descriptive.
static inline int GetType(const char* name) {
    for (int i = 0; sTypes[i] != 0; i++) {
        if (strcmp(name, sTypes[i]) == 0) {
            return i;
        }
    }
    return 2;
}

extern "C" {

void fn_8021CCC4() {
    atn::Csv csv;
    if (sTable != 0) {
        return;
    }
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    csv.SetData(data, size);
    sTableNum = 0;
    while (csv.NextLine()) {
        if (csv.GetNextCell()[0] != '\0') {
            continue;
        }
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != ';' && cell[0] != '#') {
            sTableNum++;
        }
    }
    sTable = new (MEMORY_TAG_1, "", "", 0) StrategyAi[sTableNum];

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        if (csv.GetNextCell()[0] != '\0') {
            continue;
        }
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != ';' && cell[0] != '#') {
            StrategyAi* ai = &sTable[index];
            ai->mUnk00 = atoi(csv.GetCell());
            csv.GetNextCell();
            ai->mType = GetType(csv.GetNextCell());
            for (int i = 0; i < 6; i++) {
                ai->mUnk08[i] = atoi(csv.GetNextCell());
            }
            index++;
        }
    }
    atn::Loader::sInstance->FreeFile(data);
}

const StrategyAi* fn_8021CF08(int no, int type) {
    for (int i = 0; i < sTableNum; i++) {
        const StrategyAi* ai = &sTable[i];
        if (ai->mUnk00 == no && ai->mType == type) {
            return ai;
        }
    }
    return 0;
}

}  // extern "C"
