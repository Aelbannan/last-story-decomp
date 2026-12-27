#ifndef MP_PACKETPACKMP_H
#define MP_PACKETPACKMP_H

#include "atn/net/PacketPack.h"

#include "MP/CryptMP.h"
#include "atn/SingletonNoStatic.h"
#include "atn/net/FuncMessage.h"

namespace MP {

enum { FUNC_MESSAGE_COUNT = 65 };

// Maps the multiplayer message ids to the MP::func_* message objects.
class PacketPackMP : public atn::net::PacketPack, public atn::SingletonNoStatic<PacketPackMP> {
public:
    PacketPackMP() {
        mCrypt = new (MEMORY_TAG_5, "", "", 0) CryptMP;
        fn_8050E514(mCrypt);
    }
    virtual ~PacketPackMP() {
        if (mCrypt != 0) {
            delete mCrypt;
            mCrypt = 0;
        }
    }
    virtual unsigned char VFunc01() { return 0; }
    virtual unsigned char GetMessageCount() { return FUNC_MESSAGE_COUNT; }
    virtual unsigned char GetMessageIndex(int messageId);
    virtual atn::net::FuncMessage* GetMessage(unsigned char index);

    static PacketPackMP* instance_;  // 0x8087F61C

private:
    CryptMP* mCrypt;
};

}  // namespace MP

#endif  // MP_PACKETPACKMP_H
