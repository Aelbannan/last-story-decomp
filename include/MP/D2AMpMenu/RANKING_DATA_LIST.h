#pragma once
#ifndef MP_D2AMPMENU_RANKING_DATA_LIST_H
#define MP_D2AMPMENU_RANKING_DATA_LIST_H

namespace MP {
namespace D2AMpMenu {

struct RANKING_ENTRY {
    char mData[0x50];
};

class RANKING_DATA_LIST_BASE {
protected:
    int mField0;
    int mField4;
};

class RANKING_DATA_LIST : public RANKING_DATA_LIST_BASE {
public:
    virtual int getCount() = 0;
    virtual RANKING_ENTRY* getEntry(int index) = 0;
};

}  // namespace D2AMpMenu
}  // namespace MP

#endif  // MP_D2AMPMENU_RANKING_DATA_LIST_H
