#include "db/CharaParam.h"

// The file name is descriptive.

enum { NUM_CHARA_IDS = 18 };

// The types 13 and 15 to 17 are other looks of 2 and 0.
static const int sCharaIds[NUM_CHARA_IDS] = {
    1,      100101, 100201, 100301, 100401, 100501, 100601, 100701, 100801,
    100102, 100103, 101101, 100105, 100203, 101102, 2,      3,      4,
};
static const int sOtherCharaIds[NUM_CHARA_IDS] = {
    700000, 700006, 700001, 700002, 700003, 700005, 700004, 700008, 700007, 0, 0, 0, 0, 0, 700008, 0, 0, 0,
};

namespace db {

int GetCharaIdFromPlayerType(int type) { return sCharaIds[type]; }

int GetPlayerTypeFromCharaId(int id) {
    for (int i = 0; i < NUM_CHARA_IDS; i++) {
        if (id == sCharaIds[i]) {
            if (i >= 15 && i <= 17) {
                return PLAYER_TYPE_ELZA;
            }
            if (i == 13) {
                return PLAYER_TYPE_QUARK;
            }
            return i;
        }
    }
    if (id == 100110) {
        return PLAYER_TYPE_KANAN;
    }
    if (id == 200570) {
        return 9;
    }
    for (int i = 0; i < NUM_CHARA_IDS; i++) {
        if (id == sOtherCharaIds[i]) {
            return i;
        }
    }
    return -1;
}

}  // namespace db
