#include <revolution/OS.h>
#include <string.h>

// MD5. All names are descriptive.

typedef struct MD5Context {
    u32 state[4];   // +0x00
    u64 count;      // +0x10, bytes
    u8 buffer[64];  // +0x18
} MD5Context;

void fn_80698EF0(MD5Context* context);
void fn_80698F30(MD5Context* context, const u8* data, u32 size);
void fn_80699020(MD5Context* context, u8* digest);
void fn_80699148(MD5Context* context);

#define F(x, y, z) (((x) & (y)) | ((z) & ~(x)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))
#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define STEP(f, a, b, c, d, x, k, s) (a) = (b) + ROTATE_LEFT((x) + (k) + (a) + f((b), (c), (d)), (s))

#define SWAP32(x) (((x) >> 24) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))

static u32 sSine[64] = {
    0xD76AA478, 0xE8C7B756, 0x242070DB, 0xC1BDCEEE, 0xF57C0FAF, 0x4787C62A, 0xA8304613, 0xFD469501,
    0x698098D8, 0x8B44F7AF, 0xFFFF5BB1, 0x895CD7BE, 0x6B901122, 0xFD987193, 0xA679438E, 0x49B40821,
    0xF61E2562, 0xC040B340, 0x265E5A51, 0xE9B6C7AA, 0xD62F105D, 0x02441453, 0xD8A1E681, 0xE7D3FBC8,
    0x21E1CDE6, 0xC33707D6, 0xF4D50D87, 0x455A14ED, 0xA9E3E905, 0xFCEFA3F8, 0x676F02D9, 0x8D2A4C8A,
    0xFFFA3942, 0x8771F681, 0x6D9D6122, 0xFDE5380C, 0xA4BEEA44, 0x4BDECFA9, 0xF6BB4B60, 0xBEBFBC70,
    0x289B7EC6, 0xEAA127FA, 0xD4EF3085, 0x04881D05, 0xD9D4D039, 0xE6DB99E5, 0x1FA27CF8, 0xC4AC5665,
    0xF4292244, 0x432AFF97, 0xAB9423A7, 0xFC93A039, 0x655B59C3, 0x8F0CCC92, 0xFFEFF47D, 0x85845DD1,
    0x6FA87E4F, 0xFE2CE6E0, 0xA3014314, 0x4E0811A1, 0xF7537E82, 0xBD3AF235, 0x2AD7D2BB, 0xEB86D391,
};

static int sIndex[48] = {
    1, 6, 11, 0, 5, 10, 15, 4, 9, 14, 3, 8, 13, 2, 7, 12,
    5, 8, 11, 14, 1, 4, 7, 10, 13, 0, 3, 6, 9, 12, 15, 2,
    0, 7, 14, 5, 12, 3, 10, 1, 8, 15, 6, 13, 4, 11, 2, 9,
};

// 0x80698EF0
void fn_80698EF0(MD5Context* context) {
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
    context->count = 0;
}

// 0x80698F30
void fn_80698F30(MD5Context* context, const u8* data, u32 size) {
    u64 count = context->count;
    u32 used;
    u32 rest;
    s32 blocks;

    context->count = count + size;
    used = (u32)count & 63;
    rest = 64 - used;
    if (rest > size) {
        if (size != 0) {
            memcpy(context->buffer + used, data, size);
        }
        return;
    }
    memcpy(context->buffer + used, data, rest);
    fn_80699148(context);
    size -= rest;
    data += rest;
    for (blocks = size >> 6; blocks > 0; blocks--) {
        memcpy(context->buffer, data, 64);
        data += 64;
        fn_80699148(context);
    }
    size &= 63;
    if (size != 0) {
        memcpy(context->buffer, data, size);
    }
}

// 0x80699020
void fn_80699020(MD5Context* context, u8* digest) {
    static u8 sPadding[] = {0x80};
    u64 bits = context->count << 3;
    u32 used;
    u32 rest;

    fn_80698F30(context, sPadding, 1);
    used = (u32)context->count & 63;
    rest = 64 - used;
    if (rest < 8) {
        memset(context->buffer + used, 0, rest);
        fn_80699148(context);
        used = 0;
        rest = 64;
    }
    if (rest > 8) {
        memset(context->buffer + used, 0, rest - 8);
    }
    ((u32*)context->buffer)[14] = SWAP32((u32)bits);
    ((u32*)context->buffer)[15] = SWAP32((u32)(bits >> 32));
    fn_80699148(context);
    __stwbrx(context->state[0], digest, 0);
    __stwbrx(context->state[1], digest + 4, 0);
    __stwbrx(context->state[2], digest + 8, 0);
    __stwbrx(context->state[3], digest + 12, 0);
    memset(context, 0, sizeof(*context));
}

// 0x80699148: one block
void fn_80699148(MD5Context* context) {
    u32* words = (u32*)context->buffer;
    u32* word = words;
    u32* sine = sSine;
    int* index;
    u32 a = context->state[0];
    u32 b = context->state[1];
    u32 c = context->state[2];
    u32 d = context->state[3];
    int i;

    for (i = 0; i < 4; i++) {
        STEP(F, a, b, c, d, __lwbrx(word, 0), sine[0], 7);
        word++;
        STEP(F, d, a, b, c, __lwbrx(word, 0), sine[1], 12);
        word++;
        STEP(F, c, d, a, b, __lwbrx(word, 0), sine[2], 17);
        word++;
        STEP(F, b, c, d, a, __lwbrx(word, 0), sine[3], 22);
        word++;
        sine += 4;
    }
    index = sIndex;
    for (i = 0; i < 4; i++) {
        word = words + index[0];
        STEP(G, a, b, c, d, __lwbrx(word, 0), sine[0], 5);
        word = words + index[1];
        STEP(G, d, a, b, c, __lwbrx(word, 0), sine[1], 9);
        word = words + index[2];
        STEP(G, c, d, a, b, __lwbrx(word, 0), sine[2], 14);
        word = words + index[3];
        STEP(G, b, c, d, a, __lwbrx(word, 0), sine[3], 20);
        sine += 4;
        index += 4;
    }
    for (i = 0; i < 4; i++) {
        word = words + index[0];
        STEP(H, a, b, c, d, __lwbrx(word, 0), sine[0], 4);
        word = words + index[1];
        STEP(H, d, a, b, c, __lwbrx(word, 0), sine[1], 11);
        word = words + index[2];
        STEP(H, c, d, a, b, __lwbrx(word, 0), sine[2], 16);
        word = words + index[3];
        STEP(H, b, c, d, a, __lwbrx(word, 0), sine[3], 23);
        sine += 4;
        index += 4;
    }
    for (i = 0; i < 4; i++) {
        word = words + index[0];
        STEP(I, a, b, c, d, __lwbrx(word, 0), sine[0], 6);
        word = words + index[1];
        STEP(I, d, a, b, c, __lwbrx(word, 0), sine[1], 10);
        word = words + index[2];
        STEP(I, c, d, a, b, __lwbrx(word, 0), sine[2], 15);
        word = words + index[3];
        STEP(I, b, c, d, a, __lwbrx(word, 0), sine[3], 21);
        sine += 4;
        index += 4;
    }
    context->state[0] += a;
    context->state[1] += b;
    context->state[2] += c;
    context->state[3] += d;
}
