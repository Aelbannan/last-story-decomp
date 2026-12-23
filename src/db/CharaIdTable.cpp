#include "db/CharaParam.h"

// Reads /boot/chara_id_table_xx.u16 (0x80208BE8). The file name is descriptive.

static CharaIdTable* sCharaIds;
static unsigned int sCharaIdNum;

const CharaIdTable* fn_802091E8(int playerType) {
    return db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(playerType));
}

namespace db {

const CharaIdTable* GetCharaIdTableFromCharaId(int id) {
    for (unsigned int i = 0; i < sCharaIdNum; i++) {
        if (id == sCharaIds[i].mCharaId) {
            return &sCharaIds[i];
        }
    }
    return 0;
}

const CharaIdTable* GetCharaIdTableFromIndex(int index) {
    if (index < 0 || index >= (int)sCharaIdNum) {
        return 0;
    }
    return &sCharaIds[index];
}

int GetCharaIdTableSize() { return sCharaIdNum; }

}  // namespace db
