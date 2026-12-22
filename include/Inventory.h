#pragma once
#ifndef INVENTORY_H
#define INVENTORY_H

// Items of the party, sizeof 0xDFC4. The names are in LastWorld_tools.rso. No member is known yet.
class Inventory {
public:
    // One owned item; the type name is unknown.
    struct Unk80444804;

    int GetItemNum(int id) const;                  // 0x804444E8
    Unk80444804* GetItemStructForIndex(int index);  // 0x80444804

    static Inventory* instance_;  // 0x8087F4F0
};

#endif  // INVENTORY_H
