#include "ChaseManager.h"
#include "Config.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "TownTask.h"
#include "atn/IRender.h"
#include "atn/Matrix4x4.h"

#include <float.h>
#include <math.h>
#include <revolution/MTX.h>

class EnvSeManager;

namespace atn {
class EffectManager;
}

// Only the member used here is listed.
struct CharaTask::Unk60 {
    unsigned char mUnk00[0x24];  // +0x00, unknown
    int mUnk24;                  // +0x24, 0x35 for the guards of the chase
};

extern "C" {
extern atn::RenderParam* lbl_8087EFB4;
extern EnemyManager* lbl_8087F408;
extern EnvSeManager* lbl_8087F418;
extern GameTask* lbl_8087F430;
extern PlayerManager* lbl_8087F8A0;
extern TownTask* lbl_8087FA20;
extern Config* gPlayEffectDrawGlobal__3gmk;
extern atn::EffectManager* gPlayEffectGlobal__3gmk;

f32 PSVECSquareMag(const Vec* v);
void fn_805F9750(const Mtx44 mtx, const Vec* src, Vec* dst);

void fn_8014C0B4(CharaTask* chara, int index, int motionNo);
void fn_8014C228(CharaTask* chara);
void fn_801598B4(CharaTask* chara, ChaserGuard* guard, int a, int b);
void fn_80159E9C(CharaTask* chara);
void fn_8015A184(CharaTask* chara);
void fn_80232B7C(const atn::Task* owner, int group);
int fn_80239D58(atn::EffectManager* manager, const atn::Task* owner, int group);
// Stops the effects of the owner, despite its name.
void BeginPlayEffect__3gmkFPQ23gmk16PlayEffectGlobalP13GimmickCommonii(atn::EffectManager* manager,
                                                                      const atn::Task* owner, int group, int a);
void fn_8023A098(atn::EffectManager* manager, const atn::Task* owner, int group, unsigned int flags);
// atn::EffectManager::PlayEx in the RSO.
int fn_8023A680(atn::EffectManager* manager, const atn::EffFile* eff, int a, int b, const atn::Matrix3x4* matrix,
                const atn::Vector3* position, const atn::Vector3* rotation, float scale,
                const atn::Color* color, unsigned int c, unsigned int d, int e);
void fn_80360780(EnvSeManager* manager, int enable, int flags, int frame);
int fn_804AABA8(MiniMapTask* miniMap, atn::Vector3 position, const atn::Color& color, float scale);
void fn_804AAD54(MiniMapTask* miniMap, int iconNo);
}

ChaseManager* ChaseManager::sInstance;

static inline MiniMapTask* GetMiniMap() {
    return lbl_8087FA20 != 0 ? lbl_8087FA20->mMiniMap : 0;
}

