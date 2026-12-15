#pragma once
#ifndef MP_FUNC_PLAYER_INFO_STATUS_H
#define MP_FUNC_PLAYER_INFO_STATUS_H

#include "atn/net/FuncMessage.h"

namespace MP {

// vtable: 0x807924B8 (6 slots, base atn::net::FuncMessage; overrides below are
// defined in this TU, other slots inherited).
class func_player_info_status : public atn::net::FuncMessage {
public:
    virtual int Deserialize(unsigned char* dst, unsigned char* arg, unsigned char** cursor, unsigned int mode);  // slot 3 0x80500B80
    virtual void Serialize(unsigned char* dst, const unsigned char* src);  // slot 2 0x80500D1C
    virtual int GetPayloadSize() const;  // slot 1 0x80500D14
    virtual int GetMessageId() const;  // slot 0 0x80500E08
    virtual int GetFlag() const;  // slot 4 0x80500E10
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_INFO_STATUS_H
