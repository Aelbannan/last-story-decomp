#include "db/MapTable.h"

// Reads /boot/map_id_table_xx.u16, map_motion_table.csv, map_sub_id_table.csv (0x80216CD0) and
// map_chara_list.csv (0x802174F4). The file name is descriptive.

static MapIdTable* sMapIds;
static unsigned int sMapIdNum;

namespace db {

const MapIdTable* GetMapIdTableFromId(int mapType, int mapNo, int subNo) {
    if (mapType == 4) {
        mapType = 3;
    }
    for (unsigned int i = 0; i < sMapIdNum; i++) {
        const MapIdTable* map = &sMapIds[i];
        if (map->mMapType == mapType && map->mMapNo == mapNo && map->mSubNo == subNo) {
            return map;
        }
    }
    return 0;
}

}  // namespace db
