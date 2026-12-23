#include "atn/Crc.h"
#include "db/CharaParam.h"

// Reads /boot/chara_param.csv (0x80209960). The file name is descriptive.

static CharaParam* sCharaParams;
static int sCharaParamNum;

CharaParam::CharaParam()
    : mNameCrc(0), mUnkC4(0), mUnkC8(6), mUnkCC(0), mUnkD0(0), mUnk120(0), mUnk121(0), mUnk122(0), mUnk123(0),
      mUnk124(100.0f), mUnk128(100), mUnk12C(0), mUnk130(0), mUnk134(1.0f), mUnk138(1.0f) {
    memset(mUnkD4, 0, sizeof(mUnkD4));
    memset(mUnkD8, 0, sizeof(mUnkD8));
    memset(mUnk108, 0, sizeof(mUnk108));
    for (int i = 0; i < 4; i++) {
        memset(&mUnkE8[i], 0, sizeof(mUnkE8[i]));
    }
}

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
