#include <revolution/VF/VFInternal.h>

static int VFipf_sys_set; // a structure with the member flock_count in the published source

// 0x806A65E0
void VFiPF_InitLockFile(void) {
    VFipf_sys_set = 0;
}

// 0x806A65F0: pf_system.c in the published source
void VFiPFSYS_initializeSYS(void) {}
