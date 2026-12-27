#include "MP/CryptMP.h"

#include "MP/ManagerMP.h"
#include "MP/PacketPackMP.h"

#include "RandomGenerator.h"
#include "atn/MemoryManager.h"

#include <revolution/os/OSCrc.h>
#include <string.h>

extern MP::PacketPackMP* lbl_8087F62C;

namespace MP {

atn::net::PacketPack* getCryptInstance();

const char* CryptMP::processData() {
    if (mProcessedFlag == 0) {
        RandomGenerator rand(0xFC06A148, 0.0, 1.0);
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
    int offset = 0;
    mDestBuffer[idx] = '\0';

    unsigned int key = fn_806B3C20();
    for (int i = 0; i < getBlockSize() / 4; i++, offset += 4) {
        unsigned int* block = (unsigned int*)(mDestBuffer + offset);
        *block ^= key;
        key = *block;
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
        unsigned int expected = getCryptInstance()->VFunc01();
        unsigned int actual = getCryptInstance()->fn_8050E414(&cursor, 0);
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

atn::net::PacketPack* getCryptInstance() {
    return lbl_8087F62C;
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

}  // namespace MP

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
