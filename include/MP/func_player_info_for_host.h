#pragma once
#ifndef MP_FUNC_PLAYER_INFO_FOR_HOST_H
#define MP_FUNC_PLAYER_INFO_FOR_HOST_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792560 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_player_info_for_host : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500E48
    virtual int GetMessageId() const;  // slot 0 0x80500E50
    virtual int GetFlag() const;  // slot 4 0x80500E58
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_INFO_FOR_HOST_H
