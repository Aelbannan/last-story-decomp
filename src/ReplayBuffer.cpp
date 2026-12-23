#include "ReplayBuffer.h"

#include <math.h>
#include <string.h>

#include "BattleTask.h"
#include "CharaTask.h"
#include "EnemyManager.h"
#include "FriendManager.h"
#include "GameCamera.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "atn/ErrorMessage.h"
#include "atn/LoadEfp.h"
#include "atn/MatrixUtil.h"
#include "atn/NodeChunk.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "boost/bind.hpp"

extern "C" {
void fn_80097E80(atn::Model* model, int a);                                                // updates the motions
int fn_80237784(const atn::EffFile* file, int frame);
int fn_8023779C(const atn::EffFile* file);                                                 // length, 0 if it is endless
void fn_80239C14(atn::EffectManager* manager);                                             // moves the effects
void fn_80239C20(atn::EffectManager* manager);
void fn_8023B71C(atn::EffectManager* manager, unsigned int a);
void fn_8023B724(atn::EffectManager* manager, const atn::EffectManagerCallback::Param& param);  // does it again
}

// Motion values between two recorded frames. The names are descriptive.
struct ReplayBlend {
    ReplayBlend() : mIsSet(0) {}

    int mIsSet;        // +0x00, 0: those of the recorded frame are used
    float mFrame[4];   // +0x04
    float mBlend[4];   // +0x14
};

inline unsigned char FloatToByte(float value) {
    return MAX(0.0f, MIN(255.0f, 255.0f * value));
}

// Turns the spine and the hips, 54 degrees at most for the spine.
void fn_8056A850(float angle, atn::Matrix3x4* matrix, const atn::NodeChunk& node,
                 const atn::ModelNodeCallbackContext& context) {
    const float limit = 54.0f * (float)M_PI / 180.0f;
    const char* name = node.mName;
    if (strcmp(name, "spine") == 0) {
        if (fabsf(angle) > limit) {
            angle = angle > 0.0f ? limit : -limit;
        }
        atn::Vector3 position = matrix->GetTranslation();
        matrix->fn_8010F668();
        matrix->fn_801495E8(atn::RotMatrix('y', angle));
        matrix->SetTranslation(position);
    } else if (strcmp(name, "hips") == 0) {
        if (fabsf(angle) > limit) {
            angle = angle > 0.0f ? angle - limit : limit + angle;
            atn::Vector3 position = matrix->GetTranslation();
            matrix->fn_8010F668();
            matrix->fn_801495E8(atn::RotMatrix('y', angle));
            matrix->SetTranslation(position);
        }
    }
}

// Sets a recorded pose. chara is 0 for a gimmick.
void fn_8056A9E8(atn::Model* model, const ReplayMotion* motions, int num, const atn::Matrix3x4& matrix,
                 const ReplayBlend& blend, float angle, const ReplayChara* chara) {
    atn::Model::NodeCallback nodeCallback = model->mUnk0B8;
    atn::Model::MotionCallback motionCallback = model->mUnk35C;
    if (chara != 0 && chara->mIsTwist != 0) {
        model->fn_800F29D0(boost::bind(fn_8056A850, angle, _1, _2, _3));
    } else {
        model->fn_800F29D0(0);
    }
    model->fn_8031F2A4(0);
    model->fn_80316E38(matrix);
    for (int i = 0; i < num; i++) {
        const ReplayMotion& motion = motions[i];
        atn::Model::MotionSet set;
        set.mMotionNo = motion.mMotionNo;
        set.mMotion = motion.mMotion;
        set.mFrame = HalfToFloat(motion.mFrame);
        set.mSpeed = 0.0f;
        set.mLoop = motion.mLoop != 0;
        set.mBlend = motion.mBlend / 255.0f;
        set.mBlendSpeed = 0.0f;
        set.mBlendMax = motion.mBlendMax / 255.0f;
        set.mUnk20 = motion.mUnk20 / 255.0f;
        set.mPrevMotion = motion.mPrevMotion;
        set.mPrevFrame = HalfToFloat(motion.mPrevFrame);
        set.mPrevBlend = motion.mPrevBlend / 255.0f;
        if (blend.mIsSet != 0) {
            set.mFrame = blend.mFrame[i];
            set.mBlend = blend.mBlend[i];
        }
        model->mMotionSets[i] = set;
    }
    model->mAttributes &= ~0x40;
    fn_80097E80(model, 1);
    if (chara != 0) {
        atn::MotionBuffer* buffer = &model->mMotionBuffers[0];
        int nodeNo = model->GetNodeNoByName("reference", 0);
        buffer[nodeNo].mUnk00 = chara->mUnk86;
        buffer[nodeNo].mTranslation = chara->mReference;
    }
    model->fn_8000D430(0);
    for (int i = 0; i < num; i++) {
        model->mMotionSets[i].mSpeed = HalfToFloat(motions[i].mSpeed);
        model->mMotionSets[i].mBlendSpeed = motions[i].mBlendSpeed / 255.0f;
    }
    model->fn_800F29D0(nodeCallback);
    model->fn_8031F2A4(motionCallback);
}

