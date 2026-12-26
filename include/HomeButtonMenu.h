#pragma once
#ifndef HOMEBUTTONMENU_H
#define HOMEBUTTONMENU_H

#include "atn/IRender.h"
#include "atn/Texture.h"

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

class HomeButtonMenu : public atn::IRender {
public:
    virtual ~HomeButtonMenu();
    virtual void Render(atn::RenderManager* render);

    // Inlined in 0x80363DBC, the name is descriptive.
    bool IsOpen() const { return mField04.mField80 == 1; }

    static HomeButtonMenu* instance_;  // 0x8087F4E8

    HomeButtonMenuSub mField04;
    HomeButtonMenuField mField98;
    HomeButtonMenuField mField9C;
    atn::Texture mChildA0;
    int mFieldD0;
};

#endif  // HOMEBUTTONMENU_H
