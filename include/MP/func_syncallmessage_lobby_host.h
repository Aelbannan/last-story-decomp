#ifndef MP_FUNC_SYNCALLMESSAGE_LOBBY_HOST_H
#define MP_FUNC_SYNCALLMESSAGE_LOBBY_HOST_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_syncallmessage_lobby_host : public atn::net::FuncMessage {
public:
    virtual bool GetFlag() const { return false; }
    virtual int GetMessageId() const { return 63; }
    virtual int GetPayloadSize() const { return 109; }
};

}  // namespace MP

#endif  // MP_FUNC_SYNCALLMESSAGE_LOBBY_HOST_H
