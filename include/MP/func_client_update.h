#pragma once
#ifndef MP_FUNC_CLIENT_UPDATE_H
#define MP_FUNC_CLIENT_UPDATE_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792250 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_client_update : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x805009C0
    virtual int GetMessageId() const;  // slot 0 0x805009C8
    virtual int GetFlag() const;  // slot 4 0x805009D0
};

}  // namespace MP

#endif  // MP_FUNC_CLIENT_UPDATE_H
