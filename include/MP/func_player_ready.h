#pragma once
#ifndef MP_FUNC_PLAYER_READY_H
#define MP_FUNC_PLAYER_READY_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792640 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_player_ready : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500EA8
    virtual int GetMessageId() const;  // slot 0 0x80500EB0
    virtual int GetFlag() const;  // slot 4 0x80500EB8
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_READY_H
