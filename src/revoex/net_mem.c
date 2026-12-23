#include <revolution/OS.h>

// Copies and fills memory with whole cache blocks. The name of the file is descriptive.

u8* fn_80698A2C(u8* dst, const u8* src, u32 size);
u8* fn_80698DEC(u8* dst, int value, u32 size);

// Block copy from a source that is n bytes behind a word.
#define COPY_UNALIGNED(n)                                   \
    {                                                       \
        u32 last = *(const u32*)(from - (n)) << ((n) * 8);  \
        const u32* s = (const u32*)(from + (4 - (n)));      \
                                                            \
        do {                                                \
            u32 a;                                          \
            u32 b;                                          \
                                                            \
            __dcbz(d, 0);                                   \
            a = s[0];                                       \
            b = s[1];                                       \
            d[0] = last | (a >> (32 - (n) * 8));            \
            d[1] = (a << ((n) * 8)) | (b >> (32 - (n) * 8)); \
            last = b << ((n) * 8);                          \
            a = s[2];                                       \
            b = s[3];                                       \
            d[2] = last | (a >> (32 - (n) * 8));            \
            d[3] = (a << ((n) * 8)) | (b >> (32 - (n) * 8)); \
            last = b << ((n) * 8);                          \
            a = s[4];                                       \
            b = s[5];                                       \
            d[4] = last | (a >> (32 - (n) * 8));            \
            d[5] = (a << ((n) * 8)) | (b >> (32 - (n) * 8)); \
            last = b << ((n) * 8);                          \
            a = s[6];                                       \
            b = s[7];                                       \
            d[6] = last | (a >> (32 - (n) * 8));            \
            d[7] = (a << ((n) * 8)) | (b >> (32 - (n) * 8)); \
            last = b << ((n) * 8);                          \
            s += 8;                                         \
            d += 8;                                         \
        } while (--blocks != 0);                            \
    }

static inline void CopySmall(u8* to, const u8* from, u32 size) {
    u32 words = size >> 2;
    u32 bytes = size & 3;

    if (words != 0) {
        do {
            *(u32*)to = *(const u32*)from;
            from += 4;
            to += 4;
        } while (--words != 0);
    }
    if (bytes != 0) {
        do {
            *to = *from;
            from++;
            to++;
        } while (--bytes != 0);
    }
}

static inline void FillSmall(u8* to, u32 value, u32 size) {
    u32 words = size >> 2;
    u32 bytes = size & 3;

    if (words != 0) {
        do {
            *(u32*)to = value;
            to += 4;
        } while (--words != 0);
    }
    if (bytes != 0) {
        do {
            *to = value;
            to++;
        } while (--bytes != 0);
    }
}

// 0x80698A2C: like memmove
u8* fn_80698A2C(u8* dst, const u8* src, u32 size) {
    u8* to = dst;
    const u8* from = src;

    if (to == from) {
        return dst;
    }
    if (to > from && to < from + size) {
        const u8* s = from + size;
        u8* d = to + size;
        u32 bytes = size & 3;
        u32 words = size >> 2;

        if (bytes != 0) {
            do {
                *--d = *--s;
            } while (--bytes != 0);
        }
        if (words != 0) {
            do {
                s -= 4;
                d -= 4;
                *(u32*)d = *(const u32*)s;
            } while (--words != 0);
        }
    } else {
        if ((to <= from - 32 || to >= from) && size >= 64) {
            u32 offset = (u32)to & 31;
            u32 blockSize;
            u32 blocks;
            u32* d;

            if (offset != 0) {
                offset = 32 - offset;
                CopySmall(to, from, offset);
                to += offset;
                from += offset;
                size -= offset;
            }
            d = (u32*)to;
            blockSize = size & ~31;
            blocks = size >> 5;
            switch ((u32)from & 3) {
                case 0: {
                    const u32* s = (const u32*)from;

                    do {
                        u32 a;
                        u32 b;

                        __dcbz(d, 0);
                        a = s[0];
                        b = s[1];
                        d[0] = a;
                        d[1] = b;
                        a = s[2];
                        b = s[3];
                        d[2] = a;
                        d[3] = b;
                        a = s[4];
                        b = s[5];
                        d[4] = a;
                        d[5] = b;
                        a = s[6];
                        b = s[7];
                        s += 8;
                        d[6] = a;
                        d[7] = b;
                        d += 8;
                    } while (--blocks != 0);
                    break;
                }
                case 1:
                    COPY_UNALIGNED(1);
                    break;
                case 2:
                    COPY_UNALIGNED(2);
                    break;
                case 3:
                    COPY_UNALIGNED(3);
                    break;
            }
            to += blockSize;
            from += blockSize;
            size -= blockSize;
        }
        CopySmall(to, from, size);
    }
    return dst;
}

// 0x80698DEC: like memset
u8* fn_80698DEC(u8* dst, int value, u32 size) {
    u8* to = dst;
    u32 word = value;

    if (size == 0) {
        return dst;
    }
    word = __rlwimi(word, word, 8, 16, 23);
    word = __rlwimi(word, word, 16, 0, 15);
    if (size >= 64) {
        u32 offset = (u32)to & 31;
        u32 blockSize;
        u32 blocks;
        u32* d;

        if (offset != 0) {
            offset = 32 - offset;
            FillSmall(to, word, offset);
            to += offset;
            size -= offset;
        }
        d = (u32*)to;
        blockSize = size & ~31;
        blocks = size >> 5;
        if (word == 0) {
            do {
                __dcbz(d, 0);
                d += 8;
            } while (--blocks != 0);
        } else {
            do {
                __dcbz(d, 0);
                d[0] = word;
                d[1] = word;
                d[2] = word;
                d[3] = word;
                d[4] = word;
                d[5] = word;
                d[6] = word;
                d[7] = word;
                d += 8;
            } while (--blocks != 0);
        }
        to += blockSize;
        size -= blockSize;
    }
    FillSmall(to, word, size);
    return dst;
}
