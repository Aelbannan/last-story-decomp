#pragma once
#ifndef MP_FUNC_RULE_MATCH_TYPE_H
#define MP_FUNC_RULE_MATCH_TYPE_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80791F40 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_rule_match_type : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500870
    virtual int GetMessageId() const;  // slot 0 0x80500878
    virtual int GetFlag() const;  // slot 4 0x80500880
};

}  // namespace MP

#endif  // MP_FUNC_RULE_MATCH_TYPE_H
