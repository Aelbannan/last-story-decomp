#include "ChaseManager.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EnvSeManager.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "TownTask.h"
#include "atn/EffectManager.h"
#include "atn/IRender.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"

#include <float.h>
#include <math.h>
#include <revolution/MTX.h>

// Only the member used here is listed.
struct CharaTask::Unk60 {
    unsigned char mUnk00[0x24];  // +0x00, unknown
    int mUnk24;                  // +0x24, 0x35 for the guards of the chase
};

extern "C" {
f32 PSVECSquareMag(const Vec* v);

void fn_8014C0B4(CharaTask* chara, int index, int motionNo);
void fn_8014C228(CharaTask* chara);
void fn_801598B4(CharaTask* chara, ChaserGuard* guard, int a, int b);
void fn_80159E9C(CharaTask* chara);
void fn_8015A184(CharaTask* chara);
void fn_8023A098(atn::EffectManager* manager, const atn::Task* owner, int group, unsigned int flags);
void fn_80360780(EnvSeManager* manager, int enable, int flags, int frame);
int fn_804AABA8(MiniMapTask* miniMap, atn::Vector3 position, const atn::Color& color, float scale);
void fn_804AAD54(MiniMapTask* miniMap, int iconNo);
}

ChaseManager* ChaseManager::sInstance;

static inline MiniMapTask* GetMiniMap() {
    return lbl_8087FA20 != 0 ? lbl_8087FA20->mMiniMap : 0;
}

static inline atn::Vector3 GetViewDirection(const atn::RenderManager* render) {
    return (render->mUnk118 - render->mUnk10C).GetNormalize();
}

static inline float Length(const atn::Vector3& v) {
    return PSVECMag((const Vec*)&v);
}

static inline float LengthSquare(const atn::Vector3& v) {
    return PSVECSquareMag((const Vec*)&v);
}

static inline void Normalize(atn::Vector3& v) {
    PSVECNormalize((const Vec*)&v, (Vec*)&v);
}

static inline void SetRotation(atn::Vector3& rotation, const atn::Vector3& direction) {
    rotation = direction;
    atn::DirectionToRotation(rotation);
}

static inline bool IsRunning(const CharaTask* chara) {
    return (chara->GetFlags() & 4) != 4 && (chara->GetFlags() & 1) != 1;
}

static inline bool IsAlive(const CharaTask* chara) {
    return IsRunning(chara) && (chara->mStatus.mUnk0C & 0x20) != 0x20;
}

static inline bool IsCtrlMode(const CharaTask* chara, int mode, int subMode) {
    return chara->mCtrlMode == mode && chara->mUnk560 == subMode;
}

static inline bool IsActive(const CharaTask* chara) {
    return IsAlive(chara) && !IsCtrlMode(chara, 6, 0x1C);
}

static inline bool IsHidden(CharaTask* chara) {
    return chara->mUnk12A4_80 && chara->mUnkC48 != 0;
}

inline void ChaseManager::StopDirectionEff() {
    atn::EffectManager::instance_->GroupClear(this, 0, 0);
}

inline void ChaseManager::PlayDirectionEff(const atn::EffFile& eff, const atn::Matrix3x4& matrix) {
    atn::EffectManager::instance_->PlayEx(&eff, -1, 5, &matrix, 0, 0, 1.0f, 0, 0, -1, 1);
}

inline void ChaseManager::SetDirectionType(int type) {
    if (mDirectionType != type) {
        StopDirectionEff();
    }
    mDirectionType = type;
    switch (mDirectionType) {
    case 0:
        Config::instance_->mChase.mUnk50.Set(0.0f, 11.5f, 8.0f);
        Config::instance_->mChase.mUnk5C = 0.0f;
        break;
    case 1:
        Config::instance_->mChase.mUnk50.Set(0.0f, 30.0f, 0.0f);
        Config::instance_->mChase.mUnk5C = 0.0f;
        break;
    }
}

inline void ChaseManager::AddMiniMapIcon() {
    MiniMapTask* miniMap = GetMiniMap();
    if (miniMap != 0 && mTargetPointId > 0) {
        mMiniMapIconNo = fn_804AABA8(miniMap, mTargetPosition, atn::Color(1.0f, 0.7843138f, 0.0f, 1.0f), 1.0f);
    }
}

inline void ChaseManager::RemoveMiniMapIcon() {
    MiniMapTask* miniMap = GetMiniMap();
    if (miniMap != 0 && mMiniMapIconNo >= 0) {
        fn_804AAD54(miniMap, mMiniMapIconNo);
    }
    mMiniMapIconNo = -1;
}

ChaseManager* ChaseManager::SetTask(atn::Task* parent) {
    if (parent != 0 && sInstance == 0) {
        sInstance = new (MEMORY_TAG_3, "", "", 0) ChaseManager(parent);
    }
    return sInstance;
}

