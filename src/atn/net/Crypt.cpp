#include "atn/net/Crypt.h"

// AES in the SDK. The context has 0x100 bytes.
extern "C" void fn_80699E24(unsigned char* context, const char* key, int keySize, const char* iv);
extern "C" void fn_80699E2C(unsigned char* context);
extern "C" void fn_80699E30(unsigned char* context, char* dest, const char* src, int size);
extern "C" void fn_80699EE8(unsigned char* context, char* dest, const char* src, int size);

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

    unsigned char context[0x100];
    fn_80699E24(context, processData(), getBlockSize(), iv);
    if (mode == 0) {
        fn_80699E30(context, mBufferA, buffer, *size);
        *size += 16;
    } else {
        fn_80699EE8(context, mBufferB, buffer, *size - 16);
        result = verifyChecksum(mBufferB, *size - 16);
    }
    fn_80699E2C(context);
    return result;
}

}  // namespace net
}  // namespace atn
