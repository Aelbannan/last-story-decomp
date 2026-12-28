#pragma once
#ifndef ATN_NET_CRYPT_H
#define ATN_NET_CRYPT_H

#include "atn/MemoryManager.h"

namespace atn {
namespace net {

class Crypt {
public:
    // Inlined in 0x804D0328, like the constructors of the derived classes.
    Crypt() : mField04(0x1000) {
        mBufferA = (char*)MemoryManager::Instance()->fn_800838B8(0x1000, 32, MEMORY_TAG_5, "", "", 0);
        mBufferB = (char*)MemoryManager::Instance()->fn_800838B8(0x1000, 32, MEMORY_TAG_5, "", "", 0);
    }
    virtual ~Crypt() {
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
    virtual const char* processData() = 0;  // the key
    virtual unsigned int getBlockSize() = 0;
    virtual int addChecksum(char* dest, unsigned int size, const char* data, unsigned int offset) = 0;
    virtual int verifyChecksum(char* buffer, int size) = 0;
    virtual char* generateData(unsigned int mode, char* buffer, int size) = 0;

    int fn_805089E4(unsigned int mode, char* buffer, int* size);  // 0x805089E4: encrypts or decrypts

    // The results of both modes, inlined in 0x8050DC5C and 0x8050E534. The names are descriptive.
    char* GetEncrypted() { return mBufferA; }
    char* GetDecrypted() { return mBufferB; }

protected:
    int mField04;
    char* mBufferA;
    char* mBufferB;
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_CRYPT_H
