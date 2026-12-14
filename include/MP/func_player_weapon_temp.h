#pragma once
#ifndef MP_FUNC_PLAYER_WEAPON_TEMP_H
#define MP_FUNC_PLAYER_WEAPON_TEMP_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807922C0 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_player_weapon_temp : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x805009F0
    virtual int GetMessageId() const;  // slot 0 0x805009F8
    virtual int GetFlag() const;  // slot 4 0x80500A00
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_WEAPON_TEMP_H
