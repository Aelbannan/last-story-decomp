#ifndef ATN_NET_FUNC_MESSAGE_H
#define ATN_NET_FUNC_MESSAGE_H

#include <string.h>

namespace atn {
namespace net {

// Contents of one message; every message with a known layout derives its own struct from it.
// The names of these helper structs are descriptive, not recovered.
struct FuncMessagePayload {};

// Message as it is sent (0x8050E098): the kind of the message and the number of the message, then the payload.
struct FuncMessageRecord {
    unsigned char mId;         // +0x00
    unsigned short mSequence;  // +0x02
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
    virtual int Deserialize(FuncMessagePayload* dst, unsigned int size, char** cursor, unsigned int mode) {
        if (mode == 1 && *cursor != 0) {
            memcpy(dst, *cursor, GetPayloadSize());
        }
        int payloadSize = GetPayloadSize();
        *cursor += payloadSize;
        return payloadSize;
    }
    virtual bool GetFlag() const = 0;
    // name descriptive
    virtual bool IsSameKey(const FuncMessageRecord* record, const FuncMessagePayload* payload) const { return true; }

    // The id as FuncMessageRecord has it. Inlined in 0x8050E098, the name is descriptive.
    unsigned char GetRecordId() const { return GetMessageId(); }
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_FUNC_MESSAGE_H
