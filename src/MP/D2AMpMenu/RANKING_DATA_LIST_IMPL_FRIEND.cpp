#include "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_FRIEND.h"

namespace MP {
namespace D2AMpMenu {

int RANKING_DATA_LIST_IMPL_FRIEND::getCount() {
    return 65;
}

RANKING_ENTRY* RANKING_DATA_LIST_IMPL_FRIEND::getEntry(int index) {
    if (index < 0 || index >= getCount()) {
        return 0;
    }
    return &mEntries[index];
}

}  // namespace D2AMpMenu
}  // namespace MP
