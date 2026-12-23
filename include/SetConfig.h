#pragma once
#ifndef SETCONFIG_H
#define SETCONFIG_H

// Settings of the "SetConfig" debug folder, sizeof 0xAC. Partial layout.
class SetConfig {
public:
    static SetConfig* instance_;  // 0x8087F9C0

    unsigned char mPad00[0x20];
    int mUnk20;  // +0x20, 0..2: button that ends a charge (0x801A37DC)
    unsigned char mPad24[4];
    int mUnk28;  // +0x28, no protection from damage in mode 6, 5 (0x801533C8)
    unsigned char mPad2C[0x34];
    int mUnk60;  // +0x60, shows the numbers of the damage of the own side (0x80108C10)
    int mUnk64;  // +0x64, shows the numbers of the damage of the enemies (0x80108C10)
    unsigned char mPad68[0x44];
};

#endif  // SETCONFIG_H
