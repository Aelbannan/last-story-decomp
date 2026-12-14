#pragma once
#ifndef MP_FUNC_BOT_ON_TEAM_H
#define MP_FUNC_BOT_ON_TEAM_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807920C8 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_bot_on_team : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500918
    virtual int GetMessageId() const;  // slot 0 0x80500920
    virtual int GetFlag() const;  // slot 4 0x80500928
};

}  // namespace MP

#endif  // MP_FUNC_BOT_ON_TEAM_H
