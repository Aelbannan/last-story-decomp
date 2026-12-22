#ifndef ATN_NET_FUNC_MESSAGE_H
#define ATN_NET_FUNC_MESSAGE_H

#include <string.h>

namespace atn {
namespace net {

// Contents of one message; every message with a known layout derives its own struct from it.
// The names of these helper structs are descriptive, not recovered.
struct FuncMessagePayload {};

// Received message as it is kept by the receiver: one word, then the payload.
struct FuncMessageRecord {
    int mField0;
};

template <typename T>
struct FuncMessageRecordOf : FuncMessageRecord {
    T mPayload;
};

// Stateless base of the MP::func_* message classes.
class FuncMessage {
public:
    virtual int GetMessageId() const = 0;
    virtual int GetPayloadSize() const = 0;
    virtual void Serialize(FuncMessagePayload* dst, const FuncMessagePayload* src) {
        if (src != 0) {
            memcpy(dst, src, GetPayloadSize());
        }
    }
    virtual int Deserialize(FuncMessagePayload* dst, unsigned char* arg, unsigned char** cursor, unsigned int mode) {
        if (mode == 1 && *cursor != 0) {
            memcpy(dst, *cursor, GetPayloadSize());
        }
        int size = GetPayloadSize();
        *cursor += size;
        return size;
    }
    virtual int GetFlag() const = 0;
    virtual bool VFunc05(const FuncMessageRecord* record, const FuncMessagePayload* payload) const { return true; }
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_FUNC_MESSAGE_H
