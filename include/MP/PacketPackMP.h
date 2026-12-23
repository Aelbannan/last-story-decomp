#ifndef MP_PACKETPACKMP_H
#define MP_PACKETPACKMP_H

#include "MP/CryptMP.h"
#include "atn/SingletonNoStatic.h"
#include "atn/net/FuncMessage.h"
#include "atn/net/PacketPack.h"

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
    virtual int VFunc01() { return 0; }
    virtual int GetMessageCount() { return FUNC_MESSAGE_COUNT; }
    virtual int GetMessageIndex(int messageId);
    virtual atn::net::FuncMessage* GetMessage(unsigned char index);

private:
    CryptMP* mCrypt;
};

}  // namespace MP

#endif  // MP_PACKETPACKMP_H
