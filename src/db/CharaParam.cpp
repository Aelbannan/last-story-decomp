#include "atn/Crc.h"
#include "db/CharaParam.h"

// Reads /boot/chara_param.csv (0x80209960). The file name is descriptive.

static CharaParam* sCharaParams;
static int sCharaParamNum;


namespace db {

const CharaParam* GetCharaParam(const char* name) {
    if (name != 0) {
        unsigned int crc = atn::crc32(name);
        for (int i = 0; i < sCharaParamNum; i++) {
            if (crc == sCharaParams[i].mNameCrc) {
                return &sCharaParams[i];
            }
        }
    }
    return sCharaParams;
}

}  // namespace db

const CharaParam* fn_8020A888(int playerType) {
    const CharaIdTable* chara = fn_802091E8(playerType);
    if (chara != 0) {
        return db::GetCharaParam(chara->mParamName);
    }
    return 0;
}