// Sets the poses of the characters of an Unk558C or a ReplayFrame. Inlined at 0x8056BD38, 0x8056DAD0 and 0x8056FC28.
template <class T>
inline void SetCharaPoses(const T& frame) {
    if (frame.mCharaNum <= 0) {
        return;
    }
    for (int i = 0; i < frame.mCharaNum; i++) {
        const ReplayChara& entry = frame.mCharas[i];
        atn::Model& model = entry.mChara->mModel;
        model.SetLodNo(entry.mLodNo);
        model.mUnk34C = entry.mMotionNum;
        atn::Matrix3x4 matrix = entry.mMatrix;
        float angle = HalfToFloat(entry.mAngle);
        ReplayBlend blend;
        fn_8056A9E8(&model, entry.mMotions, 4, frame.mMatrix * matrix, blend, angle, &entry);
        float distance = (atn::RenderManager::instance_->mCamera.GetPosition() - model.mUnk008.mMtx.GetTranslation())
                             .GetSquareLength();
        if (entry.mArmsNo >= 0) {
            entry.mChara->ChangeArms(entry.mArmsNo, 1, 0);
        } else {
            entry.mChara->fn_8014EEC4(1);
        }
        entry.mChara->fn_80148B38(distance);
    }
}

Unk558C::Unk558C() : mCharaNum(0) {}

Unk558C::~Unk558C() {}

void Unk558C::fn_8056B3D8() {
    mMatrix = atn::TransMatrix(PlayerManager::instance_->GetHead()->mPosition);
    mCharaNum = 0;
    atn::Matrix3x4 inverse = atn::GetInverse(mMatrix);
    for (PlayerTask* chara = PlayerManager::instance_->GetHead(); chara != 0; chara = chara->GetNext()) {
        if (chara->IsFreezeTask() || (chara->mType == 2 && chara->IsUnkQ())) {
            continue;
        }
        fn_8056B55C(chara, inverse);
    }
    for (NpcTask* chara = NpcManager::instance_->GetHead(); chara != 0; chara = chara->GetNext()) {
        if (chara->IsFreezeTask() || (chara->mType == 2 && chara->IsUnkQ())) {
            continue;
        }
        if (chara->fn_8016E484()) {
            fn_8056B55C(chara, inverse);
        }
    }
}

void Unk558C::fn_8056B55C(CharaTask* chara, const atn::Matrix3x4& inverse) {
    if (mCharaNum < 8 && chara->IsQueriedTask()) {
        atn::Model& model = chara->mModel;
        ReplayChara& entry = mCharas[mCharaNum];
        entry.mChara = chara;
        entry.mLodNo = model.GetLodNo();
        entry.mArmsNo = chara->mUnk674;
        entry.mMotionNum = model.mUnk34C;
        entry.mMatrix = inverse * model.mUnk008.mMtx;
        entry.fn_8056BAA8(model);
        atn::MotionBuffer* buffer = &model.mMotionBuffers[0];
        const atn::MotionBuffer& reference = buffer[model.GetNodeNoByName("reference", 0)];
        entry.mReference = reference.mTranslation;
        entry.mUnk86 = reference.mUnk00;
        entry.mAngle = FloatToHalf(atn::NormalizeAngle(atn::fn_80011034(chara->mUnkFA4).y - chara->mRotation.y));
        entry.mIsTwist = chara->IsUnkM();
        mCharaNum++;
    }
}

void ReplayChara::fn_8056BAA8(const atn::Model& model) {
    for (int i = 0; i < 4; i++) {
        const atn::Model::MotionSet& set = model.mMotionSets[i];
        mMotions[i].mMotionNo = set.mMotionNo;
        mMotions[i].mMotion = set.mMotion;
        mMotions[i].mFrame = FloatToHalf(set.mFrame);
        mMotions[i].mSpeed = FloatToHalf(set.mSpeed);
        mMotions[i].mLoop = set.mLoop;
        mMotions[i].mBlend = FloatToByte(set.mBlend);
        mMotions[i].mBlendSpeed = FloatToByte(set.mBlendSpeed);
        mMotions[i].mBlendMax = FloatToByte(set.mBlendMax);
        mMotions[i].mUnk20 = FloatToByte(set.mUnk20);
        mMotions[i].mPrevMotion = set.mPrevMotion;
        mMotions[i].mPrevFrame = FloatToHalf(set.mPrevFrame);
        mMotions[i].mPrevBlend = FloatToByte(set.mPrevBlend);
    }
}

void Unk558C::fn_8056BD38() {
    SetCharaPoses(*this);
}

ReplayBuffer::ReplayBuffer()
    : mFrame(0), mFrameNo(0), mFrameNum(0), mIsRecord(1), mEffectNo(0), mUnk5298C(0), mEffectStart(0), mBulletNo(0),
      mUnk5BD9C(0), mBulletStart(0), mIsReplayBullet(0), mIsPause(0), mPauseFrame(0), mIsDisable(0), mIsCurrent(0),
      mTime(0.0f) {}

ReplayBuffer::~ReplayBuffer() {}

