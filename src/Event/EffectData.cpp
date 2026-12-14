#include "Event/EffectData.h"

extern "C" char* strstr(const char*, const char*);
extern "C" Event::CommonObject* fn_80084320(unsigned int, unsigned int, const char*, const char*, int);
extern "C" Event::CommonObject* fn_802377B8(Event::CommonObject*);
extern "C" void fn_8023780C(Event::CommonObject*, const char*);
extern "C" Event::CommonObject* fn_80237518(Event::CommonObject*);
extern "C" void fn_80237654(Event::CommonObject*, const char*);
extern "C" void fn_8023781C(Event::CommonObject*);
extern "C" void fn_8023772C(Event::CommonObject*);
extern "C" void fn_802375C4(Event::CommonObject*, int);
extern "C" int fn_80237874(Event::CommonObject*);
extern "C" int fn_802376D0(Event::CommonObject*);
extern "C" void fn_80473E8C(Event::CommonSubObject*, int);

namespace Event {

static CommonObject* createObject() {
    return fn_80084320(0xC, 4, "", "", 0);
}

void EffectData::load() {
    const char* name = mName.c_str();
    char* efp = strstr(name, ".efp");
    char* eff = strstr(name, ".eff");
    if (efp > eff) {
        CommonObject* object = createObject();
        if (object != 0) {
            object = fn_802377B8(object);
        }
        mObject = object;
        fn_8023780C(object, name);
        mType = 1;
    } else if (efp < eff) {
        CommonObject* object = createObject();
        if (object != 0) {
            object = fn_80237518(object);
        }
        mObject = object;
        fn_80237654(object, name);
        mType = 2;
    }
}

void EffectData::release() {
    if (mObject != 0) {
        if (mType == 1) {
            fn_8023781C(mObject);
            CommonObject* object = mObject;
            if (object != 0) {
                fn_8023781C(object);
                if (&object->mSub != 0) {
                    fn_80473E8C(&object->mSub, 0);
                }
                ::operator delete(object);
            }
        } else if (mType == 2) {
            fn_8023772C(mObject);
            fn_802375C4(mObject, 1);
        }
        mObject = 0;
    }
}

int EffectData::check() {
    if (mType == 1) {
        if (fn_80237874(mObject) != 0) {
            return 0;
        }
    }
    if (mType == 2) {
        if (fn_802376D0(mObject) != 0) {
            return 0;
        }
    }
    return 1;
}

}  // namespace Event
