#pragma once
#ifndef MP_CRYPTMP_H
#define MP_CRYPTMP_H

#include "atn/net/Crypt.h"

namespace MP {

class CryptMP : public atn::net::Crypt {
public:
    virtual ~CryptMP();
    virtual unsigned char processData();
    virtual int getBlockSize();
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
