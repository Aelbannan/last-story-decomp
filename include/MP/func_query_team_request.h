#pragma once
#ifndef MP_FUNC_QUERY_TEAM_REQUEST_H
#define MP_FUNC_QUERY_TEAM_REQUEST_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792058 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_query_team_request : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x805008E8
    virtual int GetMessageId() const;  // slot 0 0x805008F0
    virtual int GetFlag() const;  // slot 4 0x805008F8
};

}  // namespace MP

#endif  // MP_FUNC_QUERY_TEAM_REQUEST_H
