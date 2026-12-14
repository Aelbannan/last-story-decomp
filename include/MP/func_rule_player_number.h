#pragma once
#ifndef MP_FUNC_RULE_PLAYER_NUMBER_H
#define MP_FUNC_RULE_PLAYER_NUMBER_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792100 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_rule_player_number : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500930
    virtual int GetMessageId() const;  // slot 0 0x80500938
    virtual int GetFlag() const;  // slot 4 0x80500940
};

}  // namespace MP

#endif  // MP_FUNC_RULE_PLAYER_NUMBER_H
