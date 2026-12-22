#ifndef ATN_NET_PACKETPACK_H
#define ATN_NET_PACKETPACK_H

#include "std/list.h"

extern "C" char* fn_800827E0();
extern "C" void fn_80083AD4(char* heap, char* ptr);

namespace atn {
namespace net {

class FuncMessage;

// Pair of heap buffers owned by a PacketPack entry.
struct PacketPackBuffers {
    int mField00;
    int mField04;
    char* mBufferA;
    char* mBufferB;

    ~PacketPackBuffers() { Release(); }

    void Release() {
        if (mBufferA != 0) {
            fn_80083AD4(fn_800827E0(), mBufferA);
            mBufferA = 0;
        }
        if (mBufferB != 0) {
            fn_80083AD4(fn_800827E0(), mBufferB);
            mBufferB = 0;
        }
    }
};

struct PacketPackEntry {
    int mField00[6];
    PacketPackBuffers mBuffers;
};

class PacketPack {
public:
    PacketPack() : mField10(0) {}
    virtual ~PacketPack() {
        for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
            it->mBuffers.Release();
        }
        mEntries.clear();
    }
    virtual int VFunc01() { return 0; }
    virtual int GetMessageCount() { return 0; }
    virtual int GetMessageIndex(int messageId) { return 0; }
    virtual FuncMessage* GetMessage(unsigned char index) { return 0; }

protected:
    std::list<PacketPackEntry> mEntries;
    int mField10;
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_PACKETPACK_H
