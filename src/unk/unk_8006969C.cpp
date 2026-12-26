// Byte order of the processor: the two bytes are the number 1 on a little endian one.
static const unsigned char sUnk808809E8[] = {1, 0};

// 0x8006969C: is it big endian
extern "C" int fn_8006969C() {
    return *(const unsigned short*)sUnk808809E8 != 1;
}

// 0x800696B4: is it little endian
extern "C" int fn_800696B4() {
    return *(const unsigned short*)sUnk808809E8 == 1;
}
