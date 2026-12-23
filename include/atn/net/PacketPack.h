#ifndef ATN_NET_PACKETPACK_H
#define ATN_NET_PACKETPACK_H

#include "atn/MemoryManager.h"
#include "std/list.h"

extern unsigned char* lbl_8087F600;  // buffer for the data of the message that is read

namespace atn {
namespace net {

class Crypt;
class FuncMessage;

// The packets of one console. It lies at +0x20 of the list node because of the alignment (0x8050DEAC, 0x8050E098).
struct PacketPackEntry {
    bool mValid;
    int mId;
    char* mBufferA;
    char* mBufferB;

    ~PacketPackEntry() { Release(); }

    void Release() {
        if (mBufferA != 0) {
            atn::MemoryManager::Instance()->Free(mBufferA);
            mBufferA = 0;
        }
        if (mBufferB != 0) {
            atn::MemoryManager::Instance()->Free(mBufferB);
            mBufferB = 0;
        }
    }
} __attribute__((aligned(32)));

class PacketPack {
public:
    PacketPack() : mField10(0) {}
    void fn_8050E514(Crypt* crypt);  // 0x8050E514
    // Inlined in the functions of MP::Manager2 that read a message (0x804EE838 to 0x804F4FC8).
    unsigned char* GetBuffer() {
        if (lbl_8087F600 == 0) {
            lbl_8087F600 = atn::MemoryManager::Instance()->fn_800838B8(0x1000, 4, MEMORY_TAG_5, "", "", 0);
        }
        return lbl_8087F600;
    }
    virtual ~PacketPack() {
        for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
            it->Release();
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
