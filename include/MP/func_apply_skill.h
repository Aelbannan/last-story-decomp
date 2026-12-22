#ifndef MP_FUNC_APPLY_SKILL_H
#define MP_FUNC_APPLY_SKILL_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_apply_skill : public atn::net::FuncMessage {
public:
    virtual int GetFlag() const { return 0; }
    virtual int GetMessageId() const { return 10; }
    virtual int GetPayloadSize() const { return 140; }
};

}  // namespace MP

#endif  // MP_FUNC_APPLY_SKILL_H
