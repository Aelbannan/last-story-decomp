// The name of the file is descriptive.

// Byte order of the processor: the two bytes are the number 1 on a little endian one.
static const unsigned char sUnk808809E8[] = {1, 0};

// 0x8006969C: is it big endian
int fn_8006969C() {
    return *(const unsigned short*)sUnk808809E8 != 1;
}

// 0x800696B4: is it little endian
int fn_800696B4() {
    return *(const unsigned short*)sUnk808809E8 == 1;
}