void ReplayBuffer::fn_8056C3DC() {
    mTime += atn::RenderConfig::instance_->mFrameStep;
    if (mTime < 0.9999f) {
        return;
    }
    mTime -= 1.0f;
    if (mIsPause == 0) {
        if (mIsRecord != 0) {
            ReplayFrame* frame = &mFrames[mFrameNo];
            frame->mMatrix = atn::TransMatrix(PlayerManager::instance_->GetHead()->mPosition);
            atn::Matrix3x4 inverse = atn::GetInverse(frame->mMatrix);
            frame->fn_8056CB24(PlayerManager::instance_->GetHead(), inverse);
            for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
                if (chara->IsFreezeTask() ||
                    (chara->mType == 2 && chara->IsUnkQ())) {
                    continue;
                }
                frame->fn_8056CB24(chara, inverse);
            }
            for (EnemyTask* chara = EnemyManager::instance_->GetHead(); chara != 0; chara = chara->GetNext()) {
                if (chara->IsFreezeTask() ||
                    (chara->mType == 2 && chara->IsUnkQ())) {
                    continue;
                }
                frame->fn_8056CB24(chara, inverse);
            }
            fn_8056D440(frame, inverse);
            for (int i = 0; i < BattleTask::HOMING_BULLET_MAX; i++) {
                const HomingBullet& bullet = BattleTask::instance_->mHomingBullet[i];
                ReplayBullet& entry = frame->mBullets[i];
                entry.mPosition = bullet.GetPosition();
                if (bullet.GetUnk20().IsZero()) {
                    entry.mRotation = atn::Vector3(0.0f, 0.0f, 0.0f);
                } else {
                    entry.mRotation = atn::fn_80011034(bullet.GetUnk20().GetNormalize());
                }
            }
            mFrameNo = (mFrameNo + 1) % FRAME_MAX;
            mFrames[mFrameNo].mCharaNum = 0;
            mFrames[mFrameNo].mGimmickNum = 0;
            if (mFrameNum < FRAME_MAX) {
                mFrameNum++;
            }
        }
        mIsRecord = !mIsRecord;
    }
    mFrame++;
    if (mIsPause == 0) {
        fn_8056D070();
        fn_80570810();
        mPauseFrame = mFrame;
    }
}

void ReplayFrame::fn_8056CB24(CharaTask* chara, const atn::Matrix3x4& inverse) {
    if (mCharaNum < 15 && chara->IsQueriedTask()) {
        atn::Model& model = chara->mModel;
        ReplayChara& entry = mCharas[mCharaNum];
        entry.mChara = chara;
        entry.mLodNo = model.GetLodNo();
        entry.mArmsNo = chara->mUnk674;
        entry.mMotionNum = model.mUnk34C;
        entry.mMatrix = inverse * model.mUnk008.mMtx;
        entry.fn_8056BAA8(model);
        atn::MotionBuffer* buffer = &model.mMotionBuffers[0];
        const atn::MotionBuffer& reference = buffer[model.GetNodeNoByName("reference", 0)];
        entry.mReference = reference.mTranslation;
        entry.mUnk86 = reference.mUnk00;
        entry.mAngle = FloatToHalf(atn::NormalizeAngle(atn::fn_80011034(chara->mUnkFA4).y - chara->mRotation.y));
        entry.mIsTwist = chara->IsUnkM();
        mCharaNum++;
    }
}

void ReplayBuffer::fn_8056D070() {
    atn::static_vector<EffectEntry*, EFFECT_MAX> list;
    for (EffectEntry** it = mEffectList.begin(); it != mEffectList.end();) {
        EffectEntry* entry = *it;
        switch (entry->mParam.mType) {
        case 0:
            if (fn_8023779C(entry->mParam.mEff) != 0 &&
                entry->mFrame + fn_8023779C(entry->mParam.mEff) < mFrame - FRAME_MAX * 2) {
                entry->mFrame = -1;
                mEffectList.erase(it);
                continue;
            }
            list.push_back(entry);
            break;
        case 1:
            if (entry->mFrame < mFrame - FRAME_MAX * 2) {
                int isUnused = 1;
                for (EffectEntry** target = list.begin(); target != list.end();) {
                    EffectEntry* other = *target;
                    if (other->mFrame < 0) {
                        continue;
                    }
                    int isSame;
                    if (entry->mParam.mEff != 0) {
                        isSame = other->mParam.mEff == entry->mParam.mEff;
                    } else if (entry->mParam.mUnk58 != 0) {
                        isSame = other->mParam.mUnk58 == entry->mParam.mUnk58;
                    } else if (entry->mParam.mUnk48 != 0) {
                        isSame = other->mParam.mUnk48 == entry->mParam.mUnk48;
                    } else {
                        isSame = other->mParam.mKey == entry->mParam.mKey &&
                                 (other->mParam.mGroup == entry->mParam.mGroup || entry->mParam.mGroup == -2);
                    }
                    if (isSame) {
                        isUnused = 0;
                        if (entry->mParam.mUnk5C == 0 ||
                            other->mFrame + fn_80237784(other->mParam.mEff, entry->mFrame - other->mFrame) <
                                mFrame - FRAME_MAX * 2) {
                            list.erase(target);
                            other->mFrame = -1;
                            continue;
                        }
                    }
                    ++target;
                }
                if (isUnused) {
                    entry->mFrame = -1;
                }
            }
            break;
        }
        ++it;
    }
    mEffectStart = mFrame;
    for (EffectEntry** it = mEffectList.begin(); it != mEffectList.end();) {
        EffectEntry* entry = *it;
        if (entry->mFrame < 0) {
            mEffectList.erase(it);
            continue;
        }
        if (entry->mParam.mType == 0) {
            if (fn_8023779C(entry->mParam.mEff) == 0) {
                mEffectStart = MIN(MAX(entry->mFrame, mFrame - 60), mEffectStart);
            } else {
                mEffectStart = MIN(entry->mFrame, mEffectStart);
            }
        }
        ++it;
    }
    if (mFrame - mEffectStart > 300) {
        mEffectStart = mFrame - 300;
    }
}

