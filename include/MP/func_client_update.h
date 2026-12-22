#ifndef MP_FUNC_CLIENT_UPDATE_H
#define MP_FUNC_CLIENT_UPDATE_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_client_update : public atn::net::FuncMessage {
public:
    virtual int GetFlag() const { return 1; }
    virtual int GetMessageId() const { return 33; }
    virtual int GetPayloadSize() const { return 52; }
};

}  // namespace MP

#endif  // MP_FUNC_CLIENT_UPDATE_H
