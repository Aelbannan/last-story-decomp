#include "MP/CryptMP.h"

extern "C" char* memcpy(char* dest, const char* src, unsigned int size);
extern "C" char* fn_800827E0();
extern "C" void fn_80083AD4(char* heap, char* ptr);
extern "C" unsigned short fn_805F8430(const char* data, int length);
extern "C" unsigned char fn_8050E414(MP::CryptMP* instance, char** cursor, int flag);

extern int lbl_8087F628;
extern MP::CryptMP* lbl_8087F62C;

namespace atn {
namespace net {

Crypt::~Crypt() {
    char* bufferA = mBufferA;
    if (bufferA != 0) {
        fn_80083AD4(fn_800827E0(), bufferA);
        mBufferA = 0;
    }
    char* bufferB = mBufferB;
    if (bufferB != 0) {
        fn_80083AD4(fn_800827E0(), bufferB);
        mBufferB = 0;
    }
}

}  // namespace net
}  // namespace atn

namespace MP {

CryptMP* getCryptInstance();

int getCryptZero() {
    return 0;
}

CryptMP::~CryptMP() {
    char* sourceBuffer = mSourceBuffer;
    if (sourceBuffer != 0) {
        fn_80083AD4(fn_800827E0(), sourceBuffer);
        mSourceBuffer = 0;
    }
    char* destBuffer = mDestBuffer;
    if (destBuffer != 0) {
        fn_80083AD4(fn_800827E0(), destBuffer);
        mDestBuffer = 0;
    }
}

unsigned char CryptMP::processData() {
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
        unsigned int expected = (unsigned char)getCryptInstance()->processData();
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

CryptMP* getCryptInstance() {
    return lbl_8087F62C;
}

}  // namespace MP