void ReplayBuffer::fn_8056D440(ReplayFrame* frame, const atn::Matrix3x4& inverse) {
    for (GimmickCommon* gimmick = GimmickManager::GetInstance()->GetHead(); gimmick != 0;
         gimmick = gimmick->GetNext()) {
        if (frame->mGimmickNum >= 60) {
            return;
        }
        atn::Model* model = gimmick->GetCurrentModel();
        if (model != 0 && gimmick->GetVisible() != 0) {
            ReplayGimmick& entry = frame->mGimmicks[frame->mGimmickNum];
            entry.mGimmick = gimmick;
            entry.mModel = model;
            frame->mGimmickNum++;
            entry.mMatrix = inverse * model->mUnk008.mMtx;
            entry.fn_8056D610(*model);
        }
    }
}

void ReplayGimmick::fn_8056D610(const atn::Model& model) {
    for (int i = 0; i < 1; i++) {
        const atn::Model::MotionSet& set = model.mMotionSets[i];
        mMotions[i].mMotionNo = set.mMotionNo;
        mMotions[i].mMotion = set.mMotion;
        mMotions[i].mFrame = FloatToHalf(set.mFrame);
        mMotions[i].mSpeed = FloatToHalf(set.mSpeed);
        mMotions[i].mLoop = set.mLoop;
        mMotions[i].mBlend = FloatToByte(set.mBlend);
        mMotions[i].mBlendSpeed = FloatToByte(set.mBlendSpeed);
        mMotions[i].mBlendMax = FloatToByte(set.mBlendMax);
        mMotions[i].mUnk20 = FloatToByte(set.mUnk20);
        mMotions[i].mPrevMotion = set.mPrevMotion;
        mMotions[i].mPrevFrame = FloatToHalf(set.mPrevFrame);
        mMotions[i].mPrevBlend = FloatToByte(set.mPrevBlend);
    }
}

void ReplayBuffer::fn_8056D8CC(int frame, int chara, int effect) {
    if (effect != 0) {
        int time = mPauseFrame + frame;
        atn::EffectManager::instance_->mUnkD0 = 1;
        for (unsigned int i = 0; i < mEffectList.size(); i++) {
            const EffectEntry* entry = mEffectList[i];
            if (entry->mFrame == time) {
                fn_8023B724(atn::EffectManager::instance_, entry->mParam);
            }
        }
        atn::eff::nbEffGroup(0, 0);
        fn_8023B71C(atn::EffectManager::instance_, 0);
        atn::EffectManager::instance_->mUnkD0 = 0;
        mIsReplayBullet = 1;
        time = mPauseFrame + frame;
        for (unsigned int i = 0; i < mBulletList.size(); i++) {
            const BulletEntry* entry = mBulletList[i];
            if (entry->mFrame == time) {
                const ReplayBulletCommand& command = entry->mCommand;
                switch (command.mType) {
                case ReplayBulletCommand::TYPE_FIRE:
                    if (command.mOwner != 0) {
                        command.mBullet->fn_8010EE78(command.mParam, command.mPosition, command.mDirection,
                                                     command.mOwner, -1, 0, -1.0f);
                    } else if (command.mUnk3C != 0) {
                        command.mBullet->fn_8010EFC8(command.mParam, command.mPosition, command.mDirection,
                                                     command.mUnk3C, -1, 0, -1.0f);
                    }
                    break;
                case ReplayBulletCommand::TYPE_END:
                    command.mBullet->vfunc1(1, 0);
                    break;
                case ReplayBulletCommand::TYPE_FIRE_HOMING:
                    command.mBullet->fn_8010F26C(command.mParam);
                    break;
                case ReplayBulletCommand::TYPE_END_HOMING:
                    command.mBullet->fn_8010F41C();
                    break;
                }
            }
        }
        mIsReplayBullet = 0;
        fn_8056E91C(frame);
    }
    if (chara != 0) {
        fn_8056DAD0(frame);
    }
    if (effect != 0) {
        BattleTask::instance_->fn_80101138();
    }
}

