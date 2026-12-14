#pragma once
#ifndef MP_FUNC_ENEMY_UPDATE_LOC_MOT1_H
#define MP_FUNC_ENEMY_UPDATE_LOC_MOT1_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792330 (6 slots, base atn::net::FuncMessage; the constant
// getters and VFunc05 below are defined in this TU -- Serialize/Deserialize
// are inherited).
class func_enemy_update_loc_mot1 : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500A20
    virtual int GetMessageId() const;  // slot 0 0x80500A28
    virtual bool VFunc05(const unsigned char* a, const unsigned char* b) const;
    virtual int GetFlag() const;  // slot 4 0x80500A60
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_UPDATE_LOC_MOT1_H
