#pragma once
#ifndef MP_FUNC_PLAY_MESSAGE_H
#define MP_FUNC_PLAY_MESSAGE_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807927C8 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_play_message : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500F50
    virtual int GetMessageId() const;  // slot 0 0x80500F58
    virtual int GetFlag() const;  // slot 4 0x80500F60
};

}  // namespace MP

#endif  // MP_FUNC_PLAY_MESSAGE_H
