#pragma once
#ifndef HOMEBUTTONMENU_H
#define HOMEBUTTONMENU_H

#include "atn/PostFxChild.h"

struct HomeButtonMenuSub {
    char mPad00[0x40];
    int mField40;
    char mPad44[0x3C];
    int mField80;
    int mField84;
    int mField88;
    int mField8C;
    char mPad90[4];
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

    HomeButtonMenuSub mField04;
    HomeButtonMenuField mField98;
    HomeButtonMenuField mField9C;
    atn::PostFxChild mChildA0;
    int mFieldD0;
};

#endif  // HOMEBUTTONMENU_H
