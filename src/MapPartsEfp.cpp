#include "MapPartsEfp.h"
#include "gmk/PlayEffectPart.h"

extern "C" char* fn_8005B9CC(atn::CsvTab* csv);
extern "C" int strcmp(const char* lhs, const char* rhs);
extern "C" int atoi(const char* str);
extern "C" int rand(void);
extern "C" const char lbl_807569FC[];
extern "C" const float lbl_808870D0;
extern "C" const float lbl_808870D4;
extern "C" MapPartsEfp* fn_80084320(unsigned int size, int align, const char* file,
                                    const char* func, int line);
extern "C" void fn_80232B7C(MapPartsEfp* target, int flag);
extern "C" int fn_80239D58(gmk::PlayEffectGlobal* global, MapPartsEfp* target, int flag);
extern "C" void fn_8023A8B4(gmk::PlayEffectGlobal* global, MapPartsEfpPart* part,
                            atn::Task* task, int flag, float* vecA, float* vecB,
                            float* color, int a, int b, int c, float pitch);

MapPartsEfp::MapPartsEfp(atn::Task* parent, int field48, atn::CsvTab* csv)
    : MapPartsBase(parent, field48) {
    fn_802377B8(&mField50);
    mField5C = 0;
    mField60 = 0;
    mField64 = 0;
    mField68 = 0;
    fn_8023780C(&mField50, fn_8005B9CC(csv));
    const char* name = fn_8005B9CC(csv);
    if (strcmp(name, lbl_807569FC + 1) == 0) {
        mField60 = 0;
    } else if (strcmp(name, lbl_807569FC + 6) == 0) {
        int value = 1;
        mField60 = 1;
        if (atoi(fn_8005B9CC(csv)) >= 1) {
            value = atoi(fn_8005B9CC(csv));
        }
        mField64 = value;
    } else if (strcmp(name, lbl_807569FC + 13) == 0) {
        mField60 = 2;
    }
}

MapPartsEfp* MapPartsEfp::Create(atn::Task* parent, int field48, atn::CsvTab* csv) {
    MapPartsEfp* result;
    if (parent != 0) {
        const char* nameBase = lbl_807569FC;
        result = new (fn_80084320(0x70, 0xC, nameBase, nameBase, 0))
            MapPartsEfp(parent, field48, csv);
    } else {
        result = 0;
    }
    return result;
}

bool MapPartsEfp::Query() {
    return !IsActiveB__Q23gmk15PlayEffectPartBFv(&mField50);
}

void MapPartsEfp::LoopExecute() {
    float v3a[4];
    float v2a[3];
    float v1a[3];
    float v3b[4];
    float v2b[3];
    float v1b[3];
    float v3c[4];
    float v2c[3];
    float v1c[3];

    switch (mField60) {
    case 0:
        if (mField68 != 0) {
            return;
        }
        fn_80232B7C(this, 0);
        gmk::gPlayEffectGlobal->mFieldB8 = 1;
        atn::Task* taskA = mField5C;
        v2a[0] = lbl_808870D0;
        v2a[1] = lbl_808870D0;
        v2a[2] = lbl_808870D0;
        v1a[0] = lbl_808870D0;
        v1a[1] = lbl_808870D0;
        v1a[2] = lbl_808870D0;
        v3a[0] = lbl_808870D4;
        v3a[1] = lbl_808870D4;
        v3a[2] = lbl_808870D4;
        v3a[3] = lbl_808870D4;
        fn_8023A8B4(gmk::gPlayEffectGlobal, &mField50, taskA, 0, v1a, v2a, v3a,
                    -1, -1, 1, lbl_808870D4);
        gmk::gPlayEffectGlobal->mFieldB8 = 0;
        mField68 = 1;
        break;
    case 1:
        if (rand() % mField64 != 0) {
            return;
        }
        fn_80232B7C(this, 0);
        atn::Task* taskB = mField5C;
        v2b[0] = lbl_808870D0;
        v2b[1] = lbl_808870D0;
        v2b[2] = lbl_808870D0;
        v1b[0] = lbl_808870D0;
        v1b[1] = lbl_808870D0;
        v1b[2] = lbl_808870D0;
        v3b[0] = lbl_808870D4;
        v3b[1] = lbl_808870D4;
        v3b[2] = lbl_808870D4;
        v3b[3] = lbl_808870D4;
        fn_8023A8B4(gmk::gPlayEffectGlobal, &mField50, taskB, 0, v1b, v2b, v3b,
                    -1, -1, 1, lbl_808870D4);
        break;
    case 2:
        if (fn_80239D58(gmk::gPlayEffectGlobal, this, 0) != 0) {
            return;
        }
        fn_80232B7C(this, 0);
        atn::Task* taskC = mField5C;
        v2c[0] = lbl_808870D0;
        v2c[1] = lbl_808870D0;
        v2c[2] = lbl_808870D0;
        v1c[0] = lbl_808870D0;
        v1c[1] = lbl_808870D0;
        v1c[2] = lbl_808870D0;
        v3c[0] = lbl_808870D4;
        v3c[1] = lbl_808870D4;
        v3c[2] = lbl_808870D4;
        v3c[3] = lbl_808870D4;
        fn_8023A8B4(gmk::gPlayEffectGlobal, &mField50, taskC, 0, v1c, v2c, v3c,
                    -1, -1, 1, lbl_808870D4);
        break;
    default:
        break;
    }
}

void MapPartsEfp::Draw() {}
