// Auto-generated scaffold for homebutton::HomeButtonEventHandler
// primary vtable: 0x80798D30  (2 virtuals)
// base:    homebutton::gui::EventHandler
#pragma once
#ifndef SCAFFOLD_HOMEBUTTON_HOMEBUTTONEVENTHANDLER
#define SCAFFOLD_HOMEBUTTON_HOMEBUTTONEVENTHANDLER

#include "homebutton/gui/EventHandler.h"

namespace homebutton {
    namespace gui {
        class Manager;
    }  // namespace gui
}  // namespace homebutton

namespace homebutton {
class HomeButtonEventHandler : public homebutton::gui::EventHandler {
public:
    virtual int onEvent(unsigned long p0, unsigned long p1, void* p2);  // slot 0 0x805CC5E0
    virtual void setManager(homebutton::gui::Manager* p0);  // slot 1 0x805C1B90
};
}  // namespace homebutton

#endif  // SCAFFOLD_HOMEBUTTON_HOMEBUTTONEVENTHANDLER
