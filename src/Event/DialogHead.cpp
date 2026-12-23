#include "Event/DialogHead.h"

#include "MemoryTag.h"

namespace Event {

DialogHead* DialogHead::SetTask(atn::Task* parent, const CharaTask* chara) {
    if (parent != 0) {
        return new (MEMORY_TAG_4, "", "", 0) DialogHead(parent, chara);
    }
    return 0;
}

}  // namespace Event
