#pragma once
#ifndef MP_FUNC_ENEMY_STATUS_H
#define MP_FUNC_ENEMY_STATUS_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x80792410 (6 slots, base atn::net::FuncMessage; overrides below are
// defined in this TU, other slots inherited).
class func_enemy_status : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500B00
    virtual int GetMessageId() const;  // slot 0 0x80500B08
    virtual bool VFunc05(const unsigned char* a, const unsigned char* b) const;
    virtual int GetFlag() const;  // slot 4 0x80500B48
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_STATUS_H
