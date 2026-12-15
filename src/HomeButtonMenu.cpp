#include "HomeButtonMenu.h"

extern "C" void fn_804410C0(HomeButtonMenuSub*, HomeButtonMenuField*, HomeButtonMenuField*);
extern "C" atn::PostFxChild* fn_800D5808(atn::PostFxChild*, int);
extern "C" void fn_804413D4(HomeButtonMenu*);

HomeButtonMenu::~HomeButtonMenu() {
    fn_804410C0(&mField04, &mField98, &mField9C);
    fn_800D5808(&mChildA0, -1);
}

void HomeButtonMenu::Render() {
    fn_804413D4(this);
}
