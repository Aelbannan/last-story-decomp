#pragma once
#ifndef MP_FUNC_EXPLODE_FX_H
#define MP_FUNC_EXPLODE_FX_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792838 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_explode_fx : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500F80
    virtual int GetMessageId() const;  // slot 0 0x80500F88
    virtual int GetFlag() const;  // slot 4 0x80500F90
};

}  // namespace MP

#endif  // MP_FUNC_EXPLODE_FX_H
