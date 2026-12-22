#include "Event/BehaviorGesture.h"
#include "atn/Vector3.h"

using atn::Vector3;

struct BehaviorParamEntry {
    int type;
    union {
        int intValue;
        float floatValue;
    };
};

struct BehaviorParam {
    unsigned char reserved0[8];
    BehaviorParam* nextParam;
    unsigned char reserved1[0x20];
    BehaviorParamEntry* entries;
    int entryCount;
};

struct ActorEntry;

struct ActorList {
    unsigned char reserved0[0x164];
    ActorEntry* entries;
    int entryCount;
};

struct CharaMotion {
    unsigned char reserved0[0x28];
    float velocity;
    int state;
    Vector3 targetPosition;
    unsigned char reserved1[0x58 - 0x3C];
    Vector3 currentPosition;
};

struct CharaObject {
    unsigned char reserved0[0x528];
    Vector3 position;
    Vector3 secondaryPosition;
    unsigned char reserved1[0xC64 - 0x540];
    CharaMotion motion;
};

struct ActorInner {
    unsigned char reserved0[0x48];
    CharaObject* chara;
};

struct ActorEntry {
    unsigned char reserved0[0x10];
    int handleId;
    int entryId;
    unsigned int flagsTopPad : 2;
    unsigned int raisedFlag : 1;
    unsigned int flagsBottomPad : 29;
    ActorInner* inner;
    int kind;
    unsigned char reserved1[0x1C0 - 0x24];
};

extern "C" ActorEntry* fn_805381A4__Q25Event6ActionFv(BehaviorParam* param);
extern "C" ActorList* fn_805381CC__Q25Event6ActionFv(BehaviorParam* param);
extern "C" ActorEntry* fn_800A555C(ActorEntry* owner, int mode, int id);
extern "C" ActorEntry* lbl_8087EF70;
extern "C" void fn_800119C0(ActorEntry* entry, int arg1, float time, float arg3, int value,
                            int arg5, int arg6, int count, int arg8, int arg9, int arg10);

inline int GetParamInt(BehaviorParam* param, int index) {
    BehaviorParamEntry* entry = (index < param->entryCount) ? &param->entries[index] : (BehaviorParamEntry*)0;
    return entry->intValue;
}

inline ActorEntry* SearchActorList(ActorList* list, int key) {
    ActorEntry* found = (ActorEntry*)0;
    for (int i = 0; i < list->entryCount; i++) {
        ActorEntry* entry = &list->entries[i];
        if (entry->entryId == key) {
            found = entry;
            break;
        }
    }
    return found;
}

inline ActorEntry* FindActorEntry(BehaviorParam* param) {
    ActorEntry* found = (ActorEntry*)fn_805381A4__Q25Event6ActionFv(param);
    ActorList* list = fn_805381CC__Q25Event6ActionFv(param);
    int key = found->handleId;
    for (int i = 0; i < list->entryCount; i++) {
        found = &list->entries[i];
        if (found->entryId == key) {
            break;
        }
        found = (ActorEntry*)0;
    }
    return found;
}

namespace Event {

int BehaviorGesture::vfunc0(BehaviorParam* param) {
    ActorEntry* found = FindActorEntry(param);
    int ids[4] = { GetParamInt(param, 0), GetParamInt(param, 2), GetParamInt(param, 4), GetParamInt(param, 6) };
    int values[4] = { GetParamInt(param, 1), GetParamInt(param, 3), GetParamInt(param, 5), GetParamInt(param, 7) };
    for (int i = 0; i < 4; i++) {
        ActorEntry* obj = fn_800A555C(lbl_8087EF70, 0, ids[i]);
        if (obj != (ActorEntry*)0) {
            fn_800119C0(found, 0, 1.0f, 0.0f, values[i], 0, 0, 10, 0, 0, 1);
        }
    }
    return 0;
}

int BehaviorGesture::vfunc1(BehaviorParam* param, int mode) {
    (void)param;
    (void)mode;
    return 0;
}

}  // namespace Event
