#include <revolution/NWC24.h>

// Check of the friend code of the console. The name of the file is descriptive.

#define USER_ID_MASK 0x001FFFFFFFFFFFFFULL
#define USER_ID_XOR 0x00005E5E5E5E5E5EULL
#define MIXED_ID_XOR 0x0000B3B3B3B3B3B3ULL

#define CHECK_POLYNOMIAL 0x635ULL

static const u8 sNibbles[16] = {
    0x0D, 0x05, 0x09, 0x07, 0x00, 0x0F, 0x0A, 0x02, 0x0C, 0x03, 0x0E, 0x01, 0x08, 0x06, 0x0B, 0x04,
};

static u64 fn_806A1CD8(u64 userId);

static inline u64 GetByte(u64 value, int index) {
    return (value >> (index * 8)) & 0xFF;
}

static inline u64 SetByte(u64 value, int index, u8 byte) {
    return (value & ~(0xFFULL << (index * 8))) | ((u64)byte << (index * 8));
}

// 0x806A1C40: the friend code is valid if the remainder is 0
NWC24Err fn_806A1C40(u64 userId) {
    u64 id = fn_806A1CD8(userId);
    int i;

    for (i = 0; i < 43; i++) {
        if ((id >> (53 - (i + 1))) & 1) {
            id ^= CHECK_POLYNOMIAL << (42 - i);
        }
    }
    if (id != 0) {
        return NWC24_ERR_ID_CRC;
    }
    return NWC24_OK;
}

// 0x806A1CD8: undoes the mixing of the bits of a friend code
static u64 fn_806A1CD8(u64 userId) {
    u64 id;
    u8 byte;
    int i;

    userId &= USER_ID_MASK;
    userId ^= USER_ID_XOR;
    userId &= USER_ID_MASK;
    userId |= (userId & 1) << 53;
    userId >>= 1;

    id = userId;
    byte = GetByte(userId, 1);
    id = SetByte(id, 0, byte);
    byte = GetByte(userId, 5);
    id = SetByte(id, 1, byte);
    byte = GetByte(userId, 0);
    id = SetByte(id, 2, byte);
    byte = GetByte(userId, 4);
    id = SetByte(id, 3, byte);
    byte = GetByte(userId, 2);
    id = SetByte(id, 4, byte);
    byte = GetByte(userId, 3);
    id = SetByte(id, 5, byte);

    for (i = 0; i < 6; i++) {
        u8 packed = GetByte(id, i);
        u8 mapped = (sNibbles[(packed >> 4) & 0xF] << 4) | sNibbles[packed & 0xF];
        id = SetByte(id, i, mapped);
    }

    return (((id & 0x000007FFFFFFFFFFULL) << 10) | ((id >> 43) & 0x3FF)) ^ MIXED_ID_XOR;
}
