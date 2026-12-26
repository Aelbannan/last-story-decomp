#ifndef MP_PACKETPACKMP_H
#define MP_PACKETPACKMP_H

#include "MP/CryptMP.h"
#include "atn/SingletonNoStatic.h"
#include "atn/net/FuncMessage.h"
#include "atn/net/PacketPack.h"

namespace MP {
class PacketPackMP;
}

extern MP::PacketPackMP* lbl_8087F61C;

namespace MP {

enum { FUNC_MESSAGE_COUNT = 65 };

// Maps the multiplayer message ids to the MP::func_* message objects.
class PacketPackMP : public atn::net::PacketPack, public atn::SingletonNoStatic<PacketPackMP> {
public:
    // Inlined in 0x804D0328 and 0x804FC294; the names are descriptive.
    static PacketPackMP* CreateInstance() {
        if (lbl_8087F61C == 0) {
            lbl_8087F61C = new (MEMORY_TAG_1, "", "", 0) PacketPackMP;
        }
        return lbl_8087F61C;
    }
    static void DeleteInstance() {
        if (lbl_8087F61C != 0) {
            delete lbl_8087F61C;
            lbl_8087F61C = 0;
        }
    }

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

private:
    CryptMP* mCrypt;
};

}  // namespace MP

#endif  // MP_PACKETPACKMP_H
