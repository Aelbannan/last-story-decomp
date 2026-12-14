#pragma once
#ifndef MP_FUNC_PLAYER_INFO_PROTECTOR_H
#define MP_FUNC_PLAYER_INFO_PROTECTOR_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792528 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_player_info_protector : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500E30
    virtual int GetMessageId() const;  // slot 0 0x80500E38
    virtual int GetFlag() const;  // slot 4 0x80500E40
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_INFO_PROTECTOR_H
