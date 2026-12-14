#pragma once
#ifndef ATN_NET_CRYPT_H
#define ATN_NET_CRYPT_H

namespace atn {
namespace net {

class Crypt {
public:
    virtual ~Crypt();
    virtual unsigned char processData() = 0;
    virtual int getBlockSize() = 0;
    virtual int addChecksum(char* dest, unsigned int size, const char* data, unsigned int offset) = 0;
    virtual int verifyChecksum(char* buffer, int size) = 0;
    virtual char* generateData(unsigned int mode, char* buffer, int size) = 0;

protected:
    int mField04;
    char* mBufferA;
    char* mBufferB;
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_CRYPT_H
