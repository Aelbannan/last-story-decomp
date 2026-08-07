// Auto-generated scaffold for homebutton::gui::PaneManager
// primary vtable: 0x80797B48  (23 virtuals)
// base:    homebutton::gui::Interface
#pragma once
#ifndef SCAFFOLD_HOMEBUTTON_GUI_PANEMANAGER
#define SCAFFOLD_HOMEBUTTON_GUI_PANEMANAGER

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
namespace nw4hbm {
    namespace lyt {
        class DrawInfo;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace lyt {
        class Layout;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace lyt {
        class Pane;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace ut {
        template <class T> class LinkList;
    }  // namespace ut
}  // namespace nw4hbm

namespace homebutton {
namespace gui {
class PaneManager : public homebutton::gui::Interface {
public:
    virtual void create(void);  // slot 0 0x805C1B10
    virtual void init(void);  // slot 1 0x805C08E0
    virtual void calc(void);  // slot 2 0x805C0D20
    virtual void draw(float(&)[3][4] p0);  // slot 3 0x805C1B00
    virtual void draw(void);  // slot 4 0x805C0DA0
    virtual ~PaneManager();  // slot 5 0x805C0EB0
    virtual void addComponent(homebutton::gui::Component* p0);  // slot 6 0x805C0980
    virtual int delComponent(homebutton::gui::Component* p0);  // slot 7 0x805C0A60
    virtual void* getComponent(unsigned long p0);  // slot 8 0x805C0B00
    virtual void update(int p0, const KPADStatus* p1, float p2, float p3, void* p4);  // slot 9 0x805C1BA0
    virtual void update(int p0, float p1, float p2, unsigned long p3, unsigned long p4, unsigned long p5, void* p6);  // slot 10 0x805C0B30
    virtual int onEvent(unsigned long p0, unsigned long p1, void* p2);  // slot 11 0x805C07B0
    virtual void setAllComponentTriggerTarget(bool p0);  // slot 12 0x805C0E20
    virtual void setEventHandler(homebutton::gui::EventHandler* p0);  // slot 13 0x805C1B60
    virtual void createLayoutScene(const nw4hbm::lyt::Layout& p0);  // slot 14 0x805C1090
    virtual void addLayoutScene(const nw4hbm::lyt::Layout& p0);  // slot 15 0x805C10C0
    virtual int delLayoutScene(const nw4hbm::lyt::Layout& p0);  // slot 16 0x805C13A0
    virtual void* getPaneComponentByPane(nw4hbm::lyt::Pane* p0);  // slot 17 0x805C14E0
    virtual void* getDrawInfo(void);  // slot 18 0x805C1760
    virtual void setDrawInfo(const nw4hbm::lyt::DrawInfo* p0);  // slot 19 0x805C1BB0
    virtual void setAllBoundingBoxComponentTriggerTarget(bool p0);  // slot 20 0x805C1560
    virtual int walkInChildren(nw4hbm::ut::LinkList<nw4hbm::lyt::Pane, 4>& p0);  // slot 21 0x805C10E0
    virtual int walkInChildrenDel(nw4hbm::ut::LinkList<nw4hbm::lyt::Pane, 4>& p0);  // slot 22 0x805C13C0
};
}  // namespace gui
}  // namespace homebutton

#endif  // SCAFFOLD_HOMEBUTTON_GUI_PANEMANAGER
