#include "MapPartsEfp.h"
#include "MemoryTag.h"
#include "gmk/PlayEffectPart.h"

namespace atn {
class ModelInstance;
}

extern "C" {
char* fn_8005B9CC(atn::CsvTab* csv);  // next field
int strcmp(const char* lhs, const char* rhs);
int atoi(const char* str);
int rand(void);
void fn_80232B7C(MapPartsEfp* target, int flag);
int fn_80239D58(gmk::PlayEffectGlobal* global, MapPartsEfp* target, int flag);
void PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(
    gmk::PlayEffectGlobal* manager, const atn::EfpFile* efp, const atn::ModelBase* model,
    const atn::ModelInstance* instance, const float* vecA, const float* vecB, const float* color,
    int a, int b, int c, float scale);
}

MapPartsEfp* MapPartsEfp::Create(atn::Task* parent, int field48, atn::CsvTab* csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsEfp(parent, field48, csv);
    }
    return 0;
}

MapPartsEfp::MapPartsEfp(atn::Task* parent, int field48, atn::CsvTab* csv)
    : MapPartsBase(parent, field48), mModel(0), mPlayMode(0), mRandomRange(0), mPlayed(0) {
    mEfp.LoadRequest(fn_8005B9CC(csv));
    const char* mode = fn_8005B9CC(csv);
    if (strcmp(mode, "ONCE") == 0) {
        mPlayMode = 0;
    } else if (strcmp(mode, "RANDOM") == 0) {
        mPlayMode = 1;
        mRandomRange = atoi(fn_8005B9CC(csv)) < 1 ? 1 : atoi(fn_8005B9CC(csv));
    } else if (strcmp(mode, "LOOP") == 0) {
        mPlayMode = 2;
    }
}

MapPartsEfp::~MapPartsEfp() {}

bool MapPartsEfp::Query() {
    return !mEfp.IsLoading();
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

    switch (mPlayMode) {
    case 0:
        if (mPlayed != 0) {
            return;
        }
        fn_80232B7C(this, 0);
        gmk::gPlayEffectGlobal->mFieldB8 = 1;
        const atn::ModelBase* modelA = mModel;
        v2a[0] = 0.0f;
        v2a[1] = 0.0f;
        v2a[2] = 0.0f;
        v1a[0] = 0.0f;
        v1a[1] = 0.0f;
        v1a[2] = 0.0f;
        v3a[0] = 1.0f;
        v3a[1] = 1.0f;
        v3a[2] = 1.0f;
        v3a[3] = 1.0f;
        PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(gmk::gPlayEffectGlobal, &mEfp, modelA, 0, v1a, v2a, v3a,
                    -1, -1, 1, 1.0f);
        gmk::gPlayEffectGlobal->mFieldB8 = 0;
        mPlayed = 1;
        break;
    case 1:
        if (rand() % mRandomRange != 0) {
            return;
        }
        fn_80232B7C(this, 0);
        const atn::ModelBase* modelB = mModel;
        v2b[0] = 0.0f;
        v2b[1] = 0.0f;
        v2b[2] = 0.0f;
        v1b[0] = 0.0f;
        v1b[1] = 0.0f;
        v1b[2] = 0.0f;
        v3b[0] = 1.0f;
        v3b[1] = 1.0f;
        v3b[2] = 1.0f;
        v3b[3] = 1.0f;
        PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(gmk::gPlayEffectGlobal, &mEfp, modelB, 0, v1b, v2b, v3b,
                    -1, -1, 1, 1.0f);
        break;
    case 2:
        if (fn_80239D58(gmk::gPlayEffectGlobal, this, 0) != 0) {
            return;
        }
        fn_80232B7C(this, 0);
        const atn::ModelBase* modelC = mModel;
        v2c[0] = 0.0f;
        v2c[1] = 0.0f;
        v2c[2] = 0.0f;
        v1c[0] = 0.0f;
        v1c[1] = 0.0f;
        v1c[2] = 0.0f;
        v3c[0] = 1.0f;
        v3c[1] = 1.0f;
        v3c[2] = 1.0f;
        v3c[3] = 1.0f;
        PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(gmk::gPlayEffectGlobal, &mEfp, modelC, 0, v1c, v2c, v3c,
                    -1, -1, 1, 1.0f);
        break;
    default:
        break;
    }
}

void MapPartsEfp::Draw() {}
