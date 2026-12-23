#pragma once
#ifndef COSTUMEEDITPARAM_H
#define COSTUMEEDITPARAM_H

// What the player has changed on one piece of armor, sizeof 0x2C8. The names of the three types are in
// LastWorld_tools.rso (__ct__9Protector..., GetProtectorEditParam__9InventoryFi); member names are descriptive.
struct CostumeEditParam {
    // Colour of one line of db::CostumeEditInfo::mColors, sizeof 0x14.
    struct ColorEditParam {
        short mUnk00;  // +0x00, -1
        short mUnk02;  // +0x02, 0
        float mUnk04;  // +0x04, -1
        float mUnk08;  // +0x08, 1
        float mUnk0C;  // +0x0C, 1
        float mUnk10;  // +0x10, -1
    };

    unsigned int mOptions;        // +0x000, one bit for every option part that is visible, -1
    ColorEditParam mColors[32];   // +0x004
    int mUnk284;                  // +0x284, 0
    short mUnk288;                // +0x288, 0
    unsigned char mUnk28A[0x3E];  // +0x28A, not written by the constructor
};

// The same with its place in the inventory, sizeof 0x2D4.
class CostumeEditParamSet {
public:
    CostumeEditParamSet();   // 0x803BB3C0
    ~CostumeEditParamSet();  // 0x80119ECC

    int mUnk000[3];           // +0x000, -1
    CostumeEditParam mParam;  // +0x00C
};

#endif  // COSTUMEEDITPARAM_H
