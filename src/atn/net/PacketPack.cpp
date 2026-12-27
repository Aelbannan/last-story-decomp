#include "atn/net/PacketPack.h"

#include "MP/ManagerMP.h"
#include "atn/net/Crypt.h"

int gPPDATARType = 5;
int gPPDATAUType = 3;

namespace MP {
atn::net::PacketPack* getCryptInstance();  // returns lbl_8087F62C
}

namespace atn {
namespace net {

int PacketPack::fn_8050D7F0(unsigned int id) {
    for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
        if (id == it->mId) {
            fn_8050E630(it->mValid != 1, "in adduser");
            it->GetData(0)->Clear();
            it->GetData(1)->Clear();
            if (it->mSendSequence != 0) {
                memset(it->mSendSequence, 0, it->mMessageNum * sizeof(unsigned short));
            }
            if (it->mReceiveSequence != 0) {
                memset(it->mReceiveSequence, 0, it->mMessageNum * sizeof(unsigned short));
            }
            it->mValid = true;
            return 1;
        }
    }

    PacketPackEntry entry;
    entry.mId = id;
    mEntries.push_back(entry);
    PacketPackEntry& added = mEntries.back();
    added.Allocate(GetMessageCount());
    return 1;
}

int PacketPack::fn_8050DC5C(int reliable, int id) {
    unsigned char sent[8];
    int sentNum = 0;
    int result = 0;
    int index = 0;
    for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it, index++) {
        PPDATA* data = it->GetData(reliable);
        if (it->mValid == 1 && data->mSize != 0 && (id == -1 || id == it->mId)) {
            if (result != 1) {
                result = 2;
            }
            if (--data->mTimer <= 0) {
                int size = data->mSize + 1;
                data->InitType();
                char* buffer;
                if (mCrypt != 0) {
                    mCrypt->fn_805089E4(0, data->mBuffer, &size);
                    buffer = mCrypt->GetEncrypted();
                } else {
                    buffer = data->GetBuffer();
                }
                lbl_8087F628->fn_8050B7F0((const unsigned char*)buffer, size, (unsigned char)it->mId, reliable);
                fn_8050E630(VFunc01() == data->mBuffer[data->mSize], "assert in sendmessage\n");
                sent[sentNum++] = index;
                result = 1;
                data->mSize = 0;
            }
        }
    }
    return result;
}

void PacketPack::fn_8050DDE0(int id, int reliable) {
    while (fn_8050DC5C(reliable, id) != 0) {
    }
}

void PacketPack::fn_8050DE38() {
    for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
        it->mReliable.mSize = 0;
        it->mUnreliable.mSize = 0;
    }
}

void PacketPack::fn_8050DE60() {
    fn_8050DEAC();
    fn_8050DC5C(0, -1);
    fn_8050DC5C(1, -1);
}

inline void PacketPack::RemoveUser(unsigned int id) {
    for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
        if (id == it->mId) {
            it->mValid = false;
            break;
        }
    }
}

void PacketPack::fn_8050DEAC() {
    unsigned char* ids;
    int num = Manager::fn_8050BA6C(&ids);
    for (int i = 0; i < num; i++) {
        if (ids[i] != lbl_8087F628->GetMyId()) {
            int found = 0;
            for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
                if (it->mValid == 1 && ids[i] == it->mId) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                fn_8050D7F0(ids[i]);
            }
        }
    }
    for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
        if (it->mValid == 1) {
            int found = 0;
            for (int i = 0; i < num; i++) {
                if (ids[i] != lbl_8087F628->GetMyId() && ids[i] == it->mId) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                RemoveUser(it->mId);
            }
        }
    }
}

