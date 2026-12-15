#include "Event/EffectData.h"
#include "gmk/PlayEffect.h"

extern "C" char* strstr(const char*, const char*);
extern "C" Event::EffectObject* fn_80084320(unsigned int, unsigned int, const char*, const char*, int);
extern "C" Event::EffectObject* fn_802377B8(Event::EffectObject*);
extern "C" void fn_8023780C(Event::EffectObject*, const char*);
extern "C" Event::EffectObject* fn_80237518(Event::EffectObject*);
extern "C" void fn_80237654(Event::EffectObject*, const char*);
extern "C" void fn_8023781C(Event::EffectObject*);
extern "C" void fn_8023772C(Event::EffectObject*);
extern "C" void fn_802375C4(Event::EffectObject*, int);

extern const char lbl_8073E780[];

namespace Event {

static EffectObject* createObject() {
    return fn_80084320(0xC, 4, lbl_8073E780, lbl_8073E780, 0);
}

void EffectData::load() {
    const char* name = mName.c_str();
    char* efp = strstr(name, lbl_8073E780 + 5);
    char* eff = strstr(name, lbl_8073E780 + 10);
    if (efp > eff) {
        EffectObject* object = createObject();
        if (object != 0) {
            object = fn_802377B8(object);
        }
        mObject = object;
        fn_8023780C(object, name);
        mType = 1;
    } else if (efp < eff) {
        EffectObject* object = createObject();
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
            EffectObject* object = mObject;
            if (object != 0) {
                fn_8023781C(object);
                object->mSub.CommonSubObject::~CommonSubObject();
                ::operator delete(object);
            }
        } else if (mType == 2) {
            fn_8023772C(mObject);
            fn_802375C4(mObject, 1);
        }
        mObject = 0;
    }
}

int EffectData::check() const {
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
