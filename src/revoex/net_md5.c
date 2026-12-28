#include <revolution/OS.h>
#include <string.h>

// MD5. All names are descriptive.

typedef struct MD5Context {
    u32 state[4];   // +0x00
    u64 count;      // +0x10, bytes
    u8 buffer[64];  // +0x18
} MD5Context;

void NETMD5Init(MD5Context* context);
void NETMD5Update(MD5Context* context, const void* data, u32 size);
void NETMD5GetDigest(MD5Context* context, u8* digest);
void ProcessBlock(MD5Context* context);

#define F(x, y, z) (((x) & (y)) | ((z) & ~(x)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))
#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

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
void NETMD5Init(MD5Context* context) {
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
    context->count = 0;
}

// 0x80698F30
void NETMD5Update(MD5Context* context, const void* data, u32 size) {
    u32 used;
    u32 rest;
    s32 blocks;
    const u8* p = data;

    used = (u32)context->count & 63;
    context->count += size;
    rest = 64 - used;
    if (rest > size) {
        if (size != 0) {
            memcpy(context->buffer + used, p, size);
        }
        return;
    }
    memcpy(context->buffer + used, p, rest);
    ProcessBlock(context);
    size -= rest;
    p += rest;
    for (blocks = size >> 6; blocks > 0; blocks--) {
        memcpy(context->buffer, p, 64);
        p += 64;
        ProcessBlock(context);
    }
    size &= 63;
    if (size != 0) {
        memcpy(context->buffer, p, size);
    }
}

// 0x80699020
void NETMD5GetDigest(MD5Context* context, u8* digest) {
    static u8 sPadding[] = {0x80};
    u64 bits = context->count << 3;
    u32 used;
    u32 rest;

    NETMD5Update(context, sPadding, 1);
    used = (u32)context->count & 63;
    rest = 64 - used;
    if (rest < 8) {
        memset(context->buffer + used, 0, rest);
        ProcessBlock(context);
        used = 0;
        rest = 64;
    }
    if (rest > 8) {
        memset(context->buffer + used, 0, rest - 8);
    }
    ((u32*)context->buffer)[14] = SWAP32((u32)bits);
    ((u32*)context->buffer)[15] = SWAP32((u32)(bits >> 32));
    ProcessBlock(context);
    __stwbrx(context->state[0], digest, 0);
    __stwbrx(context->state[1], digest + 4, 0);
    __stwbrx(context->state[2], digest + 8, 0);
    __stwbrx(context->state[3], digest + 12, 0);
    memset(context, 0, sizeof(*context));
}

// Inline functions are needed here: the game loads the word before it works out the sum. Names are descriptive.
static inline u32 LoadLittle(u32* p) {
    return __lwbrx(p, 0);
}

static inline u32 StepF(u32 a, u32 b, u32 c, u32 d, u32* p, u32 k, int s) {
    return b + ROTATE_LEFT(a + F(b, c, d) + LoadLittle(p) + k, s);
}

static inline u32 StepG(u32 a, u32 b, u32 c, u32 d, u32* p, u32 k, int s) {
    return b + ROTATE_LEFT(a + G(b, c, d) + LoadLittle(p) + k, s);
}

static inline u32 StepH(u32 a, u32 b, u32 c, u32 d, u32* p, u32 k, int s) {
    return b + ROTATE_LEFT(a + H(b, c, d) + LoadLittle(p) + k, s);
}

static inline u32 StepI(u32 a, u32 b, u32 c, u32 d, u32* p, u32 k, int s) {
    return b + ROTATE_LEFT(a + I(b, c, d) + LoadLittle(p) + k, s);
}

// 0x80699148: one block
void ProcessBlock(MD5Context* context) {
    int i;
    int* index;
    u32 a = context->state[0];
    u32 b = context->state[1];
    u32 c = context->state[2];
    u32 d = context->state[3];
    u32* words = (u32*)context->buffer;
    u32* word = words;
    u32* sine = sSine;

    for (i = 0; i < 4; i++) {
        a = StepF(a, b, c, d, word++, sine[0], 7);
        d = StepF(d, a, b, c, word++, sine[1], 12);
        c = StepF(c, d, a, b, word++, sine[2], 17);
        b = StepF(b, c, d, a, word++, sine[3], 22);
        sine += 4;
    }
    index = sIndex;
    for (i = 0; i < 4; i++) {
        a = StepG(a, b, c, d, &words[index[0]], sine[0], 5);
        d = StepG(d, a, b, c, &words[index[1]], sine[1], 9);
        c = StepG(c, d, a, b, &words[index[2]], sine[2], 14);
        b = StepG(b, c, d, a, &words[index[3]], sine[3], 20);
        sine += 4;
        index += 4;
    }
    for (i = 0; i < 4; i++) {
        a = StepH(a, b, c, d, &words[index[0]], sine[0], 4);
        d = StepH(d, a, b, c, &words[index[1]], sine[1], 11);
        c = StepH(c, d, a, b, &words[index[2]], sine[2], 16);
        b = StepH(b, c, d, a, &words[index[3]], sine[3], 23);
        sine += 4;
        index += 4;
    }
    for (i = 0; i < 4; i++) {
        a = StepI(a, b, c, d, &words[index[0]], sine[0], 6);
        d = StepI(d, a, b, c, &words[index[1]], sine[1], 10);
        c = StepI(c, d, a, b, &words[index[2]], sine[2], 15);
        b = StepI(b, c, d, a, &words[index[3]], sine[3], 21);
        sine += 4;
        index += 4;
    }
    context->state[0] += a;
    context->state[1] += b;
    context->state[2] += c;
    context->state[3] += d;
}
