#ifndef MP_FUNC_ENEMY_REINFORCE_H
#define MP_FUNC_ENEMY_REINFORCE_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_enemy_reinforce : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return false; }
    virtual int GetMessageId() const { return 51; }
    virtual int GetPayloadSize() const { return 4; }
};

}  // namespace MP

#endif  // MP_FUNC_ENEMY_REINFORCE_H
