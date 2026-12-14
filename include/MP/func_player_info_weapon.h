#pragma once
#ifndef MP_FUNC_PLAYER_INFO_WEAPON_H
#define MP_FUNC_PLAYER_INFO_WEAPON_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807924F0 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_player_info_weapon : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500E18
    virtual int GetMessageId() const;  // slot 0 0x80500E20
    virtual int GetFlag() const;  // slot 4 0x80500E28
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_INFO_WEAPON_H
