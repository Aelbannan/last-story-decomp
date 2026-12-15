#include "Event/EffectData.h"
#include "gmk/PlayEffect.h"

extern "C" char* strstr(const char*, const char*);
extern "C" Event::CommonObject* fn_80084320(unsigned int, unsigned int, const char*, const char*, int);
extern "C" Event::CommonObject* fn_802377B8(Event::CommonObject*);
extern "C" void fn_8023780C(Event::CommonObject*, const char*);
extern "C" Event::CommonObject* fn_80237518(Event::CommonObject*);
extern "C" void fn_80237654(Event::CommonObject*, const char*);
extern "C" void fn_8023781C(Event::CommonObject*);
extern "C" void fn_8023772C(Event::CommonObject*);
extern "C" void fn_802375C4(Event::CommonObject*, int);
extern "C" void fn_80473E8C(Event::CommonSubObject*, int);

extern const char lbl_8073E780[];

namespace Event {

static CommonObject* createObject() {
    return fn_80084320(0xC, 4, lbl_8073E780, lbl_8073E780, 0);
}

void EffectData::load() {
    const char* name = mName.c_str();
    char* efp = strstr(name, lbl_8073E780 + 5);
    char* eff = strstr(name, lbl_8073E780 + 10);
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
        if (((gmk::PlayEffectPartB*)mObject)->IsActiveB() != 0) {
            return 0;
        }
    }
    if (mType == 2) {
        if (((gmk::PlayEffectPartA*)mObject)->IsActiveA() != 0) {
            return 0;
        }
    }
    return 1;
}

}  // namespace Event
