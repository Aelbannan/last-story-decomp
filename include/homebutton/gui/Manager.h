// Auto-generated scaffold for homebutton::gui::Manager
// primary vtable: 0x80797BE8  (14 virtuals)
// base:    homebutton::gui::Interface
#pragma once
#ifndef SCAFFOLD_HOMEBUTTON_GUI_MANAGER
#define SCAFFOLD_HOMEBUTTON_GUI_MANAGER

#include "homebutton/gui/Interface.h"

class KPADStatus;
namespace homebutton {
    namespace gui {
        class Component;
    }  // namespace gui
}  // namespace homebutton
namespace homebutton {
    namespace gui {
        class EventHandler;
    }  // namespace gui
}  // namespace homebutton

namespace homebutton {
namespace gui {
class Manager : public homebutton::gui::Interface {
public:
    virtual void create(void);  // slot 0 0x805C1B10
    virtual void init(void);  // slot 1 0x805C08E0
    virtual void calc(void);  // slot 2 0x805C0D20
    virtual void draw(float(&)[3][4] p0);  // slot 3 0x805C1B00
    virtual void draw(void);  // slot 4 0x805C0DA0
    virtual ~Manager();  // slot 5 0x805C0820
    virtual void addComponent(homebutton::gui::Component* p0);  // slot 6 0x805C0980
    virtual int delComponent(homebutton::gui::Component* p0);  // slot 7 0x805C0A60
    virtual void* getComponent(unsigned long p0);  // slot 8 0x805C0B00
    virtual void update(int p0, const KPADStatus* p1, float p2, float p3, void* p4);  // slot 9 0x805C1BA0
    virtual void update(int p0, float p1, float p2, unsigned long p3, unsigned long p4, unsigned long p5, void* p6);  // slot 10 0x805C0B30
    virtual int onEvent(unsigned long p0, unsigned long p1, void* p2);  // slot 11 0x805C07B0
    virtual void setAllComponentTriggerTarget(bool p0);  // slot 12 0x805C0E20
    virtual void setEventHandler(homebutton::gui::EventHandler* p0);  // slot 13 0x805C1B60
};
}  // namespace gui
}  // namespace homebutton

#endif  // SCAFFOLD_HOMEBUTTON_GUI_MANAGER
