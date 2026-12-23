#pragma once
#ifndef INVENTORY_H
#define INVENTORY_H

// Items of the party, sizeof 0xDFC4. The names are in LastWorld_tools.rso. Only one member is known yet.
class Inventory {
public:
    // One owned item; the type name is unknown.
    struct Unk80444804;

    int GetItemNum(int id) const;                  // 0x804444E8
    Unk80444804* GetItemStructForIndex(int index);  // 0x80444804

    unsigned char mUnk0000[0x6000];  // +0x0000, unknown
    int mUnk6000;                    // +0x6000, money (0x8044D6AC subtracts from it, 0 to 999999)

    static Inventory* instance_;  // 0x8087F4F0
};

#endif  // INVENTORY_H
