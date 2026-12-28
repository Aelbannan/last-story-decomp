#ifndef MP_FUNC_ENEMY_SYNC_H
#define MP_FUNC_ENEMY_SYNC_H

#include "atn/net/FuncMessage.h"

namespace MP {

struct EnemySyncPayload : atn::net::FuncMessagePayload {
    unsigned char mField00[8];
    unsigned char mField08_b0 : 3;
    unsigned char mField08_b3 : 1;
    unsigned char mField08_b4 : 4;
    unsigned char mField09;
};

class func_enemy_sync : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return true; }
    virtual bool IsSameKey(const atn::net::FuncMessageRecord* record,
                           const atn::net::FuncMessagePayload* payload) const {
        const EnemySyncPayload& a =
            static_cast<const atn::net::FuncMessageRecordOf<EnemySyncPayload>*>(record)->mPayload;
        const EnemySyncPayload& b = *static_cast<const EnemySyncPayload*>(payload);
        if (a.mField08_b3 != b.mField08_b3) {
            return false;
        }
        return a.mField09 == b.mField09;
    }
    virtual int GetMessageId() const { return 27; }
    virtual int GetPayloadSize() const { return sizeof(EnemySyncPayload); }
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_SYNC_H
