#ifndef MP_FUNC_HOMING_BULLET_REGISTER_H
#define MP_FUNC_HOMING_BULLET_REGISTER_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_homing_bullet_register : public atn::net::FuncMessage {
public:
    virtual int GetFlag() const { return 0; }
    virtual int GetMessageId() const { return 58; }
    virtual int GetPayloadSize() const { return 68; }
};

}  // namespace MP

#endif  // MP_FUNC_HOMING_BULLET_REGISTER_H
