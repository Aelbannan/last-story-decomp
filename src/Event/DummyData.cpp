#include "Event/DummyData.h"

namespace Event {

int DummyData::check() const {
    return 1;
}

void DummyData::release() {}

void DummyData::load() {}

}  // namespace Event
