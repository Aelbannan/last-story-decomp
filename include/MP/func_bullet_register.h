#pragma once
#ifndef MP_FUNC_BULLET_REGISTER_H
#define MP_FUNC_BULLET_REGISTER_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792918 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_bullet_register : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500FE0
    virtual int GetMessageId() const;  // slot 0 0x80500FE8
    virtual int GetFlag() const;  // slot 4 0x80500FF0
};

}  // namespace MP

#endif  // MP_FUNC_BULLET_REGISTER_H
