#pragma once
#ifndef HOMEBUTTONMENUUTIL_H
#define HOMEBUTTONMENUUTIL_H

#include <revolution/HBM.h>

// Functions of src/unk/unk_80440B24.cpp between HomeButtonMenu and the library. The names are unknown, also that of the
// header.
// 0x80440F64: loads the files and starts the library
void fn_80440F64(HBMDataInfo* info, unsigned char** soundData, unsigned char** soundBuffer);
void fn_804410C0(HBMDataInfo* info, unsigned char** soundData, unsigned char** soundBuffer);  // 0x804410C0: ends it
void fn_80441170(HBMControllerData* controllers);  // 0x80441170: opens the menu
int fn_804411DC(HBMControllerData* controllers);   // 0x804411DC: once per frame, number of the chosen button or -1
void fn_804413D4();                                // 0x804413D4: draws the menu

#endif  // HOMEBUTTONMENUUTIL_H
