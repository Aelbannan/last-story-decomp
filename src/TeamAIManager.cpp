#include "TeamAIManager.h"

#include "MemoryTag.h"

TeamAIManager* TeamAIManager::instance_;
int TeamAIManager::mUnk8087FA04;

bool TeamAIManager::Query() {
    return true;
}

TeamAIManager::~TeamAIManager() {
    instance_ = 0;
}

inline TeamAIManager::TeamAIManager(atn::Task* parent)
    : atn::Task(parent), mUnk50(0), mFirst(0), mUnk58(0), mUnk5C(0), mUnk60(0), mDebugMode(0), mUnk6C(0) {
    mUnk8087FA04 = 0;
    mMindows.CreateFolder("TeamAI")->AddBool("DebugMode", &mDebugMode, 0, 0);
}

TeamAIManager* TeamAIManager::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_3, "", "", 0) TeamAIManager(parent);
    }
    return instance_;
}

TeamAIManager::Team::Team()
    : mUnk00(0), mUnk04(0), mPrev(0), mNext(0), mUnk210(0), mUnk214(31), mUnk218(0), mUnk23C(0), mSide(0xFF),
      mUnk23E(0), mUnk23F(0), mUnk240(0), mUnk241(0), mUnk243(0), mUnk244(0), mUnk245(2), mUnk248(0), mUnk24C(0),
      mUnk370(0), mUnk374(31) {}