void ReplayBuffer::fn_8056DAD0(int frame) {
    int offset = frame / 2;
    int isEven = frame % 2 == 0;
    offset = MIN(-1, MAX(offset, 1 - mFrameNum));
    int index = mFrameNo + offset;
    if (index < 0) {
        index += FRAME_MAX;
    }
    if (!isEven || offset == 0) {
        const ReplayFrame& current = mFrames[index];
        SetCharaPoses(current);
        for (int i = 0; i < current.mGimmickNum; i++) {
            const ReplayGimmick& entry = current.mGimmicks[i];
            atn::Model* model = entry.mModel;
            atn::Matrix3x4 matrix = entry.mMatrix;
            ReplayBlend blend;
            fn_8056A9E8(model, entry.mMotions, 1, current.mMatrix * matrix, blend, 0.0f, 0);
        }
    } else {
        const ReplayFrame& current = mFrames[index];
        const ReplayFrame& next = mFrames[(index + 1) % FRAME_MAX];
        for (int i = 0; i < current.mCharaNum; i++) {
            const ReplayChara& entry = current.mCharas[i];
            CharaTask* chara = entry.mChara;
            atn::Model& model = chara->mModel;
            const ReplayChara* nextEntry = 0;
            for (int j = 0; j < next.mCharaNum; j++) {
                const ReplayChara* other = &next.mCharas[j];
                if (other->mChara == chara) {
                    nextEntry = other;
                    break;
                }
            }
            atn::Matrix3x4 matrix = current.mMatrix * entry.mMatrix;
            float angle = HalfToFloat(entry.mAngle);
            ReplayBlend blend;
            if (nextEntry != 0) {
                atn::Matrix3x4 nextMatrix = next.mMatrix * nextEntry->mMatrix;
                matrix.m[0][0] = (matrix.m[0][0] + nextMatrix.m[0][0]) * 0.5f;
                matrix.m[0][1] = (matrix.m[0][1] + nextMatrix.m[0][1]) * 0.5f;
                matrix.m[0][2] = (matrix.m[0][2] + nextMatrix.m[0][2]) * 0.5f;
                matrix.m[0][3] = (matrix.m[0][3] + nextMatrix.m[0][3]) * 0.5f;
                matrix.m[1][0] = (matrix.m[1][0] + nextMatrix.m[1][0]) * 0.5f;
                matrix.m[1][1] = (matrix.m[1][1] + nextMatrix.m[1][1]) * 0.5f;
                matrix.m[1][2] = (matrix.m[1][2] + nextMatrix.m[1][2]) * 0.5f;
                matrix.m[1][3] = (matrix.m[1][3] + nextMatrix.m[1][3]) * 0.5f;
                matrix.m[2][0] = (matrix.m[2][0] + nextMatrix.m[2][0]) * 0.5f;
                matrix.m[2][1] = (matrix.m[2][1] + nextMatrix.m[2][1]) * 0.5f;
                matrix.m[2][2] = (matrix.m[2][2] + nextMatrix.m[2][2]) * 0.5f;
                matrix.m[2][3] = (matrix.m[2][3] + nextMatrix.m[2][3]) * 0.5f;
                angle = atn::NormalizeAngle(0.5f * (HalfToFloat(nextEntry->mAngle) - angle) + angle);
                blend.mIsSet = 1;
                for (int j = 0; j < 4; j++) {
                    blend.mFrame[j] = HalfToFloat(entry.mMotions[j].mFrame);
                    blend.mBlend[j] = entry.mMotions[j].mBlend / 255.0f;
                    if (entry.mMotions[j].mMotion == nextEntry->mMotions[j].mMotion) {
                        blend.mFrame[j] += HalfToFloat(nextEntry->mMotions[j].mFrame);
                        blend.mFrame[j] *= 0.5f;
                        blend.mBlend[j] = (blend.mBlend[j] + nextEntry->mMotions[j].mBlend / 255.0f) * 0.5f;
                    }
                }
            }
            model.SetLodNo(entry.mLodNo);
            model.mUnk34C = entry.mMotionNum;
            fn_8056A9E8(&model, entry.mMotions, 4, matrix, blend, angle, &entry);
            float distance =
                (atn::RenderManager::instance_->mCamera.GetPosition() - model.mUnk008.mMtx.GetTranslation())
                    .GetSquareLength();
            if (entry.mArmsNo >= 0) {
                entry.mChara->ChangeArms(entry.mArmsNo, 1, 0);
            } else {
                entry.mChara->fn_8014EEC4(1);
            }
            entry.mChara->fn_80148B38(distance);
        }
        for (int i = 0; i < current.mGimmickNum; i++) {
            const ReplayGimmick& entry = current.mGimmicks[i];
            atn::Model* model = entry.mModel;
            const ReplayGimmick* nextEntry = 0;
            for (int j = 0; j < next.mGimmickNum; j++) {
                const ReplayGimmick* other = &next.mGimmicks[j];
                if (other->mModel == model) {
                    nextEntry = other;
                    break;
                }
            }
            atn::Matrix3x4 matrix = current.mMatrix * entry.mMatrix;
            ReplayBlend blend;
            if (nextEntry != 0) {
                atn::Matrix3x4 nextMatrix = next.mMatrix * nextEntry->mMatrix;
                matrix.m[0][0] = (matrix.m[0][0] + nextMatrix.m[0][0]) * 0.5f;
                matrix.m[0][1] = (matrix.m[0][1] + nextMatrix.m[0][1]) * 0.5f;
                matrix.m[0][2] = (matrix.m[0][2] + nextMatrix.m[0][2]) * 0.5f;
                matrix.m[0][3] = (matrix.m[0][3] + nextMatrix.m[0][3]) * 0.5f;
                matrix.m[1][0] = (matrix.m[1][0] + nextMatrix.m[1][0]) * 0.5f;
                matrix.m[1][1] = (matrix.m[1][1] + nextMatrix.m[1][1]) * 0.5f;
                matrix.m[1][2] = (matrix.m[1][2] + nextMatrix.m[1][2]) * 0.5f;
                matrix.m[1][3] = (matrix.m[1][3] + nextMatrix.m[1][3]) * 0.5f;
                matrix.m[2][0] = (matrix.m[2][0] + nextMatrix.m[2][0]) * 0.5f;
                matrix.m[2][1] = (matrix.m[2][1] + nextMatrix.m[2][1]) * 0.5f;
                matrix.m[2][2] = (matrix.m[2][2] + nextMatrix.m[2][2]) * 0.5f;
                matrix.m[2][3] = (matrix.m[2][3] + nextMatrix.m[2][3]) * 0.5f;
                blend.mIsSet = 1;
                blend.mFrame[0] = HalfToFloat(entry.mMotions[0].mFrame);
                blend.mBlend[0] = entry.mMotions[0].mBlend / 255.0f;
                if (entry.mMotions[0].mMotion == nextEntry->mMotions[0].mMotion) {
                    blend.mFrame[0] += HalfToFloat(nextEntry->mMotions[0].mFrame);
                    blend.mFrame[0] *= 0.5f;
                    blend.mBlend[0] = (blend.mBlend[0] + nextEntry->mMotions[0].mBlend / 255.0f) * 0.5f;
                }
            }
            fn_8056A9E8(model, entry.mMotions, 1, matrix, blend, 0.0f, 0);
        }
    }
}

