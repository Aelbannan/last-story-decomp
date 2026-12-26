#include "MP/CryptMP.h"

#include "MP/ManagerMP.h"
#include "MP/PacketPackMP.h"

#include "atn/MemoryManager.h"

#include <boost/random.hpp>
#include <revolution/os/OSCrc.h>
#include <string.h>

extern "C" unsigned char fn_8050E414(MP::PacketPackMP* instance, char** cursor, int flag);
extern "C" boost::variate_generator<boost::mt19937, boost::uniform_real<> >* fn_800A2664();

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
    if (mProcessedFlag == 0) {
        boost::variate_generator<boost::mt19937, boost::uniform_real<> > rand(
            boost::mt19937(0xFC06A148), boost::uniform_real<>());
        int i = 0;
        for (; i < getBlockSize() * 2; i++) {
            mSourceBuffer[i] = (char)((int)(rand() * 93.0) + 0x21);
        }
        mSourceBuffer[i] = '\0';
        mProcessedFlag = 1;
    }

    int idx = 0;
    for (int i = 0; i < getBlockSize() * 2; i++) {
        if (i % 2 == 0) {
            mDestBuffer[idx++] = mSourceBuffer[i];
        }
    }
    mDestBuffer[idx] = '\0';

    unsigned int key = fn_806B3C20();
    for (int i = 0; i < getBlockSize() / 4; i++) {
        key = ((unsigned int*)mDestBuffer)[i] ^ key;
        ((unsigned int*)mDestBuffer)[i] = key;
    }
    return mDestBuffer;
}

unsigned int CryptMP::getBlockSize() {
    return 0x20;
}

char* CryptMP::generateData(unsigned int mode, char* buffer, int size) {
    int i;
    char* result;
    if (mode == 0) {
        result = buffer + size;
        for (i = 0; i < 16; i++) {
            result[i] = (char)((int)((*fn_800A2664())() * 93.0) + 0x21);
        }
    } else {
        result = buffer + (size - 16);
    }
    return result;
}

int CryptMP::addChecksum(char* dest, unsigned int size, const char* data, unsigned int offset) {
    unsigned short checksum = OSCalcCRC16((const u8*)data, offset);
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
    unsigned short checksum = OSCalcCRC16((const u8*)buffer, cursor - buffer);
    unsigned short stored;
    memcpy((char*)&stored, cursor, 2);
    return checksum == stored;
}

PacketPackMP* getCryptInstance() {
    return lbl_8087F62C;
}

}  // namespace MP
