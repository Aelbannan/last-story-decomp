#pragma once
#ifndef MP_FUNC_ENEMY_SYNC_H
#define MP_FUNC_ENEMY_SYNC_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807923A0 (6 slots, base atn::net::FuncMessage; overrides below are
// defined in this TU, other slots inherited).
class func_enemy_sync : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500A80
    virtual int GetMessageId() const;  // slot 0 0x80500A88
    virtual bool VFunc05(const unsigned char* a, const unsigned char* b) const;
    virtual int GetFlag() const;  // slot 4 0x80500AC8
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_SYNC_H
