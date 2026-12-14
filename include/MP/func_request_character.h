#pragma once
#ifndef MP_FUNC_REQUEST_CHARACTER_H
#define MP_FUNC_REQUEST_CHARACTER_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792020 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_request_character : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x805008D0
    virtual int GetMessageId() const;  // slot 0 0x805008D8
    virtual int GetFlag() const;  // slot 4 0x805008E0
};

}  // namespace MP

#endif  // MP_FUNC_REQUEST_CHARACTER_H
