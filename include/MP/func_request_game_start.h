#ifndef MP_FUNC_REQUEST_GAME_START_H
#define MP_FUNC_REQUEST_GAME_START_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_request_game_start : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return false; }
    virtual int GetMessageId() const { return 59; }
    virtual int GetPayloadSize() const { return 0; }
};

}  // namespace MP

#endif  // MP_FUNC_REQUEST_GAME_START_H