ChaseManager::ChaseManager(atn::Task* parent)
    : atn::Task(parent), mState(STATE_0), mUnk4C(0), mUnk50(0), mUnk54(0), mFrame(0), mTargetPointId(0),
      mTargetPosition(0.0f, 0.0f, 0.0f), mFoundGuard(0), mFoundPlayer(0), mUnk1A4(1.0f, 1.0f, 1.0f, 1.0f),
      mEffFrame(-1.0f), mDirectionDraw(0), mDirectionType(0), mMiniMapIconNo(-1) {
    mUnkFC[0].LoadRequest("ef_ui009a.eff");
    mUnk114[0].LoadRequest("ef_ui010b.eff");
    mUnk12C[0].LoadRequest("ef_ui010c.eff");
    mUnkFC[1].LoadRequest("ef_ui009a.eff");
    mUnk114[1].LoadRequest("ef_ui009b.eff");
    mUnk12C[1].LoadRequest("ef_ui010c.eff");
    SetDirectionType(0);
}

ChaseManager::~ChaseManager() {
    sInstance = 0;
    if (PlayerManager::instance_ != 0 && PlayerManager::instance_->GetHead() != 0) {
        fn_8014C228(PlayerManager::instance_->GetHead());
    }
    if (EnvSeManager::instance_ != 0) {
        fn_80360780(EnvSeManager::instance_, 1, 8, 60);
    }
}

void ChaseManager::Start() {
    ResetFound();
    mFrame = 0;
    for (int i = 0; i < mPlayers.size(); i++) {
        if (mPlayers[i] != PlayerManager::instance_->GetHead()) {
            fn_8015A184(mPlayers[i]);
        }
    }
    if (EnvSeManager::instance_ != 0) {
        fn_80360780(EnvSeManager::instance_, 0, 8, 60);
    }
}

void ChaseManager::FoundPlayer(ChaserGuard* guard, PlayerTask* player) {
    if (mFoundGuard == 0) {
        mFoundGuard = guard;
        mFoundFrame = 0;
        mState = STATE_2;
        mFoundPlayer = player;
        fn_801598B4(player, guard, Config::instance_->mChase.mReleaseSwingCount,
                    Config::instance_->mChase.mCapturedTime);
        GameTask::instance_->mUnk5660 = 1;
        for (int i = 0; i < mPlayers.size(); i++) {
            if (mPlayers[i] != mFoundPlayer) {
                fn_80159E9C(mPlayers[i]);
            }
        }
    }
    if (!mGuards.full()) {
        mGuards.push_back(guard);
    }
}

void ChaseManager::ResetFound() {
    mFoundGuard = 0;
    mFoundPlayer = 0;
    mState = STATE_1;
    mGuards.clear();
}

void ChaseManager::End() {
    if (mFoundPlayer != 0) {
        mFoundPlayer->mUnkF1C = 0;
    }
    mFoundGuard = 0;
    mFoundPlayer = 0;
    mState = STATE_0;
    mFoundFrame = 0;
    mGuards.clear();
    mFrame = 0;
    mPlayers.clear();
    if (PlayerManager::instance_ != 0 && PlayerManager::instance_->GetHead() != 0) {
        fn_8014C228(PlayerManager::instance_->GetHead());
    }
    if (EnvSeManager::instance_ != 0) {
        fn_80360780(EnvSeManager::instance_, 1, 8, 60);
    }
}

bool ChaseManager::Query() {
    return !mUnkFC[0].IsLoading() && !mUnk114[0].IsLoading() && !mUnkFC[1].IsLoading() &&
           !mUnk114[1].IsLoading() && !mUnk12C[0].IsLoading() && !mUnk12C[1].IsLoading();
}

