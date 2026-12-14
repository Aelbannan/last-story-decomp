#pragma once
#ifndef MP_FUNC_START_RESULT_H
#define MP_FUNC_START_RESULT_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80791D10 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_start_result : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500780
    virtual int GetMessageId() const;  // slot 0 0x80500788
    virtual int GetFlag() const;  // slot 4 0x80500790
};

}  // namespace MP

#endif  // MP_FUNC_START_RESULT_H
