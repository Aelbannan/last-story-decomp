// Auto-generated scaffold for homebutton::gui::EventHandler
// primary vtable: 0x80798D78  (2 virtuals)
// base:    unknown
#pragma once
#ifndef SCAFFOLD_HOMEBUTTON_GUI_EVENTHANDLER
#define SCAFFOLD_HOMEBUTTON_GUI_EVENTHANDLER

namespace homebutton {
    namespace gui {
        class Manager;
    }  // namespace gui
}  // namespace homebutton

namespace homebutton {
namespace gui {
class EventHandler {
public:
    virtual int onEvent(unsigned long p0, unsigned long p1, void* p2);  // slot 0 0x805C07D0
    virtual void setManager(homebutton::gui::Manager* p0);  // slot 1 0x805C1B90
};
}  // namespace gui
}  // namespace homebutton

#endif  // SCAFFOLD_HOMEBUTTON_GUI_EVENTHANDLER