static inline atn::Vector3 GetViewDirection(const atn::RenderParam* render) {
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

static inline atn::Matrix3x4 RotMatrix(char axis, float angle) {
    atn::Matrix3x4 result;
    PSMTXRotRad(result.m, axis, angle);
    return result;
}

static inline atn::Matrix3x4 operator*(const atn::Matrix3x4& a, const atn::Matrix3x4& b) {
    atn::Matrix3x4 result;
    PSMTXConcat(a.m, b.m, result.m);
    return result;
}

static inline void SetIdentity(atn::Matrix3x4& matrix) {
    matrix.m[0][1] = matrix.m[0][2] = matrix.m[0][3] = matrix.m[1][0] = matrix.m[1][2] = matrix.m[1][3] =
        matrix.m[2][0] = matrix.m[2][1] = matrix.m[2][3] = 0.0f;
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 1.0f;
}

// Rotation around x, then y, then z.
static inline void SetEuler(atn::Matrix3x4& result, const atn::Vector3& rotation) {
    SetIdentity(result);
    if (0.0f != rotation.z) {
        result = result * RotMatrix('z', rotation.z);
    }
    if (0.0f != rotation.y) {
        result = result * RotMatrix('y', rotation.y);
    }
    if (0.0f != rotation.x) {
        result = result * RotMatrix('x', rotation.x);
    }
}

static inline atn::Vector3 GetRow(const atn::Matrix3x4& matrix, int row) {
    return atn::Vector3(matrix.m[row][0], matrix.m[row][1], matrix.m[row][2]);
}

static inline atn::Vector3 GetTranslation(const atn::Matrix3x4& matrix) {
    return atn::Vector3(matrix.m[0][3], matrix.m[1][3], matrix.m[2][3]);
}

static inline void SetRow(atn::Matrix4x4& matrix, int row, const atn::Vector3& v) {
    matrix.m[row][0] = v.x;
    matrix.m[row][1] = v.y;
    matrix.m[row][2] = v.z;
}

static inline void SetTranslation(atn::Matrix4x4& matrix, const atn::Vector3& v) {
    matrix.m[0][3] = v.x;
    matrix.m[1][3] = v.y;
    matrix.m[2][3] = v.z;
}

static inline atn::Matrix4x4 ToMatrix4x4(const atn::Matrix3x4& matrix) {
    atn::Matrix4x4 result;
    result.m[3][0] = 0.0f;
    result.m[3][1] = 0.0f;
    result.m[3][2] = 0.0f;
    result.m[3][3] = 1.0f;
    SetRow(result, 0, GetRow(matrix, 0));
    SetRow(result, 1, GetRow(matrix, 1));
    SetRow(result, 2, GetRow(matrix, 2));
    SetTranslation(result, GetTranslation(matrix));
    return result;
}

// Turns a direction into the rotation around x and y that points along it.
static inline void DirectionToRotation(atn::Vector3& v) {
    atn::Vector3 rotation;
    if ((float)__fabs(v.z) < FLT_EPSILON) {
        rotation.y = v.x > 0.0f ? M_PI / 2 : -M_PI / 2;
    } else {
        rotation.y = atan2(v.x, v.z);
    }
    atn::Matrix4x4 matrix = ToMatrix4x4(RotMatrix('y', -rotation.y));
    atn::Vector3 direction = v;
    fn_805F9750(matrix.m, (const Vec*)&direction, (Vec*)&direction);
    if ((float)__fabs(direction.z) < FLT_EPSILON) {
        rotation.x = -(direction.y > 0.0f ? M_PI / 2 : -M_PI / 2);
    } else {
        rotation.x = -(float)atan2(direction.y, direction.z);
    }
    rotation.z = 0.0f;
    v = rotation;
}

static inline void SetRotation(atn::Vector3& rotation, const atn::Vector3& direction) {
    rotation = direction;
    DirectionToRotation(rotation);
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
    BeginPlayEffect__3gmkFPQ23gmk16PlayEffectGlobalP13GimmickCommonii(gPlayEffectGlobal__3gmk, this, 0, 0);
}

inline void ChaseManager::PlayDirectionEff(const atn::EffFile& eff, const atn::Matrix3x4& matrix) {
    fn_8023A680(gPlayEffectGlobal__3gmk, &eff, -1, 5, &matrix, 0, 0, 1.0f, 0, 0, -1, 1);
}

inline void ChaseManager::SetDirectionType(int type) {
    if (mDirectionType != type) {
        StopDirectionEff();
    }
    mDirectionType = type;
    switch (mDirectionType) {
    case 0:
        gPlayEffectDrawGlobal__3gmk->mUnk52C.Set(0.0f, 11.5f, 8.0f);
        gPlayEffectDrawGlobal__3gmk->mUnk538 = 0.0f;
        break;
    case 1:
        gPlayEffectDrawGlobal__3gmk->mUnk52C.Set(0.0f, 30.0f, 0.0f);
        gPlayEffectDrawGlobal__3gmk->mUnk538 = 0.0f;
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
    if (lbl_8087F8A0 != 0 && lbl_8087F8A0->GetHead() != 0) {
        fn_8014C228(lbl_8087F8A0->GetHead());
    }
    if (lbl_8087F418 != 0) {
        fn_80360780(lbl_8087F418, 1, 8, 60);
    }
}

void ChaseManager::Start() {
    ResetFound();
    mFrame = 0;
    for (int i = 0; i < mPlayers.size(); i++) {
        if (mPlayers[i] != lbl_8087F8A0->GetHead()) {
            fn_8015A184(mPlayers[i]);
        }
    }
    if (lbl_8087F418 != 0) {
        fn_80360780(lbl_8087F418, 0, 8, 60);
    }
}

void ChaseManager::FoundPlayer(ChaserGuard* guard, PlayerTask* player) {
    if (mFoundGuard == 0) {
        mFoundGuard = guard;
        mFoundFrame = 0;
        mState = STATE_2;
        mFoundPlayer = player;
        fn_801598B4(player, guard, gPlayEffectDrawGlobal__3gmk->mUnk524, gPlayEffectDrawGlobal__3gmk->mUnk528);
        lbl_8087F430->mUnk5660 = 1;
        for (int i = 0; i < mPlayers.size(); i++) {
            if (mPlayers[i] != mFoundPlayer) {
                fn_80159E9C(mPlayers[i]);
            }
        }
    }
    mGuards.push_back(guard);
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
    if (lbl_8087F8A0 != 0 && lbl_8087F8A0->GetHead() != 0) {
        fn_8014C228(lbl_8087F8A0->GetHead());
    }
    if (lbl_8087F418 != 0) {
        fn_80360780(lbl_8087F418, 1, 8, 60);
    }
}

bool ChaseManager::Query() {
    return !mUnkFC[0].IsLoading() && !mUnk114[0].IsLoading() && !mUnkFC[1].IsLoading() &&
           !mUnk114[1].IsLoading() && !mUnk12C[0].IsLoading() && !mUnk12C[1].IsLoading();
}

void ChaseManager::LoopExecute() {
    if (mState != STATE_0 && lbl_8087F8A0 != 0 && lbl_8087F8A0->GetHead() != 0) {
        mFrame++;
        lbl_8087F430->SetUnk8A0(0);
        if (lbl_8087F8A0->GetHead()->mUnk484[3] != 31) {
            fn_8014C0B4(lbl_8087F8A0->GetHead(), 3, 31);
            fn_8014C0B4(lbl_8087F8A0->GetHead(), 2, 25);
        }
        mUnk54 = 0;
        mUnk50 = 0;
        mUnk4C = 0;
        for (EnemyTask* enemy = lbl_8087F408->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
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
        lbl_8087F430->SetUnk8A0(mFoundPlayer);
    }

    PlayerTask* player = lbl_8087F8A0->GetHead();
    if (mDirectionDraw != 0 && lbl_8087F430 != 0 && lbl_8087F430->mUnk54E4 == 0 && mTargetPointId > 0 &&
        !player->mUnk12A7_40 && !IsHidden(player)) {
        atn::Vector3 position = player->mPosition;
        atn::Vector3 direction = mTargetPosition - position;
        float distance = Length(direction);
        Normalize(direction);
        if (mDirectionType == 1) {
            direction.y = 0.0f;
        }
        atn::Vector3 offset = gPlayEffectDrawGlobal__3gmk->mUnk52C;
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

        atn::Vector3 view = GetViewDirection(lbl_8087EFB4);
        atn::Vector3 up(0.0f, 1.0f, 0.0f);
        PSVECCrossProduct((const Vec*)&view, (const Vec*)&up, (Vec*)&axis);
        PSMTXRotAxisRad(axisMatrix.m, (const Vec*)&axis, gPlayEffectDrawGlobal__3gmk->mUnk538);
        atn::Matrix3x4 matrix144;
        atn::Matrix3x4 transMatrix144;
        PSMTXTrans(transMatrix144.m, position.x, position.y, position.z);
        PSMTXConcat(transMatrix144.m, axisMatrix.m, matrix144.m);
        mUnk144 = matrix144;
        atn::Matrix3x4 matrix;
        atn::Matrix3x4 rotationMatrix;
        atn::Matrix3x4 eulerMatrix;
        atn::Matrix3x4 transMatrix;
        SetEuler(eulerMatrix, rotation);
        PSMTXTrans(transMatrix.m, position.x, position.y, position.z);
        PSMTXConcat(axisMatrix.m, eulerMatrix.m, rotationMatrix.m);
        PSMTXConcat(transMatrix.m, rotationMatrix.m, matrix.m);
        mUnk174 = matrix;

        fn_8023A098(gPlayEffectGlobal__3gmk, this, 0, 2);
        if (distance < 15.0f) {
            if (mEffFrame > 0.5f) {
                if (fn_80239D58(gPlayEffectGlobal__3gmk, this, 0)) {
                    StopDirectionEff();
                }
                fn_80232B7C(0, 0);
                PlayDirectionEff(mUnk12C[mDirectionType], mUnk174);
                mEffFrame = 0.0f;
            }
        } else if (!fn_80239D58(gPlayEffectGlobal__3gmk, this, 0)) {
            fn_80232B7C(this, 0);
            if (mDirectionType != 0) {
                PlayDirectionEff(mUnkFC[mDirectionType], mUnk144);
            }
            PlayDirectionEff(mUnk114[mDirectionType], mUnk174);
            mEffFrame = 1.0f;
        } else {
            mEffFrame += 1.0f;
        }
    } else if (fn_80239D58(gPlayEffectGlobal__3gmk, this, 0)) {
        StopDirectionEff();
    }
}

void ChaseManager::Draw() {}

// The original appends without testing the capacity, unlike static_vector::push_back.
void ChaseManager::AddPlayer(int id) {
    if (id == 0) {
        mPlayers.push_back(lbl_8087F8A0->GetHead());
    } else {
        PlayerTask* player = lbl_8087F8A0->FindByField58(id);
        mPlayers.push_back(player);
        fn_8015A184(player);
    }
}

void ChaseManager::SetTarget(int pointId) {
    RemoveMiniMapIcon();
    const GameTask::Unk10D8Point* point = lbl_8087F430->FindPoint(pointId);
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
