#include "MP/CryptMP.h"

#include "MP/ManagerMP.h"
#include "MP/PacketPackMP.h"

#include "atn/MemoryManager.h"

#include <string.h>

extern "C" unsigned short fn_805F8430(const char* data, int length);
extern "C" unsigned char fn_8050E414(MP::PacketPackMP* instance, char** cursor, int flag);

extern MP::PacketPackMP* lbl_8087F62C;

namespace atn {
namespace net {

Crypt::~Crypt() {
    char* bufferA = mBufferA;
    if (bufferA != 0) {
        atn::MemoryManager::Instance()->Free(bufferA);
        mBufferA = 0;
    }
    char* bufferB = mBufferB;
    if (bufferB != 0) {
        atn::MemoryManager::Instance()->Free(bufferB);
        mBufferB = 0;
    }
}

}  // namespace net
}  // namespace atn

namespace MP {

PacketPackMP* getCryptInstance();

int getCryptZero() {
    return 0;
}

CryptMP::~CryptMP() {
    char* sourceBuffer = mSourceBuffer;
    if (sourceBuffer != 0) {
        atn::MemoryManager::Instance()->Free(sourceBuffer);
        mSourceBuffer = 0;
    }
    char* destBuffer = mDestBuffer;
    if (destBuffer != 0) {
        atn::MemoryManager::Instance()->Free(destBuffer);
        mDestBuffer = 0;
    }
}

const char* CryptMP::processData() {
    return 0;
}

int CryptMP::getBlockSize() {
    return 0x20;
}

int CryptMP::addChecksum(char* dest, unsigned int size, const char* data, unsigned int offset) {
    unsigned short checksum = fn_805F8430(data, offset);
    if (offset + 2 > size) {
        return 0;
    }
    memcpy(dest + offset, (const char*)&checksum, 2);
    return 1;
}

int CryptMP::verifyChecksum(char* buffer, int size) {
    if (lbl_8087F628 == 0) {
        return 0;
    }
    char* cursor = buffer;
    for (;;) {
        unsigned int expected = (unsigned char)getCryptInstance()->VFunc01();
        unsigned int actual = (unsigned char)fn_8050E414(getCryptInstance(), &cursor, 0);
        if (actual == expected) {
            break;
        }
        if (cursor - buffer > size) {
            return 0;
        }
    }
    cursor++;
    unsigned short checksum = fn_805F8430(buffer, cursor - buffer);
    unsigned short stored;
    memcpy((char*)&stored, cursor, 2);
    return checksum == stored;
}

char* CryptMP::generateData(unsigned int mode, char* buffer, int size) {
    return buffer;
}

PacketPackMP* getCryptInstance() {
    return lbl_8087F62C;
}

}  // namespace MP
