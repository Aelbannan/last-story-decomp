#include "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_NEAR.h"

namespace MP {
namespace D2AMpMenu {

int RANKING_DATA_LIST_IMPL_NEAR::getCount() {
    return 30;
}

RANKING_ENTRY* RANKING_DATA_LIST_IMPL_NEAR::getEntry(int index) {
    if (index < 0 || index >= getCount()) {
        return 0;
    }
    return &mEntries[index];
}

}  // namespace D2AMpMenu
}  // namespace MP
