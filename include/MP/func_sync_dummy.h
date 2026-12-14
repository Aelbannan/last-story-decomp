#pragma once
#ifndef MP_FUNC_SYNC_DUMMY_H
#define MP_FUNC_SYNC_DUMMY_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80791D80 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_sync_dummy : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x805007B0
    virtual int GetMessageId() const;  // slot 0 0x805007B8
    virtual int GetFlag() const;  // slot 4 0x805007C0
};

}  // namespace MP

#endif  // MP_FUNC_SYNC_DUMMY_H
