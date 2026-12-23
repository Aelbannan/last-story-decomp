#include "Event/MovieData.h"

#include <stdio.h>

#include "atn/DrawHelper.h"

extern "C" Event::MovieTask* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" Event::String fn_8006B174(const Event::String& path);  // the part after the last slash
extern "C" int fn_8006AA20(const char*);
extern "C" int fn_8006A004(Event::String*, const char*, int, int);
extern const char lbl_8073E780[];

namespace Event {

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
        sprintf(text, "Movie : %s", mBuffer);
        atn::DrawHelper::instance_->DrawFont(100.0f, 200.0f, 0.0f, 20.0f, 20.0f, text, 0xFFFFFFFF, 1, 1, 0.0f, 0);
    }
}

void MovieData::load() {
    for (int i = 0; i < (int)mName.length(); i++) {
        if (mName.c_str()[i] == '\\') {
            mName.c_str()[i] = '/';
        }
    }
    MovieTask* obj = 0;
    CommonOwner* owner = mOwner;
    if (owner != 0) {
        obj = new (__nw__FUl9MemoryTagPCcPCci(0x70, 1, lbl_8073E780, lbl_8073E780, 0)) MovieTask(owner);
        if (obj != 0) {
            {
                String temp(fn_8006B174(mName));
                const char* str = temp.c_str();
                if (str != obj->mBuffer) {
                    memcpy(obj->mBuffer, str, strlen(str) + 1);
                }
            }
            if (fn_8006AA20(mName.c_str()) != 0) {
                obj->mSubObj = new (__nw__FUl9MemoryTagPCcPCci(0x98, 6, lbl_8073E780, lbl_8073E780, 0))
                    atn::VideoTHP(mName.c_str());
                if (fn_8006A004(&mName, lbl_8073E780 + 0xF, 0, strlen(lbl_8073E780 + 0xF)) == -1) {
                    obj->mSubObj->mUnk04 = 0;
                } else if (fn_8006A004(&mName, lbl_8073E780 + 0x14, 0, strlen(lbl_8073E780 + 0x14)) == -1) {
                    obj->mSubObj->mUnk04 = 2;
                } else {
                    obj->mSubObj->mUnk04 = 3;
                }
            }
        }
    }
    mObject = obj;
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
