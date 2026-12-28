#include <revolution/OS.h>

// Error codes of the network start of the RevoEX net library. The name of the file is descriptive.

s32 fn_80698088(void);
s32 NCDiGetEnabledConfigList(u32* a, u32* b, u32* c);
s32 NETiGetConnectionTypeFromConfigList(u32 a, u32 b, u32 c);
s32 NETGetStartupErrorCode(s32 error);
s32 GetStartupErrorCode(s32 error, s32 code);
const char* NETGetRexPPCVersionPrintable(void);
s32 NETGetWirelessMacAddress(void);

static inline s32 GetFirstBit(u32 value) {
    s32 i;
    u32 bit;

    for (i = 0, bit = 1; i < 32; i++) {
        if (value & bit) {
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

// 0x806985B0: two digits for the first flag that is set
s32 NETiGetConnectionTypeFromConfigList(u32 a, u32 b, u32 c) {
    s32 code = 99;

    if (a != 0) {
        if (b == 0 && c == 0) {
            code = GetFirstBit(a) + 20;
        }
    } else if (b != 0) {
        if (c == 0) {
            code = GetFirstBit(b) + 30;
        }
    } else if (c != 0) {
        code = GetFirstBit(c) + 40;
    }
    return code;
}

// 0x80698828
s32 NETGetStartupErrorCode(s32 error) {
    s32 code = 99;
    u32 c;
    u32 b;
    u32 a;

    if (NCDiGetEnabledConfigList(&a, &b, &c) >= 0) {
        code = NETiGetConnectionTypeFromConfigList(a, b, c);
    }
    if (code < 0) {
        error = 0x80000000;
        code = 99;
    }
    return GetStartupErrorCode(error, code) - code;
}

// 0x806988A8
s32 GetStartupErrorCode(s32 error, s32 code) {
    if (error >= 0) {
        return 0;
    }
    switch (error) {
        case -45:
            return -50200;
        case -28:
            return -50300;
        case -62:
            return -50400;
        case -111:
            return -52700;
        case -121:
            if (code >= 20 && code < 30) {
                return -51400;
            }
            return -51000;
        case -39:
        case -48:
        case -76:
        case -112:
            if (code >= 20 && code < 30) {
                return -51400;
            }
            return -51300;
        case -100:
        case -101:
        case -102:
            return -52000;
        case 0x80000000:
            return -50100;
        default:
            OSReport("Unknown SOStartup Error: %d\n", error);
            return -50100;
    }
}

static const char* sRexVersion = "<< REX-PPC 2.4.255.0 (RevoEX-2.4) REL 090609111526 >>";

// 0x80698A20
const char* NETGetRexPPCVersionPrintable(void) {
    return sRexVersion;
}

// 0x80698A28
s32 NETGetWirelessMacAddress(void) {
    return fn_80698088();
}
