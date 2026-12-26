#ifndef MP_FUNC_PLAYER_INFO_H
#define MP_FUNC_PLAYER_INFO_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_player_info : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return true; }
    virtual int GetMessageId() const { return 19; }
    virtual int GetPayloadSize() const { return 32; }
};

}  // namespace MP

#endif  // MP_FUNC_PLAYER_INFO_H
