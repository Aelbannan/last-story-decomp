#include "db/TreasureTable.h"

// Reads /boot/treasure_box_table.csv (0x8021E0B0). The file name is descriptive.

static TreasureTable* sTreasureTables;
static TreasureItem* sTreasureItems;
static int sTreasureTableNum;
static int sTreasureItemNum;

namespace db {

const TreasureTable* GetTreasureTable(int id) {
    for (int i = 0; i < sTreasureTableNum; i++) {
        if (id == sTreasureTables[i].mId) {
            return &sTreasureTables[i];
        }
    }
    return 0;
}

}  // namespace db

int fn_8021E48C(int id, unsigned int flags) {
    const TreasureTable* table = db::GetTreasureTable(id);
    if (table != 0) {
        return fn_8021E5A4(table, flags);
    }
    return -1;
}
