#include "Em310Gargoyle.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "BattleTask.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "PlayerManager.h"
#include "atn/Color.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Keyboard of the debug build, also declared in atn/MindowsCommon.cpp. The type name is unknown.
struct Unk8087EEF0 {
    unsigned char mUnk00[0x34];  // +0x00, unknown
    int mUnk34[0x357];           // +0x34, one table of keys; its real length is unknown
    int mUnkD90;                 // +0xD90, 0 without a keyboard
};

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
extern Unk8087EEF0* lbl_8087EEF0;
int fn_8007708C(Unk8087EEF0* keyboard, int* keys, unsigned short code);
// Dust or spray where a character crosses the ground between two positions.
void fn_8010A308(BattleTask* battle, const atn::Vector3& from, const atn::Vector3& to, float radius);
void fn_8012D8B8(CharaStatus* status);
unsigned short fn_803CD958(const GameScene::UnkA0* route, int index);  // number at an index of the runs
}

static Em310Gargoyle::Unk1510 sBattles[3] = {
    {901, 201, 204, 202, 209, 1001, 1002, 1003, 1004, 1005, {{1011, 1012}, {1021, 1022}, {1031, 1032}, {1041, 1042}}},
    {902, 202, 205, 203, 210, 1101, 1102, 1103, 1104, 1105, {{1111, 1112}, {1121, 1122}, {1131, 1132}, {1141, 1142}}},
    {903, 203, 206, 201, 211, 1201, 1202, 1203, 1204, 1205, {{1211, 1212}, {1221, 1222}, {1231, 1232}, {1241, 1242}}},
};

static inline bool IsKeyPressed(unsigned short code) {
    bool result = false;
    if (lbl_8087EEF0->mUnkD90 != 0 && fn_8007708C(lbl_8087EEF0, lbl_8087EEF0->mUnk34, code) != 0) {
        result = true;
    }
    return result;
}

