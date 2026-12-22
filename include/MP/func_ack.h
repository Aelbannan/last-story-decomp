#ifndef MP_FUNC_ACK_H
#define MP_FUNC_ACK_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_ack : public atn::net::FuncMessage {
public:
    virtual int GetFlag() const { return 0; }
    virtual int GetMessageId() const { return 41; }
    virtual int GetPayloadSize() const { return 9; }
};

}  // namespace MP

#endif  // MP_FUNC_ACK_H
