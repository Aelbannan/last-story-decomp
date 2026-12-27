#include "dwc/dwc_hash.h"

#include <string.h>

// MD5 of the OS libraries
typedef struct Md5Context {
    u32 mUnk00[22];
} Md5Context;

void fn_80698EF0(Md5Context* context);
void fn_80698F30(Md5Context* context, const void* data, u32 length);
void fn_80699020(Md5Context* context, u8* digest);

#define BLOCK_SIZE 64

#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define F1(b, c, d) (((b) & (c)) | (~(b) & (d)))
#define F2(b, c, d) ((b) ^ (c) ^ (d))
#define F3(b, c, d) (((b) & ((c) | (d))) | ((c) & (d)))

#define STEP(f, k, a, b, c, d, e, i)            \
    e = (w[i] + f(b, c, d)) + (ROTL(a, 5) + (e + k)); \
    b = ROTL(b, 30)

#define STEP5(f, k, i)                   \
    STEP(f, k, a, b, c, d, e, i);        \
    STEP(f, k, e, a, b, c, d, (i) + 1);  \
    STEP(f, k, d, e, a, b, c, (i) + 2);  \
    STEP(f, k, c, d, e, a, b, (i) + 3);  \
    STEP(f, k, b, c, d, e, a, (i) + 4)

#define STEP20(f, k, i)      \
    STEP5(f, k, i);          \
    STEP5(f, k, (i) + 5);    \
    STEP5(f, k, (i) + 10);   \
    STEP5(f, k, (i) + 15)

void fn_806AA7E0(u32* digest, const u8* data, int length) {
    u8 tail[BLOCK_SIZE * 2];
    u32 w[80];
    u32 h0 = 0x67452301;
    u32 h1 = 0xEFCDAB89;
    u32 h2 = 0x98BADCFE;
    u32 h3 = 0x10325476;
    u32 h4 = 0xC3D2E1F0;
    u32 a, b, c, d, e, temp;
    const u32* block;
    int remain;
    int pos;
    int i;

    // the end of the message with its padding and its length in bits
    pos = length & (BLOCK_SIZE - 1);
    if (pos > 0) {
        memcpy(tail, data + (length - pos), pos);
    }
    tail[pos++] = 0x80;
    if (pos <= 56) {
        memset(tail + pos, 0, 56 - pos);
        pos = 56;
    } else {
        memset(tail + pos, 0, 120 - pos);
        pos = 120;
    }
    tail[pos++] = 0;
    tail[pos++] = 0;
    tail[pos++] = 0;
    tail[pos++] = 0;
    tail[pos++] = (length >> 21) & 0xFF;
    tail[pos++] = (length >> 13) & 0xFF;
    tail[pos++] = (length >> 5) & 0xFF;
    tail[pos++] = (u8)(length << 3);

    // one less than a multiple of the block size if the end is one block only
    remain = ((length + 8) | (BLOCK_SIZE - 1)) + 1;
    if (pos == BLOCK_SIZE) {
        remain--;
    }

    while (remain > 0) {
        switch (remain) {
            case BLOCK_SIZE - 1:
                block = (const u32*)tail;
                break;
            case BLOCK_SIZE:
                block = (const u32*)tail + BLOCK_SIZE / sizeof(u32);
                break;
            case BLOCK_SIZE * 2:
                block = (const u32*)tail;
                break;
            default:
                block = (const u32*)data;
                data += BLOCK_SIZE;
                break;
        }

        for (i = 0; i < 16; i++) {
            w[i] = block[i];
        }
        for (i = 16; i < 80; i++) {
            temp = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
            w[i] = ROTL(temp, 1);
        }

        a = h0;
        b = h1;
        c = h2;
        d = h3;
        e = h4;
        STEP20(F1, 0x5A827999, 0);
        STEP20(F2, 0x6ED9EBA1, 20);
        STEP20(F3, 0x8F1BBCDC, 40);
        STEP20(F2, 0xCA62C1D6, 60);

        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
        remain -= BLOCK_SIZE;
    }

    digest[0] = h0;
    digest[1] = h1;
    digest[2] = h2;
    digest[3] = h3;
    digest[4] = h4;
}

void fn_806AB8B0(u8* digest, const void* data, u32 length) {
    Md5Context context;

    fn_80698EF0(&context);
    fn_80698F30(&context, data, length);
    fn_80699020(&context, digest);
}
