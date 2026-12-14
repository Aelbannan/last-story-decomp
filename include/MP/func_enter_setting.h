#pragma once
#ifndef MP_FUNC_ENTER_SETTING_H
#define MP_FUNC_ENTER_SETTING_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80791C30 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_enter_setting : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500720
    virtual int GetMessageId() const;  // slot 0 0x80500728
    virtual int GetFlag() const;  // slot 4 0x80500730
};

}  // namespace MP

#endif  // MP_FUNC_ENTER_SETTING_H
