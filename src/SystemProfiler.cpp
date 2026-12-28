// Measures the time of the parts of a frame and the used memory. The names of the file and of its class are
// descriptive.
#include "SystemProfiler.h"
#include "atn/MemoryManager.h"

SystemProfiler::SystemProfiler() {}

void SystemProfiler::fn_805A6BD8() {}

void SystemProfiler::fn_805A6BDC() {
    mUnk78 = mUnk00.GetMicroSeconds();
    mUnk7C = mUnk18.GetMicroSeconds();
    mUnk80 = mUnk30.GetMicroSeconds();
    mUnk84 = mUnk48.GetMicroSeconds();
    mUnk88 = atn::MemoryManager::Instance()->mUnk138.GetField10();
    mUnk8C = atn::MemoryManager::Instance()->mUnk150.GetField10();
    mUnk90 = atn::MemoryManager::Instance()->mUnk168.GetField10();
}

float SystemProfiler::fn_805A6D14() const {
    return 1000000.0f / mUnk78;
}
