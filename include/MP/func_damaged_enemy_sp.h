#pragma once
#ifndef MP_FUNC_DAMAGED_ENEMY_SP_H
#define MP_FUNC_DAMAGED_ENEMY_SP_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807922F8 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_damaged_enemy_sp : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500A08
    virtual int GetMessageId() const;  // slot 0 0x80500A10
    virtual int GetFlag() const;  // slot 4 0x80500A18
};

}  // namespace MP

#endif  // MP_FUNC_DAMAGED_ENEMY_SP_H
