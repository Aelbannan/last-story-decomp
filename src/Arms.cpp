#include "Arms.h"

extern "C" {

char* fn_80044394(Arms* arms) {
    return arms->mVtable;
}

void fn_8004476C(Arms* arms, int arg0, int arg1) {
    arms->mField04 = arg0;
    arms->mField08 = arg1;
    arms->mField0C = 0;
}

void fn_80044BB0(Arms* arms) {
    if (arms->mState284 != 3) {
        return;
    }
    if (arms->mField17C == 0) {
        return;
    }
    fn_8008CD60(&arms->mField10);
}

ArmsVec3 fn_80044BD4(Arms* arms) {
    if (arms->mIndex278 < 0) {
        return ArmsVec3(arms->mField24, arms->mField34, arms->mField44);
    }
    ArmsCollisionEntry* entry = &arms->mEntries4C[arms->mIndex278];
    return ArmsVec3(entry->mX, entry->mY, entry->mZ);
}

char* fn_80044C30(Arms* arms, int index) {
    if (index < 0) {
        return 0;
    }
    return arms->mArray290[index];
}

int fn_80044C50(Arms* arms, ArmsContext* context) {
    int result = 0;
    ArmsSource* source = arms->mSource2A4;
    if (source != 0) {
        ArmsCheckable query = {};
        query.mKind = source->mField08;
        query.mFieldC = source->mField0C;
        if (fn_80045510(&query, context) != 0) {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}

int fn_80044E98(Arms* arms, int index, int arg0, int arg1, int arg2,
                ArmsOwner* owner, ArmsOther* other, ArmsParam* param) {
    ArmsPart* part = arms->mPart274;
    if (part == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 2) {
        return 0;
    }
    if (other != 0) {
        unsigned int state = (other->mField12A4 >> 22) & 1;
        if (state == 1 || (other->mField7EC & 1) != 0) {
            if (part->mEntries[index].mField0 == 0x10) {
                return 0;
            }
        }
    }
    return fn_80044FBC(&part->mEntries[index], arg0, arg1, arg2, owner, other,
                       param) != 0;
}

int fn_80044F54(Arms* arms, int index, ArmsContext* context) {
    ArmsPart* part = arms->mPart274;
    if (part == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 2) {
        return 0;
    }
    return fn_80045510(&part->mEntries[index], context) != 0;
}

void fn_800457A0() {}

}  // extern "C"
