#include "Event/MovieData.h"

#include "MemoryTag.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"

#include <stdio.h>

namespace Event {

MovieTask::MovieTask(atn::Task* parent, const String& name) : atn::Task(parent), mType(2), mSubObj(0) {
    mName = atn::FileGetLeaf(name).c_str();
    if (atn::FileExist(name.c_str())) {
        mSubObj = new (MEMORY_TAG_6, "", "", 0) atn::VideoTHP(name.c_str());
        if (name.find("RTMV") != std::string::npos) {
            mSubObj->mUnk04 = name.find("ev5407") == std::string::npos ? 2 : 3;
        } else {
            mSubObj->mUnk04 = 0;
        }
    }
}

MovieTask::~MovieTask() {
    if (mSubObj != 0) {
        delete mSubObj;
    }
}

bool MovieTask::Query() {
    return --mType <= 0;
}

void MovieTask::Draw() {
    if (mSubObj != 0) {
        if (mSubObj->mUnk08 != 0) {
            mSubObj->VFunc08();
        }
    } else {
        char text[0x100];
        sprintf(text, "Movie : %s", mName.c_str());
        atn::DrawHelper::instance_->DrawFont(100.0f, 200.0f, 0.0f, 20.0f, 20.0f, text, 0xFFFFFFFF, 1, 1, 0.0f, 0);
    }
}

void MovieData::load() {
    for (int i = 0; i < (int)mName.length(); i++) {
        if (mName[i] == '\\') {
            mName[i] = '/';
        }
    }
    CommonOwner* owner = mOwner;
    mObject = owner != 0 ? new (MEMORY_TAG_1, "", "", 0) MovieTask(owner, mName) : 0;
}

void MovieData::release() {
    bool flag = ((mOwner->mFlags >> 26) & 1) != 0;
    if (mObject != 0) {
        if (flag) {
            mObject->DeleteTask();
        }
        mObject = 0;
    }
}

int MovieData::check() const {
    return 1;
}

void MovieTask::LoopExecute() {}

}  // namespace Event
