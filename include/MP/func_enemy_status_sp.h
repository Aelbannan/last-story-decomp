#pragma once
#ifndef MP_FUNC_ENEMY_STATUS_SP_H
#define MP_FUNC_ENEMY_STATUS_SP_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807923D8 (6 slots, base atn::net::FuncMessage; overrides below are
// defined in this TU, other slots inherited).
class func_enemy_status_sp : public atn::net::FuncMessage {
public:
    virtual int GetPayloadSize() const;  // slot 1 0x80500AD0
    virtual int GetMessageId() const;  // slot 0 0x80500AD8
    virtual bool VFunc05(const unsigned char* a, const unsigned char* b) const;  // slot 5 0x80500AE0
    virtual int GetFlag() const;  // slot 4 0x80500AF8
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_STATUS_SP_H
