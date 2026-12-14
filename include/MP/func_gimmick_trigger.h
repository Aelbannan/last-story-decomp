#pragma once
#ifndef MP_FUNC_GIMMICK_TRIGGER_H
#define MP_FUNC_GIMMICK_TRIGGER_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807928A8 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_gimmick_trigger : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500FB0
    virtual int GetMessageId() const;  // slot 0 0x80500FB8
    virtual int GetFlag() const;  // slot 4 0x80500FC0
};

}  // namespace MP

#endif  // MP_FUNC_GIMMICK_TRIGGER_H