void ReplayBuffer::fn_8056E91C(int frame) {
    int offset = frame / 2;
    int isEven = frame % 2 == 0;
    offset = MIN(-1, MAX(offset, 1 - mFrameNum));
    int index = mFrameNo + offset;
    if (index < 0) {
        index += FRAME_MAX;
    }
    if (!isEven || offset >= -1) {
        const ReplayFrame& current = mFrames[index];
        for (int i = 0; i < BattleTask::HOMING_BULLET_MAX; i++) {
            const ReplayBullet& entry = current.mBullets[i];
            atn::Matrix3x4 matrix = atn::TransMatrix(entry.mPosition);
            matrix.Rotate(entry.mRotation);
            BattleTask::instance_->mHomingBullet[i].vfunc3(&matrix);
        }
    } else {
        const ReplayFrame& current = mFrames[index];
        const ReplayFrame& next = mFrames[(index + 1) % FRAME_MAX];
        for (int i = 0; i < BattleTask::HOMING_BULLET_MAX; i++) {
            const ReplayBullet& entry = current.mBullets[i];
            const ReplayBullet& nextEntry = next.mBullets[i];
            atn::Matrix3x4 matrix = atn::TransMatrix(entry.mPosition);
            matrix.Rotate(entry.mRotation);
            atn::Matrix3x4 nextMatrix = atn::TransMatrix(nextEntry.mPosition);
            nextMatrix.Rotate(nextEntry.mRotation);
            atn::Matrix3x4 middle;
            middle.m[0][0] = (matrix.m[0][0] + nextMatrix.m[0][0]) * 0.5f;
            middle.m[0][1] = (matrix.m[0][1] + nextMatrix.m[0][1]) * 0.5f;
            middle.m[0][2] = (matrix.m[0][2] + nextMatrix.m[0][2]) * 0.5f;
            middle.m[0][3] = (matrix.m[0][3] + nextMatrix.m[0][3]) * 0.5f;
            middle.m[1][0] = (matrix.m[1][0] + nextMatrix.m[1][0]) * 0.5f;
            middle.m[1][1] = (matrix.m[1][1] + nextMatrix.m[1][1]) * 0.5f;
            middle.m[1][2] = (matrix.m[1][2] + nextMatrix.m[1][2]) * 0.5f;
            middle.m[1][3] = (matrix.m[1][3] + nextMatrix.m[1][3]) * 0.5f;
            middle.m[2][0] = (matrix.m[2][0] + nextMatrix.m[2][0]) * 0.5f;
            middle.m[2][1] = (matrix.m[2][1] + nextMatrix.m[2][1]) * 0.5f;
            middle.m[2][2] = (matrix.m[2][2] + nextMatrix.m[2][2]) * 0.5f;
            middle.m[2][3] = (matrix.m[2][3] + nextMatrix.m[2][3]) * 0.5f;
            BattleTask::instance_->mHomingBullet[i].vfunc3(&middle);
        }
    }
}

void ReplayBuffer::fn_8056F2FC(int frame) {
    int offset = frame / 2;
    offset = MIN(-1, MAX(offset, 1 - mFrameNum));
    int index = mFrameNo + offset;
    if (index < 0) {
        index += FRAME_MAX;
    }
    const ReplayFrame* current = mIsCurrent != 0 ? &mCurrent : &mFrames[index];
    for (int i = 0; i < current->mCharaNum; i++) {
        current->mCharas[i].mChara->DrawRegister();
    }
    for (int i = 0; i < current->mGimmickNum; i++) {
        current->mGimmicks[i].mModel->DrawRegister();
    }
}

void ReplayBuffer::VFunc00(const atn::EffectManagerCallback::Param& param) {
    if (mIsDisable != 0) {
        return;
    }
    if ((param.mUnk60 >= 3 && param.mUnk60 <= 5) || param.mUnk60 == 1) {
        return;
    }
    EffectEntry* entry = 0;
    for (int i = 0; i < EFFECT_MAX; i++) {
        int index = (mEffectNo + i) % EFFECT_MAX;
        EffectEntry* effect = &mEffects[index];
        if (effect->mFrame < 0) {
            entry = effect;
            mEffectNo = (index + 1) % EFFECT_MAX;
            break;
        }
    }
    if (entry != 0) {
        entry->mFrame = mFrame;
        entry->mParam = param;
        mEffectList.push_back(entry);
    } else {
        atn::ErrorMessage::instance_->AddError("[Replay] eff buffer over!");
    }
}