void ChaseManager::LoopExecute() {
    if (mState != STATE_0 && PlayerManager::instance_ != 0 && PlayerManager::instance_->GetHead() != 0) {
        mFrame++;
        GameTask::instance_->SetUnk8A0(0);
        if (PlayerManager::instance_->GetHead()->mUnk484[3] != 31) {
            fn_8014C0B4(PlayerManager::instance_->GetHead(), 3, 31);
            fn_8014C0B4(PlayerManager::instance_->GetHead(), 2, 25);
        }
        mUnk54 = 0;
        mUnk50 = 0;
        mUnk4C = 0;
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (IsActive(enemy) && enemy->mUnk60->mUnk24 == 0x35) {
                switch (((ChaserGuard*)enemy)->mState) {
                case 3:
                    mUnk54++;
                    mUnk50++;
                    break;
                case 1:
                case 2:
                    mUnk50++;
                    break;
                case 4:
                    mUnk4C++;
                    break;
                }
            }
        }
    }
    if (mState == STATE_2) {
        mFoundFrame++;
        GameTask::instance_->SetUnk8A0(mFoundPlayer);
    }

    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (mDirectionDraw != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 0 && mTargetPointId > 0 &&
        !player->mUnk12A7_40 && !IsHidden(player)) {
        atn::Vector3 position = player->mPosition;
        atn::Vector3 direction = mTargetPosition - position;
        float distance = Length(direction);
        Normalize(direction);
        if (mDirectionType == 1) {
            direction.y = 0.0f;
        }
        atn::Vector3 offset = Config::instance_->mChase.mUnk50;
        atn::Vector3 rotation;
        atn::Vector3 axis;
        atn::Vector3 offsetRotation;
        SetRotation(offsetRotation, direction);
        atn::Matrix3x4 axisMatrix;
        atn::Matrix3x4 offsetMatrix;
        PSMTXRotRad(offsetMatrix.m, 'y', offsetRotation.y);
        PSMTXMultVec(offsetMatrix.m, (const Vec*)&offset, (Vec*)&offset);
        position += offset;

        SetRotation(rotation, direction);
        if (mDirectionType == 0) {
            position.y += 0.5f * (float)sin(0.017453292f * (3.0f * mEffFrame));
            position.y += 5.0f * -(float)sin(rotation.x);
            if (player->mUnk12A7_08) {
                position.y += 5.0f;
            }
        }

        atn::Vector3 view = GetViewDirection(atn::RenderManager::instance_);
        atn::Vector3 up(0.0f, 1.0f, 0.0f);
        PSVECCrossProduct((const Vec*)&view, (const Vec*)&up, (Vec*)&axis);
        PSMTXRotAxisRad(axisMatrix.m, (const Vec*)&axis, Config::instance_->mChase.mUnk5C);
        atn::Matrix3x4 matrix144;
        atn::Matrix3x4 transMatrix144;
        PSMTXTrans(transMatrix144.m, position.x, position.y, position.z);
        PSMTXConcat(transMatrix144.m, axisMatrix.m, matrix144.m);
        mUnk144 = matrix144;
        atn::Matrix3x4 matrix;
        atn::Matrix3x4 rotationMatrix;
        atn::Matrix3x4 eulerMatrix;
        atn::Matrix3x4 transMatrix;
        atn::SetEuler(eulerMatrix, rotation);
        PSMTXTrans(transMatrix.m, position.x, position.y, position.z);
        PSMTXConcat(axisMatrix.m, eulerMatrix.m, rotationMatrix.m);
        PSMTXConcat(transMatrix.m, rotationMatrix.m, matrix.m);
        mUnk174 = matrix;

        fn_8023A098(atn::EffectManager::instance_, this, 0, 2);
        if (distance < 15.0f) {
            if (mEffFrame > 0.5f) {
                if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
                    StopDirectionEff();
                }
                fn_80232B7C(0, 0);
                PlayDirectionEff(mUnk12C[mDirectionType], mUnk174);
                mEffFrame = 0.0f;
            }
        } else if (!atn::EffectManager::instance_->GroupCheck(this, 0)) {
            fn_80232B7C(this, 0);
            if (mDirectionType != 0) {
                PlayDirectionEff(mUnkFC[mDirectionType], mUnk144);
            }
            PlayDirectionEff(mUnk114[mDirectionType], mUnk174);
            mEffFrame = 1.0f;
        } else {
            mEffFrame += 1.0f;
        }
    } else if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
        StopDirectionEff();
    }
}

void ChaseManager::Draw() {}

// The original appends without testing the capacity, unlike static_vector::push_back.
void ChaseManager::AddPlayer(int id) {
    if (id == 0) {
        mPlayers.push_back(PlayerManager::instance_->GetHead());
    } else {
        PlayerTask* player = PlayerManager::instance_->FindByField58(id);
        mPlayers.push_back(player);
        fn_8015A184(player);
    }
}

void ChaseManager::SetTarget(int pointId) {
    RemoveMiniMapIcon();
    const GameTask::Unk10D8Point* point = GameTask::instance_->FindPoint(pointId);
    if (point != 0) {
        mTargetPointId = pointId;
        mTargetPosition = point->mPosition;
        if (mDirectionDraw != 0) {
            AddMiniMapIcon();
        }
    } else {
        mTargetPointId = 0;
    }
}

void ChaseManager::SetDirectionDraw(int enable) {
    mDirectionDraw = enable;
    if (enable != 0 && mTargetPointId > 0) {
        AddMiniMapIcon();
    } else {
        RemoveMiniMapIcon();
    }
}

PlayerTask* ChaseManager::GetTargetPlayer(const atn::Vector3& position) {
    if (mFoundPlayer != 0) {
        return mFoundPlayer;
    }
    PlayerTask* nearest = 0;
    float minDistance = 10000000000.0f;
    for (int i = 0; i < mPlayers.size(); i++) {
        PlayerTask* player = mPlayers[i];
        float distance = LengthSquare(position - player->mPosition);
        if (distance < minDistance) {
            nearest = player;
            minDistance = distance;
        }
    }
    return nearest;
}

void ChaseManager::SetState3() {
    if (mState != STATE_0) {
        mState = STATE_3;
    }
}

void ChaseManager::Restart() {
    if (mState != STATE_0) {
        Start();
    }
}
