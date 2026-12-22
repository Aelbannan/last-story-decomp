#include "Event/BehaviorFollow.h"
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
extern "C" CharaObject* fn_800128FC(ActorEntry* entry);
extern "C" void fn_805382C0__Q25Event6ActionFi(Vector3* out, BehaviorParam* param, int index);
extern "C" void fn_80538DC8__Q25Event6ActionFi(BehaviorParam* param, int index);
extern "C" void fn_80128A30(CharaMotion* motion, Vector3* vec, float rate, Vector3* target, int mode);
extern "C" void fn_801255C8(CharaMotion* motion);
extern "C" void fn_80010374(Vector3* out, ActorEntry* entry);
extern "C" void fn_80126214(CharaMotion* motion);
extern "C" void fn_8013CB68(CharaObject* chara, Vector3* vec, int mode, float scale);
extern "C" float fn_805F9920(Vector3* vec);
extern "C" float fn_805F9940(Vector3* vec);
extern "C" void fn_805F98D0(Vector3* dst, Vector3* src);
extern "C" void fn_805F8E70(float* mtx, int axis, float angle);
extern "C" void PSMTX44MultVec(float* mtx, Vector3* src, Vector3* dst);
extern "C" float fn_8068AEA4(float y, float x);

struct Mat34 {
    Vector3 axis[3];
    Vector3 position;
};

struct Mat44 {
    float m[4][4];
};

inline float SafeAtan2(float y, float x) {
    float angle;
    if (__fabsf(x) < 1.1920928955078125e-07f) {
        angle = (y > 0.0f) ? 1.5707963705062866f : -1.5707963705062866f;
    } else {
        angle = fn_8068AEA4(y, x);
    }
    return angle;
}

struct HeadingWork {
    Mat34 mat;
    Vector3 vec;
    float angle2;
    float angle1;
};

#define CALC_HEADING_ANGLES(dir, out) \
    do { \
        Vector3 normalized = *(dir); \
        fn_805F98D0(&normalized, &normalized); \
        Vector3 workVec = normalized; \
        HeadingWork work; \
        float rot[12]; \
        work.angle1 = SafeAtan2(workVec.x, workVec.z); \
        fn_805F8E70(rot, 0x79, -work.angle1); \
        work.mat.axis[0].x = rot[0]; \
        work.mat.axis[0].y = rot[1]; \
        work.mat.axis[0].z = rot[2]; \
        work.mat.axis[1].x = rot[4]; \
        work.mat.axis[1].y = rot[5]; \
        work.mat.axis[1].z = rot[6]; \
        work.mat.axis[2].x = rot[8]; \
        work.mat.axis[2].y = rot[9]; \
        work.mat.axis[2].z = rot[10]; \
        work.mat.position.x = rot[3]; \
        work.mat.position.y = rot[7]; \
        work.mat.position.z = rot[11]; \
        work.vec = workVec; \
        Mat44 mat44; \
        mat44.m[0][0] = rot[0]; \
        mat44.m[0][1] = rot[1]; \
        mat44.m[0][2] = rot[2]; \
        mat44.m[0][3] = rot[3]; \
        mat44.m[1][0] = rot[4]; \
        mat44.m[1][1] = rot[5]; \
        mat44.m[1][2] = rot[6]; \
        mat44.m[1][3] = rot[7]; \
        mat44.m[2][0] = rot[8]; \
        mat44.m[2][1] = rot[9]; \
        mat44.m[2][2] = rot[10]; \
        mat44.m[2][3] = rot[11]; \
        mat44.m[3][0] = 0.0f; \
        mat44.m[3][1] = 0.0f; \
        mat44.m[3][2] = 0.0f; \
        mat44.m[3][3] = 1.0f; \
        PSMTX44MultVec(&mat44.m[0][0], &work.vec, &work.vec); \
        work.angle2 = -SafeAtan2(work.vec.x, work.vec.z); \
        (out)->x = work.angle2; \
        (out)->y = work.angle1; \
        (out)->z = 0.0f; \
    } while (0)