void ReplayBuffer::fn_8056F5B8(int charaOnly) {
    mCurrent.mCharaNum = 0;
    mCurrent.mGimmickNum = 0;
    mCurrent.mMatrix = atn::TransMatrix(PlayerManager::instance_->GetHead()->mPosition);
    atn::Matrix3x4 inverse = atn::GetInverse(mCurrent.mMatrix);
    mCurrent.fn_8056CB24(PlayerManager::instance_->GetHead(), inverse);
    for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
        if (chara->IsFreezeTask() || (chara->mType == 2 && chara->IsUnkQ())) {
            continue;
        }
        mCurrent.fn_8056CB24(chara, inverse);
    }
    for (EnemyTask* chara = EnemyManager::instance_->GetHead(); chara != 0; chara = chara->GetNext()) {
        if (chara->IsFreezeTask() || (chara->mType == 2 && chara->IsUnkQ())) {
            continue;
        }
        mCurrent.fn_8056CB24(chara, inverse);
    }
    if (charaOnly == 0) {
        fn_8056D440(&mCurrent, inverse);
        for (int i = 0; i < BattleTask::HOMING_BULLET_MAX; i++) {
            const HomingBullet& bullet = BattleTask::instance_->mHomingBullet[i];
            ReplayBullet& entry = mCurrent.mBullets[i];
            entry.mPosition = bullet.GetPosition();
            if (bullet.GetUnk20().IsZero()) {
                entry.mRotation = atn::Vector3(0.0f, 0.0f, 0.0f);
            } else {
                entry.mRotation = atn::fn_80011034(bullet.GetUnk20().GetNormalize());
            }
        }
    }
}

void ReplayBuffer::fn_8056FC28(int charaOnly) {
    const ReplayFrame& frame = mCurrent;
    SetCharaPoses(frame);
    if (charaOnly == 0) {
        for (int i = 0; i < frame.mGimmickNum; i++) {
            const ReplayGimmick& entry = frame.mGimmicks[i];
            atn::Model* model = entry.mModel;
            atn::Matrix3x4 matrix = entry.mMatrix;
            ReplayBlend blend;
            fn_8056A9E8(model, entry.mMotions, 1, frame.mMatrix * matrix, blend, 0.0f, 0);
        }
        for (int i = 0; i < BattleTask::HOMING_BULLET_MAX; i++) {
            const ReplayBullet& entry = frame.mBullets[i];
            atn::Matrix3x4 matrix = atn::TransMatrix(entry.mPosition);
            matrix.Rotate(entry.mRotation);
            BattleTask::instance_->mHomingBullet[i].vfunc3(&matrix);
        }
    }
}

void ReplayBuffer::fn_80570258(int frame) {
    mIsCurrent = 0;
    fn_8056DAD0(frame);
    int end = mPauseFrame + frame;
    atn::EffectManager::instance_->mUnkD0 = 1;
    for (unsigned int i = 0; i < mEffectList.size(); i++) {
        const EffectEntry* entry = mEffectList[i];
        if (entry->mFrame < mEffectStart) {
            fn_8023B724(atn::EffectManager::instance_, entry->mParam);
        }
    }
    for (int time = mEffectStart; time < end; time++) {
        for (unsigned int i = 0; i < mEffectList.size(); i++) {
            const EffectEntry* entry = mEffectList[i];
            if (entry->mFrame == time) {
                fn_8023B724(atn::EffectManager::instance_, entry->mParam);
            }
        }
        fn_80239C14(atn::EffectManager::instance_);
        fn_80239C20(atn::EffectManager::instance_);
    }
    atn::eff::nbEffGroup(0, 0);
    fn_8023B71C(atn::EffectManager::instance_, 0);
    atn::EffectManager::instance_->mUnkD0 = 0;
    mIsReplayBullet = 1;
    for (int time = mBulletStart; time < end; time++) {
        for (unsigned int i = 0; i < mBulletList.size(); i++) {
            const BulletEntry* entry = mBulletList[i];
            if (entry->mFrame == time) {
                const ReplayBulletCommand& command = entry->mCommand;
                switch (command.mType) {
                case ReplayBulletCommand::TYPE_FIRE:
                    if (command.mOwner != 0) {
                        command.mBullet->fn_8010EE78(command.mParam, command.mPosition, command.mDirection,
                                                     command.mOwner, -1, 0, -1.0f);
                    } else if (command.mUnk3C != 0) {
                        command.mBullet->fn_8010EFC8(command.mParam, command.mPosition, command.mDirection,
                                                     command.mUnk3C, -1, 0, -1.0f);
                    }
                    break;
                case ReplayBulletCommand::TYPE_END:
                    command.mBullet->vfunc1(1, 0);
                    break;
                case ReplayBulletCommand::TYPE_FIRE_HOMING:
                    command.mBullet->fn_8010F26C(command.mParam);
                    break;
                case ReplayBulletCommand::TYPE_END_HOMING:
                    command.mBullet->fn_8010F41C();
                    break;
                }
            }
        }
        BattleTask::instance_->fn_80101138();
    }
    mIsReplayBullet = 0;
}