// Looks for a message of the same kind that the new one replaces. Returns its place, -1 if there is none.
inline int PacketPack::FindMessage(PPDATA* data, int size, FuncMessage* message, const FuncMessagePayload* payload) {
    int messageId = (unsigned char)message->GetMessageId();
    char* start = data->GetBuffer();
    char* cursor = start;
    int found = 0;
    for (;;) {
        char* current = cursor;
        if (current - start >= size) {
            break;
        }
        unsigned char id = MP::getCryptInstance()->fn_8050E414(&cursor, 0);
        if (id == MP::getCryptInstance()->VFunc01()) {
            break;
        }
        if (id == messageId && message->VFunc05((const FuncMessageRecord*)current, payload) == 1) {
            found = 1;
            cursor = current;
            break;
        }
    }
    if (found == 0) {
        return -1;
    }
    return cursor - data->GetBuffer();
}

int PacketPack::fn_8050E098(int id, int messageId, const FuncMessagePayload* payload, int reliable) {
    FuncMessage* message = GetMessage(GetMessageIndex(messageId));
    if (message == 0) {
        return 0;
    }
    for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
        if (it->mValid == 1 && (id == -1 || id == it->mId)) {
            PPDATA* data = it->GetData(reliable);
            unsigned short sequence = it->mSendSequence[(unsigned char)message->GetMessageId()]++;
            int place = -1;
            int size = data->mSize;
            if (size != 0 && message->GetFlag() == 1) {
                place = FindMessage(data, data->mSize, message, payload);
                if (place != -1) {
                    size = place;
                }
            }
            message->GetPayloadSize();
            message->GetMessageId();
            int payloadSize = message->GetPayloadSize();
            if (size + payloadSize + 5 >= 0x3DF) {
                fn_8050DDE0(it->mId, reliable);
                size = 0;
            }
            char* dest = data->GetBuffer() + size;
            memset(dest, (unsigned char)message->GetMessageId(), 1);
            memset(dest + 2, sequence, 2);
            message->Serialize((FuncMessagePayload*)(dest + 4), payload);
            if (place == -1) {
                data->mSize += payloadSize + 4;
                dest[payloadSize + 4] = VFunc01();
            }
        }
    }
    return 1;
}

unsigned char PacketPack::fn_8050E414(char** cursor, unsigned int mode) {
    unsigned char id = **cursor;
    FuncMessage* message = GetMessage(id);
    if (message == 0) {
        return VFunc01();
    }
    if (mode == 1) {
        message->GetPayloadSize();
        message->GetMessageId();
    }
    unsigned char* buffer = GetBuffer();
    *cursor += sizeof(FuncMessageRecord);
    message->Deserialize((FuncMessagePayload*)buffer, 0x1000, cursor, mode);
    return id;
}

int PacketPack::fn_8050E514(Crypt* crypt) {
    if (mCrypt != 0) {
        return 1;
    }
    mCrypt = crypt;
    return 1;
}

char* PacketPack::fn_8050E534(const unsigned char* data, int size) {
    if (mCrypt == 0) {
        return 0;
    }
    if (mCrypt->fn_805089E4(1, (char*)data, &size) == 0) {
        return 0;
    }
    return mCrypt->GetDecrypted();
}

bool PacketPack::fn_8050E59C(unsigned int id, const char* data) {
    const FuncMessageRecord* record = (const FuncMessageRecord*)data;
    for (std::list<PacketPackEntry>::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
        if (it->mValid == 1 && id == it->mId) {
            unsigned short sequence = record->mSequence;
            unsigned short& newest = it->mReceiveSequence[record->mId];
            if (newest <= sequence) {
                newest = sequence;
                break;
            }
            // The number has started at 0 again.
            if (newest - sequence >= 0x8000) {
                newest = sequence;
                break;
            }
            return true;
        }
    }
    return false;
}

int PacketPack::fn_8050E61C(int type) {
    if (type != -1) {
        gPPDATAUType = type;
    }
    return gPPDATAUType;
}

void PacketPack::fn_8050E630(int condition, const char* format, ...) {}

}  // namespace net
}  // namespace atn