inline int GetParamInt(BehaviorParam* param, int index) {
    BehaviorParamEntry* entry = (index < param->entryCount) ? &param->entries[index] : (BehaviorParamEntry*)0;
    return entry->intValue;
}

inline float GetParamFloat(BehaviorParam* param, int index) {
    BehaviorParamEntry* entry = (index < param->entryCount) ? &param->entries[index] : (BehaviorParamEntry*)0;
    return entry->floatValue;
}

inline ActorEntry* SearchActorList(ActorList* list, int key) {
    ActorEntry* found = (ActorEntry*)0;
    for (int i = 0; i < list->entryCount; i++) {
        found = &list->entries[i];
        if (found->entryId == key) {
            break;
        }
        found = (ActorEntry*)0;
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

int BehaviorFollow::vfunc1(BehaviorParam* param, int mode) {
    switch (mode) {
    case 0: {
        ActorEntry* found = FindActorEntry(param);
        if (fn_800128FC(found) != (CharaObject*)0) {
        Vector3 vec;
        fn_805382C0__Q25Event6ActionFi(&vec, param, 1);
        float velocity = GetParamFloat(param, 5);
        CharaMotion* motion = &fn_800128FC(found)->motion;
        fn_80128A30(motion, &vec, 0.0f, &vec, 8);
        motion->velocity = velocity;
        fn_801255C8(motion);
        found->raisedFlag = 0;
        }
    break;
    }
    case 6: {
        ActorList* list = fn_805381CC__Q25Event6ActionFv(param);
        int key = GetParamInt(param, 1);
        ActorEntry* found = SearchActorList(list, key);
        if (found->kind == 6) {
            fn_80538DC8__Q25Event6ActionFi(param, 2);
        }
    break;
    }
    }
    return 0;
}

int BehaviorFollow::vfunc0(BehaviorParam* param) {
    ActorEntry* found = FindActorEntry(param);
    CharaObject* chara = fn_800128FC(found);
    if (chara == (CharaObject*)0) {
        if (found->raisedFlag != 1) {
            found->raisedFlag = 1;
        }
        return 0;
    }
    CharaMotion* motion = &chara->motion;
    if (found->raisedFlag != 1) {
        Vector3 vec;
        fn_805382C0__Q25Event6ActionFi(&vec, param, 1);
        float dist = GetParamFloat(param, 5);
        Vector3 actorPos;
        fn_80010374(&actorPos, found);
        Vector3 diff;
        diff.x = vec.x - actorPos.x;
        diff.y = vec.y - actorPos.y;
        diff.z = vec.z - actorPos.z;
        if (fn_805F9920(&diff) > dist * dist) {
            fn_80128A30(motion, &vec, 0.0f, &vec, 8);
            motion->velocity = dist;
            fn_801255C8(motion);
            found->raisedFlag = 0;
        }
    }
    Vector3 localVec = chara->secondaryPosition;
    float scale = 0.0f;
    if (found->raisedFlag != 1) {
        if (motion->state != 0) {
            found->raisedFlag = 1;
        }
        Vector3 targetVec;
        fn_805382C0__Q25Event6ActionFi(&targetVec, param, 1);
        motion->targetPosition = targetVec;
        fn_80126214(motion);
        Vector3 cur = motion->currentPosition;
        scale = fn_805F9940(&cur);
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        if (scale > 0.10000000149011612f) {
            CALC_HEADING_ANGLES(&cur, &localVec);
        }
    } else {
        Vector3 diff;
        diff.x = motion->targetPosition.x - chara->position.x;
        diff.y = motion->targetPosition.y - chara->position.y;
        diff.z = motion->targetPosition.z - chara->position.z;
        float diffSq = fn_805F9920(&diff);
        if (__fabsf(diffSq) >= 1.1920928955078125e-07f) {
            CALC_HEADING_ANGLES(&diff, &localVec);
        }
    }
    float factor = (GetParamInt(param, 6) == 0) ? 0.5f : 1.0f;
    scale *= factor;
    fn_8013CB68(chara, &localVec, 0, scale);
    return 0;
}

}  // namespace Event
