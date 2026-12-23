#include "Event/Manager.h"

#include "MemoryTag.h"

extern "C" void fn_8054F384();

namespace Event {

Manager* Manager::s_Instance;

Manager::~Manager() {
    s_Instance = 0;
    for (int i = 0; i < (int)mUnk23A0.size(); i++) {
        fn_8048D3A4(i);
    }
    for (int i = 0; i < (int)mUnk2394.size(); i++) {
        fn_8048DE54(i);
    }
    mUnk23A0.clear();
    mUnk2394.clear();
    fn_8054F384();
}

Manager* Manager::SetTask(atn::Task* parent) {
    if (s_Instance == 0) {
        s_Instance = new (MEMORY_TAG_4, "", "", 0) Manager(parent);
    }
    return s_Instance;
}

}  // namespace Event
