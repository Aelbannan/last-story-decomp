#include "atn/net/Crypt.h"

#include "revoex/net_aes.h"

namespace atn {
namespace net {

// Encrypts (mode 0) or decrypts the buffer. The size becomes that of the result.
int Crypt::fn_805089E4(unsigned int mode, char* buffer, int* size) {
    int result = 1;
    if (mode == 0) {
        if (!addChecksum(buffer, mField04, buffer, *size)) {
            return 0;
        }
        *size += 2;
    }
    *size = (*size + 15) / 16 * 16;

    const char* iv;
    if (mode == 0) {
        iv = generateData(mode, mBufferA, *size);
    } else {
        iv = generateData(mode, buffer, *size);
    }

    AESContext context;
    NETAESCreate(&context, processData(), getBlockSize(), iv);
    if (mode == 0) {
        NETAESEncrypt(&context, (u32*)mBufferA, (const u32*)buffer, *size);
        *size += 16;
    } else {
        NETAESDecrypt(&context, (u32*)mBufferB, (const u32*)buffer, *size - 16);
        result = verifyChecksum(mBufferB, *size - 16);
    }
    NETAESDelete(&context);
    return result;
}

}  // namespace net
}  // namespace atn
