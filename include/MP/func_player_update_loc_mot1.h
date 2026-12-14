#pragma once
#ifndef MP_FUNC_PLAYER_UPDATE_LOC_MOT1_H
#define MP_FUNC_PLAYER_UPDATE_LOC_MOT1_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792950 (6 slots, base atn::net::FuncMessage; only the
// constant getters below are defined in this TU -- Serialize/Deserialize/
// VFunc05 are inherited unless noted in the TU wiring report).
class func_player_update_loc_mot1 : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500FF8
    virtual int GetMessageId() const;  // slot 0 0x80501000
    virtual int GetFlag() const;  // slot 4 0x80501008
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_UPDATE_LOC_MOT1_H
