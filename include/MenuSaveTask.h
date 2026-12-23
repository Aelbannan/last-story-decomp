#pragma once
#ifndef MENUSAVETASK_H
#define MENUSAVETASK_H

#include "CampSaveLoad.h"

// sizeof 0x4D0. Creator 0x8011770C with the constructor inlined in it, destructor 0x801177E8, vtable 0x80779FE8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class MenuSaveTask : public CampSaveLoad {
public:
    explicit MenuSaveTask(atn::Task* parent);
    virtual ~MenuSaveTask();  // slot 0, 0x801177E8
    virtual void VFunc06();   // slot 6, 0x801178F4

    // 0x8011770C. Named like the creators in LastWorld_tools.rso.
    static MenuSaveTask* SetTask(atn::Task* parent);
};

#endif  // MENUSAVETASK_H
