#ifndef MP_FUNC_ENEMY_STATUS_SP_H
#define MP_FUNC_ENEMY_STATUS_SP_H

#include "atn/net/FuncMessage.h"

namespace MP {

struct EnemyStatusSpPayload : atn::net::FuncMessagePayload {
    unsigned char mField00[0x14];
    unsigned char mField14;
    unsigned char mField15[0x10];
};

class func_enemy_status_sp : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return true; }
    virtual bool IsSameKey(const atn::net::FuncMessageRecord* record,
                           const atn::net::FuncMessagePayload* payload) const {
        const EnemyStatusSpPayload& a =
            static_cast<const atn::net::FuncMessageRecordOf<EnemyStatusSpPayload>*>(record)->mPayload;
        const EnemyStatusSpPayload& b = *static_cast<const EnemyStatusSpPayload*>(payload);
        return a.mField14 == b.mField14;
    }
    virtual int GetMessageId() const { return 26; }
    virtual int GetPayloadSize() const { return sizeof(EnemyStatusSpPayload); }
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_STATUS_SP_H
