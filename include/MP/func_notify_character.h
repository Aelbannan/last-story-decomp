#pragma once
#ifndef MP_FUNC_NOTIFY_CHARACTER_H
#define MP_FUNC_NOTIFY_CHARACTER_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80791FE8 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_notify_character : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x805008B8
    virtual int GetMessageId() const;  // slot 0 0x805008C0
    virtual int GetFlag() const;  // slot 4 0x805008C8
};

}  // namespace MP

#endif  // MP_FUNC_NOTIFY_CHARACTER_H
