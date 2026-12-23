#include "MapPartsEfp.h"
#include "MemoryTag.h"
#include "atn/EffectManager.h"

extern "C" {
int strcmp(const char* lhs, const char* rhs);
int atoi(const char* str);
int rand(void);
}

MapPartsEfp* MapPartsEfp::SetTask(atn::Task* parent, int field48, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsEfp(parent, field48, csv);
    }
    return 0;
}

MapPartsEfp::MapPartsEfp(atn::Task* parent, int field48, atn::CsvTab& csv)
    : MapPartsBase(parent, field48), mModel(0), mPlayMode(0), mRandomRange(0), mPlayed(0) {
    mEfp.LoadRequest(csv.GetNextCell());
    const char* mode = csv.GetNextCell();
    if (strcmp(mode, "ONCE") == 0) {
        mPlayMode = 0;
    } else if (strcmp(mode, "RANDOM") == 0) {
        mPlayMode = 1;
        mRandomRange = atoi(csv.GetNextCell()) < 1 ? 1 : atoi(csv.GetNextCell());
    } else if (strcmp(mode, "LOOP") == 0) {
        mPlayMode = 2;
    }
}

MapPartsEfp::~MapPartsEfp() {}

bool MapPartsEfp::Query() {
    return !mEfp.IsLoading();
}

void MapPartsEfp::LoopExecute() {
    switch (mPlayMode) {
    case 0:
        if (mPlayed != 0) {
            return;
        }
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->mDirector.mUnk6C = 1;
        atn::EffectManager::instance_->PlayEfp(mEfp, mModel, 1.0f);
        atn::EffectManager::instance_->mDirector.mUnk6C = 0;
        mPlayed = 1;
        break;
    case 1:
        if (rand() % mRandomRange != 0) {
            return;
        }
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mEfp, mModel, 1.0f);
        break;
    case 2:
        if (atn::EffectManager::instance_->GroupCheck(this, 0) != 0) {
            return;
        }
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mEfp, mModel, 1.0f);
        break;
    default:
        break;
    }
}

void MapPartsEfp::Draw() {}
