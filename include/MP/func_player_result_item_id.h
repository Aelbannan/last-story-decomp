#pragma once
#ifndef MP_FUNC_PLAYER_RESULT_ITEM_ID_H
#define MP_FUNC_PLAYER_RESULT_ITEM_ID_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80791E28 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_player_result_item_id : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x805007F8
    virtual int GetMessageId() const;  // slot 0 0x80500800
    virtual int GetFlag() const;  // slot 4 0x80500808
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_RESULT_ITEM_ID_H
