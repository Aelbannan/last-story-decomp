#include "dwc/dwc_console.h"

#include "dwc/dwc_common.h"

#include <revolution/OS.h>

#define WORK_SIZE 0x4000
#define CODE_WORK_SIZE 0x8000

// State of the VF library: 1 if the game has started it already.
int fn_806A6740(void);
void fn_806A6600(void* work, u32 size);
void fn_806A66D0(void);

// Friend code of the console. Returns 0 if it could be read.
int fn_806A12E8(u64* code);

static BOOL sRead;
static u64 sFriendCode;

u64 fn_806AA690(void) {
    int state;
    void* buffer;
    void* work;

    if (!sRead) {
        state = fn_806A6740();
        buffer = fn_806A7370(3, WORK_SIZE, 32);
        work = fn_806A7370(3, CODE_WORK_SIZE, 32);
        sRead = TRUE;

        if (state != 1) {
            fn_806A6600(work, CODE_WORK_SIZE);
        }

        if (fn_806A12E8(&sFriendCode) == 0) {
            fn_806A76B0(DWC_UTIL, " get console friend code = %016lld\n", sFriendCode);
        } else {
            fn_806A76B0(DWC_UTIL, " failed to get console friend code.\n");
            sFriendCode = 0;
        }

        if (state != 1) {
            fn_806A66D0();
        }

        fn_806A7400(3, buffer, 0);
        fn_806A7400(3, work, 0);
    }

    return sFriendCode;
}

const char* fn_806AA7C0(void) {
    return "Wii";
}

const char* fn_806AA7D0(void) {
    return OSGetAppGamename();
}
