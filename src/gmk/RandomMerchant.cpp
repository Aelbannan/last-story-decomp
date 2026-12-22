#include "gmk/RandomMerchant.h"

namespace gmk {

void RandomMerchant::Draw() {
}

bool RandomMerchant::Slot5() {
    return false;
}

atn::Model* RandomMerchant::GetCurrentModel() {
    return &mModel;
}

} // namespace gmk
