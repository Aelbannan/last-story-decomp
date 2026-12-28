// The name of the file is that of the class, which is descriptive.
#include "RandomGenerator.h"

#include <revolution/os/OSTime.h>

#include "MemoryTag.h"
#include "std/ios_base/Init.h"

static RandomGenerator* sUnk8087EF60;

// Made at the first call.
RandomGenerator* GetRandomGenerator() {
    if (sUnk8087EF60 == 0) {
        sUnk8087EF60 = new (MEMORY_TAG_1, "", "", 0) RandomGenerator(OSGetTick(), 0.0, 1.0);
    }
    return sUnk8087EF60;
}
