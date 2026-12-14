#pragma once
#ifndef MP_D2AMPMENU_RANKING_DATA_LIST_IMPL_FRIEND_H
#define MP_D2AMPMENU_RANKING_DATA_LIST_IMPL_FRIEND_H

#include "MP/D2AMpMenu/RANKING_DATA_LIST.h"

namespace MP {
namespace D2AMpMenu {

class RANKING_DATA_LIST_IMPL_FRIEND : public MP::D2AMpMenu::RANKING_DATA_LIST {
public:
    virtual int getCount();
    virtual RANKING_ENTRY* getEntry(int index);

private:
    RANKING_ENTRY mEntries[65];
};

}  // namespace D2AMpMenu
}  // namespace MP

#endif  // MP_D2AMPMENU_RANKING_DATA_LIST_IMPL_FRIEND_H
