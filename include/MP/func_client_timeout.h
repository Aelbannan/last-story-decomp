#ifndef MP_FUNC_CLIENT_TIMEOUT_H
#define MP_FUNC_CLIENT_TIMEOUT_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_client_timeout : public atn::net::FuncMessage {
public:
    virtual int GetFlag() const { return 1; }
    virtual int GetMessageId() const { return 36; }
    virtual int GetPayloadSize() const { return 1; }
};

}  // namespace MP

#endif  // MP_FUNC_CLIENT_TIMEOUT_H
