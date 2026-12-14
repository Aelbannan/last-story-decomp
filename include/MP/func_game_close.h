#pragma once
#ifndef MP_FUNC_GAME_CLOSE_H
#define MP_FUNC_GAME_CLOSE_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792170 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_game_close : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500960
    virtual int GetMessageId() const;  // slot 0 0x80500968
    virtual int GetFlag() const;  // slot 4 0x80500970
};

}  // namespace MP

#endif  // MP_FUNC_GAME_CLOSE_H
