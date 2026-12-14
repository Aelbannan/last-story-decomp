#pragma once
#ifndef MP_FUNC_ENTER_SETTING_H
#define MP_FUNC_ENTER_SETTING_H

#include "atn/net/FuncMessage.h"

namespace MP {

class func_enter_setting : public atn::net::FuncMessage {
public:
    virtual int getMessageType();
    virtual int getDataSize();
    virtual void copyData(char* dest, const char* src);
    virtual void packData(char* dest, char* buffer, char** cursor, unsigned int mode);
    virtual int getSubType();
    virtual int getEnabledFlag();
};

}  // namespace MP

#endif  // MP_FUNC_ENTER_SETTING_H
