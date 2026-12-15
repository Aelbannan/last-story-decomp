#pragma once
#ifndef HOMEBUTTONMENU_H
#define HOMEBUTTONMENU_H

#include "atn/PostFxChild.h"

struct HomeButtonMenuSub {
    char mPad[0x94];
};

struct HomeButtonMenuField {
    char mPad[4];
};

class HomeButtonMenu {
public:
    virtual ~HomeButtonMenu();
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

private:
    HomeButtonMenuSub mField04;
    HomeButtonMenuField mField98;
    HomeButtonMenuField mField9C;
    atn::PostFxChild mChildA0;
};

#endif  // HOMEBUTTONMENU_H
