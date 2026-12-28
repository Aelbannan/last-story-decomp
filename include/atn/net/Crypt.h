#pragma once
#ifndef ATN_NET_CRYPT_H
#define ATN_NET_CRYPT_H

#include "atn/MemoryManager.h"

namespace atn {
namespace net {

class Crypt {
public:
    // Inlined in 0x804D0328, like the constructors of the derived classes.
    Crypt() : mBufferSize(0x1000) {
        mBufferA = (char*)MemoryManager::Instance()->Alloc(0x1000, 32, MEMORY_TAG_5, "", "", 0);
        mBufferB = (char*)MemoryManager::Instance()->Alloc(0x1000, 32, MEMORY_TAG_5, "", "", 0);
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
    // The names of the virtual functions are descriptive.
    virtual const char* GetKey() = 0;
    virtual unsigned int GetKeySize() = 0;  // in bytes
    virtual int addChecksum(char* dest, unsigned int destSize, const char* data, unsigned int dataSize) = 0;
    virtual int verifyChecksum(char* buffer, int size) = 0;
    // The 16 bytes behind the data: mode 0 makes them behind size bytes, else they are the last ones of size bytes.
    virtual char* GetInitVector(unsigned int mode, char* buffer, int size) = 0;

    int Process(unsigned int mode, char* buffer, int* size);  // 0x805089E4, name descriptive: encrypts or decrypts

    // The results of both modes, inlined in 0x8050DC5C and 0x8050E534. The names are descriptive.
    char* GetEncrypted() { return mBufferA; }
    char* GetDecrypted() { return mBufferB; }

protected:
    int mBufferSize;
    char* mBufferA;
    char* mBufferB;
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_CRYPT_H
