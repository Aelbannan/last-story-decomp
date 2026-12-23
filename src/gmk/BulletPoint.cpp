#include "gmk/BulletPoint.h"

#include <math.h>
#include <stdlib.h>

#include "BattleTask.h"
#include "Bullet.h"
#include "Config.h"
#include "EnemyManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "Random.h"
#include "atn/MatrixUtil.h"
#include "atn/static_vector.h"
#include "db/Database.h"

extern "C" {
const atn::EffFile* fn_800EFD04(int id);  // effect of the bullet
const atn::EfpFile* fn_800EFDA0(int id);
}

namespace gmk {

BulletPoint* BulletPoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) BulletPoint(parent, point);
    }
    return 0;
}

BulletPoint::~BulletPoint() {}

bool BulletPoint::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void BulletPoint::LoopExecute() {
    if (!Slot22()) {
        return;
    }
    mUnkF8++;
    if (mUnkF8 <= mPoint->mIntParams[2]) {
        return;
    }
    mUnkF8 = 0;
    Bullet* bullet = BattleTask::instance_->fn_801010A0();
    if (bullet == 0) {
        return;
    }
    const db::Skill* skill = db::GetSkill(mPoint->mIntParams[0]);
    atn::Vector3 target;
    const gs::WarpPoint* point = GameTask::instance_->FindPoint(mPoint->mIntParams[1]);
    if (point != 0) {
        target = point->mPosition;
    } else {
        atn::static_vector<CharaTask*, 16> charas;
        if (mPoint->mIntParams[3] == 2) {
            for (EnemyTask* chara = EnemyManager::instance_->GetHead(); chara != 0; chara = chara->GetNext()) {
                if (chara->IsUnkD()) {
                    charas.push_back(chara);
                    if (charas.size() >= 16) {
                        break;
                    }
                }
            }
        } else {
            for (PlayerTask* chara = PlayerManager::instance_->GetHead(); chara != 0; chara = chara->GetNext()) {
                if (chara->IsUnkD()) {
                    charas.push_back(chara);
                    if (charas.size() >= 16) {
                        break;
                    }
                }
            }
        }
        if (charas.empty()) {
            return;
        }
        target = charas[rand() % charas.size()]->mPosition;
    }
    atn::Vector3 offset(0.0f, 0.0f, mPoint->mFloatParams[0] * RANDOM_RATE());
    offset.fn_80011410(atn::RotMatrix('y', 2.0f * (float)M_PI * RANDOM_RATE()));
    target += offset;
    float speed = skill->mEffect.mUnk38;
    atn::Vector3 direction;
    if (skill->mUnk02 == 1) {
        // Thrown: the bullet falls on the target.
        direction = target - mPoint->mPosition;
        direction.y = 0.0f;
        float time = direction.fn_8000D3A4() / speed;
        float height = mPoint->mPosition.y - target.y;
        float y = time * (-0.5f * Config::instance_->GetGravity()) - height / time;
        direction.fn_800F7FF0();
        direction.x *= speed;
        direction.y = y;
        direction.z *= speed;
        speed = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
    } else {
        direction = target - mPoint->mPosition;
        direction.fn_800F7FF0();
    }
    BulletParam param;
    param.mUnk00 = 0.1f;
    param.mEff = fn_800EFD04(skill->mUnkB0);
    param.mUnk08 = fn_800EFDA0(skill->mUnkB0);
    param.mSkill = skill;
    bullet->fn_8010EFF0(param, mPoint->mPosition, direction, mPoint->mIntParams[3], -1, 0, speed);
}

void BulletPoint::Slot8() {}

void BulletPoint::Draw() {}

int BulletPoint::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

bool BulletPoint::Slot22() {
    return mState == 2 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
