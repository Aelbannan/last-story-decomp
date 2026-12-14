#pragma once
#ifndef MP_FUNC_RULE_TIME_LIMIT_H
#define MP_FUNC_RULE_TIME_LIMIT_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807926E8 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_rule_time_limit : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500EF0
    virtual int GetMessageId() const;  // slot 0 0x80500EF8
    virtual int GetFlag() const;  // slot 4 0x80500F00
};

}  // namespace MP

#endif  // MP_FUNC_RULE_TIME_LIMIT_H
