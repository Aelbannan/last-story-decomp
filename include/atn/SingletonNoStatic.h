#ifndef ATN_SINGLETON_NO_STATIC_H
#define ATN_SINGLETON_NO_STATIC_H

#include "MemoryTag.h"

namespace atn {

// Empty base known from RTTI (atn::SingletonNoStatic<MP::PacketPackMP>). The pointer belongs to the class itself: those of
// the classes of Event::ActionProcessor are in the order of the classes (0x8087F8B0). The two functions are inlined in
// 0x8054E578 and 0x8054F384, their names are descriptive.
template <typename T>
class SingletonNoStatic {
public:
    static void Create() {
        if (T::instance_ == 0) {
            T::instance_ = new (MEMORY_TAG_1, "", "", 0) T;
        }
    }
    static void Delete() {
        if (T::instance_ != 0) {
            delete T::instance_;
            T::instance_ = 0;
        }
    }
};

}  // namespace atn

#endif  // ATN_SINGLETON_NO_STATIC_H
