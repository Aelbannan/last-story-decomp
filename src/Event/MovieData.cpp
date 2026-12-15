#include "Event/MovieData.h"

extern "C" void fn_800D2338(Event::MovieTask*);
extern "C" Event::MovieTask* fn_80084320(unsigned int, int, const char*, const char*, int);
extern "C" void fn_8006B174(Event::String*, Event::String*);
extern "C" int fn_8006AA20(const char*);
extern "C" Event::MovieSubObj* fn_800DCA70(Event::MovieSubObj*, const char*);
extern "C" char* memcpy(char*, const char*, unsigned int);
extern "C" int fn_8006A004(Event::String*, const char*, int, int);
extern const char lbl_8073E780[];

namespace Event {

void MovieData::load() {
    for (int i = 0; i < (int)mName.length(); i++) {
        if (mName.c_str()[i] == '\\') {
            mName.c_str()[i] = '/';
        }
    }
    MovieTask* obj = 0;
    CommonOwner* owner = mOwner;
    if (owner != 0) {
        obj = new (fn_80084320(0x70, 1, lbl_8073E780, lbl_8073E780, 0)) MovieTask(owner);
        if (obj != 0) {
            {
                String temp;
                fn_8006B174(&temp, &mName);
                const char* str = temp.c_str();
                if (str != obj->mBuffer) {
                    memcpy(obj->mBuffer, str, strlen(str) + 1);
                }
            }
            if (fn_8006AA20(mName.c_str()) != 0) {
                MovieSubObj* sub = new (fn_80084320(0x98, 6, lbl_8073E780, lbl_8073E780, 0)) MovieSubObj;
                if (sub != 0) {
                    sub = fn_800DCA70(sub, mName.c_str());
                }
                obj->mSubObj = sub;
                if (fn_8006A004(&mName, lbl_8073E780 + 0xF, 0, strlen(lbl_8073E780 + 0xF)) == -1) {
                    obj->mSubObj->mField04 = 0;
                } else if (fn_8006A004(&mName, lbl_8073E780 + 0x14, 0, strlen(lbl_8073E780 + 0x14)) == -1) {
                    obj->mSubObj->mField04 = 2;
                } else {
                    obj->mSubObj->mField04 = 3;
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
            fn_800D2338(mObject);
        }
        mObject = 0;
    }
}

int MovieData::check() const {
    return 1;
}

}  // namespace Event