Em310Gargoyle::Em310Gargoyle(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B0(0),
      mUnk14B4(0),
      mUnk14B8(0),
      mUnk14C4(1.0f),
      mUnk14C8(0),
      mUnk14CC(0.0f),
      mUnk14D0(0),
      mUnk14D4(0),
      mUnk14DC(0),
      mUnk14E0(0),
      mUnk14E4(false),
      mUnk14EC(0),
      mUnk14F0(false),
      mUnk14F1(false),
      mUnk150D(true),
      mUnk1588(0),
      mUnk158C(0),
      mUnk15D0(0.0f),
      mDamageCalcMode(2),
      mUnk15F0(false),
      mUnk15F1(false),
      mDebugDisp(0),
      mBulletRotX(1.3f),
      mBulletRotY(0.5f) {
    const GameScene* scene = GameTask::instance_->mUnk10D8;
    mUnk14C0 = point->mUnk00 - 901;
    mUnk1510 = sBattles[mUnk14C0];
    for (int i = 0; i < 4; i++) {
        mUnk1510.mUnk48[i] = scene->FindPoint(mUnk1510.mUnk28[i].mUnk04)->mPosition -
                             scene->FindPoint(mUnk1510.mUnk28[i].mUnk00)->mPosition;
    }
    for (int i = 0; i < 3; i++) {
        mUnk1500[i] = 0;
        mUnk14F4[i] = 0;
    }
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    while (true) {
        const char* cell = csv.GetNextCell();
        if (cell == 0 || strcmp(cell, "") == 0) {
            break;
        }
        if (strncmp(cell, "ride1", 5) == 0) {
            mUnk14F4[0] = atn::atoi(cell + 6);
        } else if (strncmp(cell, "ride2", 5) == 0) {
            mUnk14F4[1] = atn::atoi(cell + 6);
        } else if (strncmp(cell, "ride3", 5) == 0) {
            mUnk14F4[2] = atn::atoi(cell + 6);
        } else if (strncmp(cell, "sp", 2) == 0) {
            mUnk1510.mUnk14 = atn::atoi(cell + 3);
        } else if (strncmp(cell, "ep", 2) == 0) {
            mUnk1510.mUnk18 = atn::atoi(cell + 3);
        }
    }
    mUnk150C = false;
    mUnk15D4.LoadRequest("ef_uc037.efp");
    mUnk15F4.LoadRequest("ef_cm008.efp");
}

Em310Gargoyle::~Em310Gargoyle() {}

bool Em310Gargoyle::Query() {
    if (!fn_8013655C() && !mUnk15D4.IsLoading() && !mUnk15F4.IsLoading()) {
        for (int i = 0; i < 3; i++) {
            mUnk1500[i] = EnemyManager::instance_->FindByField58(mUnk14F4[i]);
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC21D;
        mStatus.mUnk18 |= 0x3800000;
        atn::MindowsFolder* folder = mUnk1600.CreateFolder("em310");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        folder->AddInt("DamageCalcMode", &mDamageCalcMode, 0, 2, 1, 0, 0);
        folder->AddFloat("BulletRotX", &mBulletRotX, -3.14f, 3.14f, 0.01f, 0, 0);
        folder->AddFloat("BulletRotY", &mBulletRotY, -3.14f, 3.14f, 0.01f, 0, 0);
        mPointMove.mUnkA0 = 2;
        mUnk56C = 1.0f;
        mUnk14A8_04 = 0;
        mActionMode = 6;
        SetControlMode(3);
        return true;
    }
    return false;
}

void Em310Gargoyle::LoopExecute() {
    if (!GameTask::instance_->GetLocalFlag(mUnk1510.mUnk04)) {
        mAIData.mUnkC0 = 0;
        return;
    }
    switch (mDamageCalcMode) {
    case 0:
        mUnk1458 = 1.0f;
        mUnk12A5_40 = 0;
        break;
    case 1:
    case 2:
        mUnk1458 = 0.003f;
        mUnk12A5_40 = 1;
        mStatus.mUnkE8.mUnk9C |= 0x10;
        break;
    }
    mUnk500.x = 1.0f;
    mUnk500.y = 1.0f;
    mUnk500.z = 1.0f;
    mUnk14B4++;
    mStatus.ClearCondition(0x20);
    if (mUnk150D) {
        if (mUnk1500[0] != 0) {
            mUnk1500[0]->mAIData.mUnkC0 = 0;
            mUnk1500[0]->fn_801765D8();
        }
        if (mUnk1500[1] != 0) {
            mUnk1500[1]->mAIData.mUnkC0 = 0;
            mUnk1500[1]->fn_801765D8();
        }
        if (mUnk1500[2] != 0) {
            mUnk1500[2]->mAIData.mUnkC0 = 0;
            mUnk1500[2]->fn_801765D8();
        }
    }
    mAIData.mUnkC0 = 1;
    if (mAIData.mUnkC0 == 0) {
        SetControlMode(3);  // never reached; the game has the call without its arguments (0x8030A97C)
    } else {
        switch (mActionMode) {
        case 7:
            fn_8030C490();
            break;
        case 8:
            fn_8030CBC0();
            break;
        default:
            fn_8030CF84(1);
            break;
        }
    }
    fn_80145334();

    int riders = GameTask::instance_->GetLocalFlag(mUnk1510.mUnk08);
    if (riders == 1) {
        if (!mUnk150C && mUnk1500[1] != 0 && mUnk1500[2] != 0) {
            mUnk1500[1]->mAIData.mUnkC0 = 0;
            mUnk1500[1]->fn_801765D8();
            mUnk1500[2]->mAIData.mUnkC0 = 0;
            mUnk1500[2]->fn_801765D8();
            mUnk1500[1]->mUnkF1C = mModel.GetNodeMatrix("seatpoint_LF");
            mUnk1500[2]->mUnkF1C = mModel.GetNodeMatrix("seatpoint_RF");
            for (int i = 1; i <= 2; i++) {
                mUnk1500[i]->mModel.SetMotion(0, 40, 0.0f, 1, 0, 0.1f, 1);
                mUnk1500[i]->mModel.SetMotionSpeed(0, 0.0f);
                mUnk1500[i]->mModel.mUnk34C = 1;
                mUnk1500[i]->mModel.mMotionSets[0].mUnk20 = 1.0f;
                mUnk1500[i]->mUnk12A7_08 = 1;
                mUnk1500[i]->fn_80145334();
            }
        }
    } else if (riders == 2) {
        if (!mUnk150C && mUnk1500[0] != 0) {
            mUnk1500[0]->mAIData.mUnkC0 = 0;
            mUnk1500[0]->fn_801765D8();
            mUnk1500[0]->mUnkF1C = mModel.GetNodeMatrix("seatpoint_RF");
            mUnk1500[0]->mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
            mUnk1500[0]->mModel.SetMotionSpeed(0, 0.0f);
            mUnk1500[0]->mModel.mUnk34C = 1;
            mUnk1500[0]->mModel.mMotionSets[0].mUnk20 = 1.0f;
            mUnk1500[0]->fn_80145334();
        }
    }

    if (mDebugDisp) {
        if (IsKeyPressed('K')) {
            fn_8030CF84(1);
        }
        if (IsKeyPressed('L')) {
            fn_8030D0D8();
        }
        if (IsKeyPressed('M')) {
            GameTask::instance_->SetLocalFlag(102, 4);
        }
    }
}

void Em310Gargoyle::Draw() {
    if (!GameTask::GetInstance()->GetLocalFlag(mUnk1510.mUnk04)) {
        return;
    }
    fn_80149A30();
    int riders = GameTask::GetInstance()->GetLocalFlag(mUnk1510.mUnk08);
    if (riders == 1) {
        if (!mUnk150C && mUnk1500[1] != 0 && mUnk1500[2] != 0) {
            mUnk1500[1]->fn_80149A30();
            mUnk1500[2]->fn_80149A30();
        }
    } else if (riders == 2) {
        if (!mUnk150C && mUnk1500[0] != 0) {
            mUnk1500[0]->fn_80149A30();
        }
    }
    if (mDebugDisp) {
        for (int i = 0; i < 3; i++) {
            char text[8];  // too short by one character in the game (stack slots 0x08 and 0x10 of 0x8030AF10)
            sprintf(text, "flag::%d", GameTask::GetInstance()->GetLocalFlag(201 + i));
            atn::DrawHelper::GetInstance()->DrawFont(200.0f, 100.0f + i * 10, 10000.0f, 10.0f, 10.0f, text,
                                                     atn::Color(0.0f, 0.5f, 0.0f, 1.0f).ToArgb(), 1, 1, 0.0f, 0);
        }

        atn::Matrix3x4 frontMatrix = atn::EulerMatrix(mRotation);
        atn::Matrix3x4 leftMatrix = atn::EulerMatrix(mRotation);
        atn::Matrix3x4 rightMatrix = atn::EulerMatrix(mRotation);
        atn::Vector3 front(0.0f, 0.0f, 5000000.0f);
        atn::Vector3 left(0.0f, 0.0f, 5000000.0f);
        atn::Vector3 right(0.0f, 0.0f, 5000000.0f);
        front.fn_80011410(frontMatrix);
        atn::DrawHelper::GetInstance()->DrawLine(mPosition, mPosition + front, 100.0f,
                                                 atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb());
        leftMatrix.fn_80149624(80.0f);
        left.fn_80011410(leftMatrix);
        rightMatrix.fn_80149624(-80.0f);
        right.fn_80011410(rightMatrix);
        atn::DrawHelper::GetInstance()->DrawLine(mPosition, mPosition + left, 100.0f,
                                                 atn::Color(1.0f, 0.0f, 0.0f, 1.0f).ToArgb());
        atn::DrawHelper::GetInstance()->DrawLine(mPosition, mPosition + right, 100.0f,
                                                 atn::Color(1.0f, 0.0f, 0.0f, 1.0f).ToArgb());

        for (int i = 0; i < 4; i++) {
            GameScene* scene = GameTask::GetInstance()->GetScene();
            atn::Color color(0.0f, 0.0f, 0.0f, 0.0f);
            color.Set(0.25f * i, 0.25f * i, 0.25f * i, 1.0f);
            atn::Vector3 rotation = atn::fn_80011034(mUnk1510.mUnk48[i]).GetNormalize();
            rotation.x = 0.0f;
            rotation.z = 0.0f;
            atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
            atn::Vector3 direction(0.0f, 0.0f, 1000.0f);
            direction.fn_80011410(matrix);
            atn::DrawHelper::GetInstance()->DrawLine(
                scene->FindPoint(mUnk1510.mUnk28[i].mUnk00)->mPosition,
                scene->FindPoint(mUnk1510.mUnk28[i].mUnk00)->mPosition + direction, 1000.0f, color.ToArgb());
            char text[32];
            sprintf(text, "rot[%d]%f", i,
                    atn::RadToDeg((atn::fn_80011034(mUnk1510.mUnk48[i]) - mRotation).GetNormalize().y));
            atn::DrawHelper::GetInstance()->DrawFont(300.0f, 100 + i * 10, 1000.0f, 20.0f, 10.0f, text, color.ToArgb(),
                                                     1, 1, 0.0f, 0);
        }
    }
}

void Em310Gargoyle::Damaged(AttackInfo& info, int a) {
    switch (mDamageCalcMode) {
    case 1:
        if (info.mSkill != 0 && info.mSkill->mId == 316) {
            info.mUnk0C |= 0x880;
        }
        EnemyTask::Damaged(info, a);
        break;
    case 2:
    case 0:
        if (info.mSkill != 0 && (info.mSkill->mId == 316 || info.mSkill->mId == 9004)) {
            info.mUnk0C |= 0x800;
        } else {
            info.mUnk64.mUnk04 = 0;
            info.mUnk90 = 1;
            break;
        }
        if ((info.mUnk1C - mModel.GetNodeMatrix("head")->GetTranslation()).GetSquareLength() < 900.0f) {
            info.mUnk0C |= 0x80000000;
        }
        fn_80151448(info);
        DamagedSub(info);
        if (mDamageCalcMode == 0) {
            mStatus.mUnkE8.mUnk08 = 1000.0f;
        }
        break;
    }
}

void Em310Gargoyle::DamagedSub(AttackInfo& info) {
    if (IsUnkI()) {
        if (!mUnk14F1) {
            mUnk14F1 = true;
            GameTask::instance_->SetLocalFlag(207, 1);
            GameTask::instance_->SetLocalFlag(102, GameTask::instance_->GetLocalFlag(102) + 1);
            mModel.SetMotion(0, 51, 0.0f, 0, 0, 0.1f, 1);
            if (GameTask::instance_->GetLocalFlag(102) <= 3) {
                fn_80232B7C(this, 100);
                atn::EffectManager::instance_->PlayEfp(mUnk15D4, &mModel, 1.0f);
            }
        }
    } else if (info.mUnk64.mUnk04 > mStatus.mUnkE8.mUnk84 * 0.05f) {
        mModel.SetMotion(0, 51, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em310Gargoyle::fn_8030B74C(const atn::Vector3* points, float rate) {
    atn::Vector3 position =
        atn::fn_8028AC70(points[0], points[1], points[2], points[3], rate < 1.0f ? rate : 1.0f);
    atn::Vector3 direction = position - mPosition;
    direction.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(direction);
    mPosition = position;

    atn::Vector3 before = points[1] - points[0];
    atn::Vector3 now = points[2] - points[1];
    atn::Vector3 after = points[3] - points[2];
    if (before.GetSquareLength() < 0.0001f) {
        before = now;
    }
    if (after.GetSquareLength() < 0.0001f) {
        after = now;
    }
    before.fn_800F7FF0();
    now.fn_800F7FF0();
    after.fn_800F7FF0();
    float angleBefore = atn::fn_80011034(before).y;
    float angleNow = atn::fn_80011034(now).y;
    float angleAfter = atn::fn_80011034(after).y;
    float turnBefore = atn::NormalizeAngle(angleNow - angleBefore);
    float turnAfter = atn::NormalizeAngle(angleAfter - angleNow);
    float tilt = -atn::Lerp(turnBefore, turnAfter, rate);
    tilt *= 0.8f;
    tilt += mUnk15D0;
    mUnk15D0 *= 0.8f;
    mRotation.x = rotation.x;
    mRotation.y = rotation.y;
    mRotation.z = 0.1f * (tilt - mRotation.z) + mRotation.z;
}

void Em310Gargoyle::fn_8030B92C() {
    mUnk14C4 += (4.0f - mUnk14C4) * 0.2f;
    int first = GameTask::instance_->mUnk10D8->fn_803C17FC(mUnk1510.mUnk14);
    int last = GameTask::instance_->mUnk10D8->fn_803C17FC(mUnk1510.mUnk18);
    int route[4];
    route[0] = mUnk158C;
    route[1] = mUnk1588;
    route[2] = fn_803CD958(&GameTask::instance_->mUnk10D8->mUnkA0[route[1] - 1], last - 1);
    if (route[2] == 0) {
        route[2] = first;
    }
    route[3] = fn_803CD958(&GameTask::instance_->mUnk10D8->mUnkA0[route[2] - 1], last - 1);
    if (route[3] == 0) {
        route[3] = first;
    }
    atn::Vector3 points[4];
    for (int i = 0; i < 4; i++) {
        points[i] = GameTask::instance_->mUnk10D8->fn_8030C190(route[i])->mPosition;
    }
    mUnk1590 += mUnk14C4 / (points[2] - points[1]).fn_8000D3A4();
    fn_8030B74C(points, mUnk1590);
    if (mUnk1590 >= 1.0f) {
        mUnk158C = mUnk1588;
        mUnk1588 = route[2];
        mUnk1590 = 0.0f;
        if (mModel.GetMotionNo(0) == 20) {
            atn::Vector3 now = points[2] - points[1];
            atn::Vector3 after = points[3] - points[2];
            if (now.GetSquareLength() > 0.001f && after.GetSquareLength() > 0.001f) {
                now.fn_800F7FF0();
                after.fn_800F7FF0();
                if (atn::fn_80011034(after).x - atn::fn_80011034(now).x < -0.2617994f && atn::fn_80011034(after).x < -0.17453292f) {
                    mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
                }
            }
        }
    } else if (mModel.GetMotionNo(0) != 20 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mModel.SetMotion(0, mUnk14F1 ? 46 : 20, 0.0f, 1, 0, 0.1f, 1);
    }
}

void Em310Gargoyle::fn_8030C1A4(CharaTask* rider, const atn::Vector3& direction) {
    rider->mUnkF1C = 0;
    rider->mUnk12A6_80 = 0;
    rider->fn_80176ACC();
    rider->ResumeTask();
    rider->mUnk570 = 2.0f;
    fn_8012D8B8(&rider->mStatus);
    rider->mActionMode = 0;
    rider->fn_8015495C(0, 1, 1, 1);
    rider->mRotation = atn::Vector3(0.0f, atn::fn_80011034(direction.GetNormalize()).y, 0.0f);
    rider->fn_80145334();
    rider->mAIData.mUnkC0 = 1;
    rider->mUnk12A7_08 = 0;
    rider->StartDropDown(lbl_807C7030);
}

void Em310Gargoyle::fn_8030C490() {
    GameScene* scene = GameTask::GetInstance()->GetScene();
    SetControlMode(3);
    fn_8030B92C();
    if (mUnk14F1) {
        // Dives through the nearest pair of points in front of it.
        float minLength = 1e16f;
        int index = -1;
        for (int i = 0; i < 4; i++) {
            GameScene* scene = GameTask::GetInstance()->GetScene();
            atn::Vector3 position = mPosition + fn_8014052C() * 150.0f;
            atn::Vector3 distance = scene->FindPoint(mUnk1510.mUnk28[i].mUnk00)->mPosition - position;
            float length = distance.fn_8000D3A4();
            float angle = atn::NormalizeDegree(atn::RadToDeg(atn::fn_80011034(distance).y - mRotation.y));
            if (angle < 80.0f && angle > -80.0f && length < minLength) {
                minLength = length;
                index = i;
            }
        }
        if (index != -1) {
            mUnk14E8 = index;
            fn_8030D0D8();
        }
        return;
    }

    atn::Vector3 shootPosition(scene->FindPoint(mUnk1510.mUnk24)->mPosition);
    atn::Vector3 shootDistance = shootPosition - mPosition;
    if (shootDistance.fn_801C3910() < 20.0f && !mUnk15F0) {
        mUnk14B8 = 1;
        mUnk14E4 = true;
        mUnk15F0 = true;
        GameTask::GetInstance()->SetLocalFlag(208, 1);
    }
    if (mUnk14E0 > 60) {
        mUnk14D4 = 0;
        mUnk14E0 = 0;
    }
    if (mUnk14D0 > 20 && mUnk14E4 && mUnk14D4 < 4) {
        const db::Skill* skill = db::GetSkill(311);
        const atn::Matrix3x4* seat = mModel.GetNodeMatrix(mUnk14D4 % 2 == 0 ? "seatpoint_LF" : "seatpoint_RF");
        if (seat == 0) {
            seat = &mModel.fn_80266154();
        }
        atn::Matrix3x4 matrix(*seat);
        atn::Vector3 position = matrix.GetTranslation();
        matrix.fn_8010F668();
        atn::Vector3 direction(0.0f, -1.0f, 1.0f);
        direction.fn_80011410(matrix);
        BattleTask::GetInstance()->Throw(this, skill, position, direction, 0, 0, 0, 0.0f, 1.0f);
        mUnk14D0 = 0;
        mUnk14D4++;
    }
    mUnk14D0++;
    if (mUnk14D4 == 4) {
        mUnk14E0++;
    }

    if (!mUnk150C) {
        atn::Vector3 dropPosition(scene->FindPoint(mUnk1510.mUnk20)->mPosition);
        atn::Vector3 dropDistance = dropPosition - mPosition;
        if (dropDistance.fn_801C3910() < 20.0f) {
            atn::Vector3 rotation(mRotation.x, mRotation.y + 45.0f, mRotation.z);  // not used
            atn::Matrix3x4 matrix = atn::fn_8030CA38(mRotation);
            // Fewer riders get down against a small party.
            int count = -3;
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
                if (player->IsUnkD() && player->GetAIData()->mUnkC0) {
                    count++;
                }
            }
            // The game converts 45 degrees with the function for radians.
            if (GameTask::GetInstance()->GetLocalFlag(mUnk1510.mUnk08) == 1) {
                if (mUnk1500[1] != 0 && mUnk1500[2] != 0) {
                    atn::Matrix3x4 leftMatrix(matrix);
                    atn::Matrix3x4 rightMatrix(matrix);
                    atn::Vector3 left(0.0f, 0.0f, 1.0f);
                    atn::Vector3 right(0.0f, 0.0f, 1.0f);
                    leftMatrix.fn_80149624(atn::RadToDeg(45.0f));
                    rightMatrix.fn_80149624(atn::RadToDeg(-45.0f));
                    left.fn_80011410(leftMatrix);
                    right.fn_80011410(rightMatrix);
                    if (count < 4) {
                        fn_8030C1A4(mUnk1500[1], left);
                    }
                    if (count < 3) {
                        fn_8030C1A4(mUnk1500[2], right);
                    }
                }
            } else if (GameTask::GetInstance()->GetLocalFlag(mUnk1510.mUnk08) == 2) {
                if (mUnk1500[0] != 0) {
                    atn::Matrix3x4 leftMatrix(matrix);
                    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                    leftMatrix.fn_80149624(atn::RadToDeg(45.0f));
                    direction.fn_80011410(matrix);
                    fn_8030C1A4(mUnk1500[0], direction);
                }
            }
            mUnk150C = true;
            GameTask::GetInstance()->SetLocalFlag(mUnk1510.mUnk10, 1);
            mUnk14E4 = false;
            mUnk14B8 = 0;
        }
    }

    int last = GameTask::GetInstance()->GetScene()->fn_803C17FC(mUnk1510.mUnk18);
    atn::Vector3 lastPosition(scene->fn_8030C190(last)->mPosition);
    atn::Vector3 lastDistance = lastPosition - mPosition;
    if (lastDistance.fn_801C3910() < 20.0f) {
        fn_8030CF84(0);
        mUnk15F0 = false;
    }
}

void Em310Gargoyle::fn_8030CBC0() {
    atn::Vector3 points[4];
    switch (mUnk14B0) {
    case 0:
        mUnk1590 += mUnk14C4 / (mUnk1594[2] - mUnk1594[1]).fn_8000D3A4();
        points[0] = mUnk1594[0];
        points[1] = mUnk1594[1];
        points[2] = mUnk1594[2];
        points[3] = mUnk1594[3];
        break;
    case 1:
        mUnk1590 += mUnk14C4 / (mUnk1594[3] - mUnk1594[2]).fn_8000D3A4();
        points[0] = mUnk1594[1];
        points[1] = mUnk1594[2];
        points[2] = mUnk1594[3];
        points[3] = mUnk1594[4];
        break;
    case 2:
        mUnk1590 += mUnk14C4 / (mUnk1594[4] - mUnk1594[3]).fn_8000D3A4();
        points[0] = mUnk1594[2];
        points[1] = mUnk1594[3];
        points[2] = mUnk1594[4];
        points[3] = mUnk1594[4];
        break;
    }
    fn_8030B74C(points, mUnk1590);
    if (mModel.GetMotionNo(0) == 51 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mModel.SetMotion(0, 46, 0.0f, 1, 0, 0.1f, 1);
    }
    if (mUnk1590 >= 1.0f) {
        mUnk14B0++;
        mUnk1590 = 0.0f;
        if (mUnk14B0 == 3) {
            mActionMode = 6;
            SetControlMode(3);
            mUnk14F0 = false;
            mUnk14F1 = false;
            mUnk14EC = 0;
            mUnk15F0 = false;
            mUnk14E8 = -1;
            fn_8012D8B8(&mStatus);
            GameTask::instance_->SetLocalFlag(mUnk1510.mUnk04, 0);
            atn::EffectManager::instance_->GroupClear(this, 100, 0);
            mColliCapsule.ClearFlags(1);
        }
    }
    atn::Vector3 position = mModel.GetNodeMatrix("neck")->GetTranslation();
    fn_8010A308(BattleTask::instance_, mUnk15E4, position, mUnk5B0);
    mUnk15E4 = position;
}

void Em310Gargoyle::fn_8030CF84(int start) {
    mActionMode = 7;
    if (start) {
        int first = GameTask::instance_->mUnk10D8->fn_803C17FC(mUnk1510.mUnk14);
        int last = GameTask::instance_->mUnk10D8->fn_803C17FC(mUnk1510.mUnk18);
        mUnk158C = last;
        mUnk1588 = first;
        mUnk1590 = 0.0f;
        mPosition = GameTask::instance_->mUnk10D8->fn_8030C190(first)->mPosition;
        mUnk15D0 = 0.0f;
        mModel.mUnk34C = 1;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.mMotionSets[0].mBlend = 1.0f;
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    }
    int riders = 1;
    if (mUnk1500[1] != 0 && mUnk1500[2] != 0 &&
        !((mUnk1500[1]->IsFreezeTask() || mUnk1500[1]->IsUnkI()) &&
          (mUnk1500[2]->IsFreezeTask() || mUnk1500[2]->IsUnkI()))) {
        riders = 0;
    }
    GameTask::instance_->SetLocalFlag(mUnk1510.mUnk08, riders);
    mUnk150D = false;
    mUnk14EC = 0;
    mUnk150C = false;
}

void Em310Gargoyle::fn_8030D0D8() {
    mActionMode = 8;
    SetControlMode(3);
    const GameScene* scene = GameTask::instance_->mUnk10D8;
    mUnk1594[0] = scene->fn_8030C190(mUnk158C)->mPosition;
    mUnk1594[1] = mPosition;
    mUnk1594[2] = mPosition + fn_8014052C() * 150.0f;
    mUnk1594[2].y += 20.0f;
    mUnk1594[3] = scene->FindPoint(mUnk1510.mUnk28[mUnk14E8].mUnk00)->mPosition;
    mUnk1594[4] = scene->FindPoint(mUnk1510.mUnk28[mUnk14E8].mUnk04)->mPosition;
    mUnk1590 = 0.0f;
    mUnk14B0 = 0;
    mUnk15E4 = mModel.GetNodeMatrix("neck")->GetTranslation();
    fn_800EB7A0();
}

void Em310Gargoyle::UpdateCollision() {
    mUnk620 = mUnk5B0;
    mUnk614 = mModel.GetNodeMatrix("hips")->GetTranslation();
    atn::Vector3 start = mUnk614;
    atn::Vector3 end(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 matrix = atn::EulerMatrixYXZ(mRotation);
    end.fn_80011410(matrix);
    end += start;
    mColliCapsule.Set(start, end, mUnk620);
}

void Em310Gargoyle::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mPosition = mUnk614;
    sphere.mRadius = mUnk620;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em310Gargoyle::UpdateDamageSphere() {
    if (mDamageSpheres.size() != 0) {
        DamageSphere& sphere = mDamageSpheres[0];
        sphere.mPosition = mUnk614;
        sphere.mRadius = mUnk620;
    }
}
