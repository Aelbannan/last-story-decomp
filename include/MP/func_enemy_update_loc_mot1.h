#ifndef MP_FUNC_ENEMY_UPDATE_LOC_MOT1_H
#define MP_FUNC_ENEMY_UPDATE_LOC_MOT1_H

#include "atn/net/FuncMessage.h"

namespace MP {

struct EnemyUpdateLocMot1Payload : atn::net::FuncMessagePayload {
    unsigned char mField00[0x2C];
    unsigned int mField2C;
    unsigned char mField30;
    // Nine more bytes follow.
};

class func_enemy_update_loc_mot1 : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return true; }
    virtual bool IsSameKey(const atn::net::FuncMessageRecord* record,
                           const atn::net::FuncMessagePayload* payload) const {
        const EnemyUpdateLocMot1Payload& a =
            static_cast<const atn::net::FuncMessageRecordOf<EnemyUpdateLocMot1Payload>*>(record)->mPayload;
        const EnemyUpdateLocMot1Payload& b = *static_cast<const EnemyUpdateLocMot1Payload*>(payload);
        if (a.mField30 != b.mField30) {
            return false;
        }
        return a.mField2C == b.mField2C;
    }
    virtual int GetMessageId() const { return 29; }
    virtual int GetPayloadSize() const { return 58; }
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_UPDATE_LOC_MOT1_H
