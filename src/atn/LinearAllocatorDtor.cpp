#include "atn/LinearAllocator.h"

namespace atn {

IAllocator* LinearAllocator::Destroy(int flag) {
    if (this != 0) {
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

}  // namespace atn
