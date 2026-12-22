#include "Arms.h"

struct PlayEffectGlobal {
    unsigned char mPad0[0xB8];
    int mFieldB8;
};

struct Pmf {
    int mWords[3];
};

struct EffectVec3 {
    float mX;
    float mY;
    float mZ;
};

struct EffectVec4 {
    float mX;
    float mY;
    float mZ;
    float mW;
};

struct Global5590Thing;

struct Global5590Owner {
    unsigned char mPad0[0x5590];
    Global5590Thing* mField5590;
};

extern "C" {
extern PlayEffectGlobal* instance___Q23atn13EffectManager;
extern Global5590Owner* lbl_8087F430;
void GroupClear__Q23atn13EffectManagerFPCviUi(
    PlayEffectGlobal* effect, unsigned char* common, int arg0, int arg1);
void fn_80570A78(Global5590Thing* arg0, char* arg1);
extern Pmf lbl_80766768;
extern Pmf lbl_807773B4;
extern float lbl_80880858;
extern float lbl_8088085C;
int __ptmf_test(Pmf* pmf);
void fn_80232B7C(unsigned char* task, int arg);
void PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(PlayEffectGlobal* effect, char* field29C, unsigned char* task,
                 int arg0, EffectVec3* vec0, EffectVec3* vec1,
                 EffectVec4* vec2, int arg3, int arg4, int arg5);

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
    DrawRegister__Q23atn9ModelBaseFv(&arms->mField10);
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

void fn_80044CCC(Arms* arms) {
    Pmf method = (arms->mField29C == 0) ? lbl_80766768 : lbl_807773B4;
    if (__ptmf_test(&method) == 0) {
        return;
    }
    if (arms->mField2A0 != 0) {
        return;
    }
    if (instance___Q23atn13EffectManager == 0) {
        return;
    }
    instance___Q23atn13EffectManager->mFieldB8 = 2;
    fn_80232B7C(&arms->mField10, 0);
    EffectVec4 vec2;
    EffectVec3 vec1;
    EffectVec3 vec0;
    char* field29C = arms->mField29C;
    float zero = lbl_80880858;
    float one = lbl_8088085C;
    vec1.mX = zero;
    vec1.mY = zero;
    vec1.mZ = zero;
    vec0.mX = zero;
    vec0.mY = zero;
    vec0.mZ = zero;
    vec2.mX = one;
    vec2.mY = one;
    vec2.mZ = one;
    vec2.mW = one;
    PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(instance___Q23atn13EffectManager, field29C, &arms->mField10, 0,
                &vec0, &vec1, &vec2, -1, -1, 1);
    instance___Q23atn13EffectManager->mFieldB8 = 0;
    arms->mField2A0 = 1;
}

void fn_80044E0C(Arms* arms, int arg) {
    if (arms->mField2A0 == 0) {
        return;
    }
    if (instance___Q23atn13EffectManager == 0) {
        return;
    }
    instance___Q23atn13EffectManager->mFieldB8 = 2;
    GroupClear__Q23atn13EffectManagerFPCviUi(
        instance___Q23atn13EffectManager, &arms->mField10, 0, arg);
    instance___Q23atn13EffectManager->mFieldB8 = 0;
    arms->mField2A0 = 0;
    if (lbl_8087F430 != 0) {
        if (lbl_8087F430->mField5590 != 0) {
            fn_80570A78(lbl_8087F430->mField5590, arms->mField29C);
        }
    }
}

ArmsCheckable* fn_80045694(Arms* arms, int kind, int param, int id, int sub) {
    ArmsCheckable* result = 0;
    if (kind >= 0) {
        result = 0;
        int found = 0;
        for (int i = 0; i < 2; i++) {
            ArmsCheckable* entry = &arms->mPart274->mEntries[i];
            if (entry->mKind == kind &&
                (param < 0 || entry->mFieldC == param)) {
                result = entry;
                found = 1;
                break;
            }
        }
        if (found == 0) {
            return 0;
        }
    }
    if (id >= 0) {
        result = 0;
        int found = 0;
        for (int i = 0; i < 2; i++) {
            ArmsCheckable* entry = &arms->mPart274->mEntries[i];
            if (entry->mField0 == id && (sub < 0 || entry->mField4 == sub)) {
                result = entry;
                found = 1;
                break;
            }
        }
        if (found == 0) {
            return 0;
        }
    }
    return result;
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
