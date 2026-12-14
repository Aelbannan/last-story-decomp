#pragma once
#ifndef ATN_NET_FUNCMESSAGE_H
#define ATN_NET_FUNCMESSAGE_H

namespace atn {
namespace net {

class FuncMessage {
public:
    virtual int getMessageType() = 0;
    virtual int getDataSize() = 0;
    virtual void copyData(char* dest, const char* src) = 0;
    virtual void packData(char* dest, char* buffer, char** cursor, unsigned int mode) = 0;
    virtual int getSubType() = 0;
    virtual int getEnabledFlag() = 0;
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_FUNCMESSAGE_H
