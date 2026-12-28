#ifndef MP_FUNC_ENEMY_STATUS_H
#define MP_FUNC_ENEMY_STATUS_H

#include "atn/net/FuncMessage.h"

namespace MP {

struct EnemyStatusPayload : atn::net::FuncMessagePayload {
    unsigned char mField00[0x12];
    unsigned char mField12_b0 : 6;
    unsigned char mField12_b6 : 1;
    unsigned char mField12_b7 : 1;
    unsigned char mField13;
    unsigned char mField14;
};

class func_enemy_status : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return true; }
    virtual bool IsSameKey(const atn::net::FuncMessageRecord* record,
                           const atn::net::FuncMessagePayload* payload) const {
        const EnemyStatusPayload& a =
            static_cast<const atn::net::FuncMessageRecordOf<EnemyStatusPayload>*>(record)->mPayload;
        const EnemyStatusPayload& b = *static_cast<const EnemyStatusPayload*>(payload);
        if (a.mField12_b6 != b.mField12_b6) {
            return false;
        }
        return a.mField14 == b.mField14;
    }
    virtual int GetMessageId() const { return 25; }
    virtual int GetPayloadSize() const { return sizeof(EnemyStatusPayload); }
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_STATUS_H
