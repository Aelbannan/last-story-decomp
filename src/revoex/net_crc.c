#include <types.h>

// Checksums with a table. The name of the file is descriptive.

// 0x806A243C: table for CRC-8, highest bit first
void fn_806A243C(u8* table, u32 polynomial) {
    u32 i;
    u32 j;

    for (i = 0; i < 256; i++) {
        u32 value = i;

        for (j = 0; j < 8; j++) {
            if (value & 0x80) {
                value = (value << 1) ^ polynomial;
            } else {
                value <<= 1;
            }
        }
        table[i] = value;
    }
}

// 0x806A24DC: table for CRC-32, lowest bit first
void fn_806A24DC(u32* table, u32 polynomial) {
    u32 i;
    u32 j;

    for (i = 0; i < 256; i++) {
        u32 value = i;

        for (j = 0; j < 8; j++) {
            if (value & 1) {
                value = (value >> 1) ^ polynomial;
            } else {
                value >>= 1;
            }
        }
        table[i] = value;
    }
}

// 0x806A257C: CRC-8 of a buffer
u8 fn_806A257C(const u8* table, const void* data, u32 size) {
    const u8* p = data;
    u32 i;
    u32 crc = 0;

    for (i = 0; i < size; i++) {
        crc = table[(crc ^ *p++) & 0xFF];
    }

    return crc;
}

// 0x806A264C: CRC-32 of a buffer
u32 fn_806A264C(const u32* table, const void* data, u32 size) {
    const u8* p = data;
    u32 crc = 0xFFFFFFFF;
    u32 i;

    for (i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ *p++) & 0xFF];
    }

    return ~crc;
}