void ReplayBuffer::fn_805704B0() {
    mIsCurrent = 1;
    int end = mFrame + 1;
    fn_8056FC28(0);
    atn::EffectManager::instance_->mUnkD0 = 1;
    for (int time = mPauseFrame + 1; time < end; time++) {
        for (unsigned int i = 0; i < mEffectList.size(); i++) {
            const EffectEntry* entry = mEffectList[i];
            if (entry->mFrame == time) {
                fn_8023B724(atn::EffectManager::instance_, entry->mParam);
            }
        }
        fn_80239C14(atn::EffectManager::instance_);
        fn_80239C20(atn::EffectManager::instance_);
    }
    atn::eff::nbEffGroup(0, 0);
    fn_8023B71C(atn::EffectManager::instance_, 0);
    atn::EffectManager::instance_->mUnkD0 = 0;
    mIsReplayBullet = 1;
    for (int time = mPauseFrame + 1; time < end; time++) {
        for (unsigned int i = 0; i < mBulletList.size(); i++) {
            const BulletEntry* entry = mBulletList[i];
            if (entry->mFrame == time) {
                const ReplayBulletCommand& command = entry->mCommand;
                switch (command.mType) {
                case ReplayBulletCommand::TYPE_FIRE:
                    if (command.mOwner != 0) {
                        command.mBullet->fn_8010EE78(command.mParam, command.mPosition, command.mDirection,
                                                     command.mOwner, -1, 0, -1.0f);
                    } else if (command.mUnk3C != 0) {
                        command.mBullet->fn_8010EFC8(command.mParam, command.mPosition, command.mDirection,
                                                     command.mUnk3C, -1, 0, -1.0f);
                    }
                    break;
                case ReplayBulletCommand::TYPE_END:
                    command.mBullet->vfunc1(1, 0);
                    break;
                case ReplayBulletCommand::TYPE_FIRE_HOMING:
                    command.mBullet->fn_8010F26C(command.mParam);
                    break;
                case ReplayBulletCommand::TYPE_END_HOMING:
                    command.mBullet->fn_8010F41C();
                    break;
                }
            }
        }
        BattleTask::instance_->fn_80101138();
    }
    mIsReplayBullet = 0;
}

void ReplayBuffer::fn_805706C4(const ReplayBulletCommand& command) {
    if (mIsReplayBullet != 0 || mIsDisable != 0) {
        return;
    }
    BulletEntry* entry = 0;
    for (int i = 0; i < BULLET_MAX; i++) {
        int index = (mBulletNo + i) % BULLET_MAX;
        if (mBullets[index].mFrame < 0) {
            entry = &mBullets[index];
            mBulletNo = (index + 1) % BULLET_MAX;
            break;
        }
    }
    if (entry != 0) {
        entry->mFrame = mFrame;
        entry->mCommand = command;
        mBulletList.push_back(entry);
    }
}

void ReplayBuffer::fn_80570810() {
    atn::static_vector<BulletEntry*, BULLET_MAX> list;
    for (BulletEntry** it = mBulletList.begin(); it != mBulletList.end(); ++it) {
        BulletEntry* entry = *it;
        switch (entry->mCommand.mType) {
        case ReplayBulletCommand::TYPE_FIRE:
        case ReplayBulletCommand::TYPE_FIRE_HOMING:
            list.push_back(entry);
            break;
        case ReplayBulletCommand::TYPE_END:
        case ReplayBulletCommand::TYPE_END_HOMING:
            if (entry->mFrame < mFrame - FRAME_MAX * 2) {
                if (list.empty()) {
                    entry->mFrame = -1;
                } else {
                    BulletEntry** target = list.begin();
                    BulletEntry** end = list.end();
                    while (target != end) {
                        BulletEntry* other = *target;
                        if (other->mFrame < 0) {
                            continue;
                        }
                        if (entry->mCommand.mBullet == other->mCommand.mBullet) {
                            list.erase(target);
                            entry->mFrame = -1;
                            other->mFrame = -1;
                            break;
                        }
                        ++target;
                    }
                }
            }
            break;
        }
    }
    mBulletStart = mFrame;
    for (BulletEntry** it = mBulletList.begin(); it != mBulletList.end();) {
        const BulletEntry* entry = *it;
        if (entry->mFrame < 0) {
            mBulletList.erase(it);
            continue;
        }
        if (entry->mCommand.mType == ReplayBulletCommand::TYPE_FIRE ||
            entry->mCommand.mType == ReplayBulletCommand::TYPE_FIRE_HOMING) {
            mBulletStart = MIN(entry->mFrame, mBulletStart);
        }
        ++it;
    }
}

void ReplayBuffer::fn_80570A18(int pause) {
    mIsPause = pause;
    if (pause != 0) {
        mPauseFrame = mFrame;
    } else {
        mFrameNum = 0;
    }
}

void ReplayBuffer::fn_80570A44(int disable) {
    mIsDisable = disable;
}

int ReplayBuffer::fn_80570A50() {
    return mFrameNum == FRAME_MAX;
}

void ReplayBuffer::fn_80570A68() {
    mFrameNum = 0;
}

void ReplayBuffer::fn_80570A78(const atn::EfpFile& efp) {
    const atn::EfpData* data = efp.mField00;
    if (data != 0) {
        for (unsigned int i = 0; i < data->mEntries.size(); i++) {
            const atn::EffFile* file = &data->mEntries[i].mFile;
            for (EffectEntry** it = mEffectList.begin(); it != mEffectList.end();) {
                if ((*it)->mParam.mEff == file) {
                    mEffectList.erase(it);
                    continue;
                }
                ++it;
            }
        }
    }
}
