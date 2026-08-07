// Auto-generated scaffold for homebutton::gui::PaneComponent
// primary vtable: 0x80797AA0  (24 virtuals)
// base:    homebutton::gui::Interface
#pragma once
#ifndef SCAFFOLD_HOMEBUTTON_GUI_PANECOMPONENT
#define SCAFFOLD_HOMEBUTTON_GUI_PANECOMPONENT

#include "homebutton/gui/Interface.h"

class KPADStatus;
class Vec;
namespace homebutton {
    namespace gui {
        class Manager;
    }  // namespace gui
}  // namespace homebutton
namespace nw4hbm {
    namespace lyt {
        class Pane;
    }  // namespace lyt
}  // namespace nw4hbm

namespace homebutton {
namespace gui {
class PaneComponent : public homebutton::gui::Interface {
public:
    virtual void create(void);  // slot 0 0x805C1B10
    virtual void init(void);  // slot 1 0x805C0950
    virtual void calc(void);  // slot 2 0x805C0D90
    virtual void draw(float(&)[3][4] p0);  // slot 3 0x805C1B00
    virtual void draw(void);  // slot 4 0x805C1770
    virtual ~PaneComponent();  // slot 5 0x805C1010
    virtual void* getID(void);  // slot 6 0x805C07E0
    virtual bool isPointed(int p0);  // slot 7 0x805C0790
    virtual void setPointed(int p0, bool p1);  // slot 8 0x805C07F0
    virtual int onPoint(void);  // slot 9 0x805C0800
    virtual int offPoint(void);  // slot 10 0x805C0810
    virtual int onDrag(float p0, float p1);  // slot 11 0x805C1B40
    virtual int onMove(float p0, float p1);  // slot 12 0x805C07A0
    virtual int onTrig(unsigned long p0, Vec& p1);  // slot 13 0x805C0CF0
    virtual void setDraggingButton(unsigned long p0);  // slot 14 0x805C1B30
    virtual void update(int p0, const KPADStatus* p1, float p2, float p3, void* p4);  // slot 15 0x805C1B20
    virtual void update(int p0, float p1, float p2, unsigned long p3, unsigned long p4, unsigned long p5, void* p6);  // slot 16 0x805C0570
    virtual bool isTriggerTarger(void);  // slot 17 0x805C0CE0
    virtual void setTriggerTarget(bool p0);  // slot 18 0x805C0EA0
    virtual void setManager(homebutton::gui::Manager* p0);  // slot 19 0x805C0A50
    virtual bool isVisible(void);  // slot 20 0x805C1A20
    virtual int contain(float p0, float p1);  // slot 21 0x805C1630
    virtual void setPane(nw4hbm::lyt::Pane* p0);  // slot 22 0x805C1380
    virtual void* getPane(void);  // slot 23 0x805C1B50
};
}  // namespace gui
}  // namespace homebutton

#endif  // SCAFFOLD_HOMEBUTTON_GUI_PANECOMPONENT
