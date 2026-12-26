#include <revolution/VF/VFInternal.h>

int VFipf2_init_prfile2(u32 config, void* param) {
    int error = fn_806A5EF0(config, param);

    if (error == 0) {
        fn_806A65F0();
    }

    return fn_806A6590(error);
}
