#pragma once
#ifndef MP_CRYPTMP_H
#define MP_CRYPTMP_H

#include "atn/net/Crypt.h"

namespace MP {

class CryptMP : public atn::net::Crypt {
public:
    CryptMP() : mProcessedFlag(0), mSourceBuffer(0), mDestBuffer(0) {
        mSourceBuffer =
            (char*)atn::MemoryManager::Instance()->Alloc(getBlockSize() * 2 + 1, 4, MEMORY_TAG_5, "", "", 0);
        mDestBuffer = (char*)atn::MemoryManager::Instance()->Alloc(getBlockSize() + 1, 4, MEMORY_TAG_5, "", "", 0);
    }
    virtual ~CryptMP();
    virtual const char* processData();
    virtual unsigned int getBlockSize();
    virtual int addChecksum(char* dest, unsigned int size, const char* data, unsigned int offset);
    virtual int verifyChecksum(char* buffer, int size);
    virtual char* generateData(unsigned int mode, char* buffer, int size);

private:
    unsigned char mProcessedFlag;
    char mPad11[3];
    char* mSourceBuffer;
    char* mDestBuffer;
};

}  // namespace MP

#endif  // MP_CRYPTMP_H
