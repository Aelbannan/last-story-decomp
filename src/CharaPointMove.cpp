#include "CharaPointMove.h"

#include "AIManager.h"
#include "CharaTask.h"
#include "Config.h"
#include "Event/Manager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"

// The scene of the game or, while there is no game, of the event viewer. Inlined at every use; the name is descriptive.
static inline GameScene* GetCurrentScene() {
    if (GameTask::instance_ != 0) {
        return GameTask::instance_->GetScene();
    }
    if (Event::Manager::s_Instance != 0) {
        return Event::Manager::s_Instance->mScene;
    }
    return 0;
}

inline atn::Vector3 CharaPointMove::GetPointPosition(int no) const {
    GameScene* scene = GetCurrentScene();
    if (HasFlag(2)) {
        return scene->mUnk98[no - 1].mPosition;
    }
    if (HasFlag(0x10)) {
        atn::Vector3 up(0.0f, 1.0f, 0.0f);
        atn::Vector3 side = mUnk58.CrossProduct(up);
        if (0.0f == side.GetSquareLength()) {
            side = up;
        } else {
            side = side.GetNormalize();
        }
        return scene->fn_803C1338(no, side);
    }
    return scene->fn_803C11A4(no);
}

CharaPointMove::CharaPointMove()
    : mUnk0C(0), mUnk2C(1), mUnkA0(0), mOwner(0) {
    mUnk70.mPosition.Set(0.0f, 0.0f, 0.0f);
    mUnk70.mDirection.Set(0.0f, 0.0f, 1.0f);
    mUnk70.mStartRadius = 0.0f;
    mUnk70.mEndRadius = 0.0f;
    fn_8012539C();
    mUnk2C = 1;
}

void CharaPointMove::fn_8012539C() {
    if (mUnk2C == 0) {
        GameScene* scene = GetCurrentScene();
        if (scene != 0 && mUnk0C > 0) {
            scene->mUnkAC[mUnk0C - 1].mUnk3C = 0;
        }
    }
    mUnk40 = -1;
    mUnk48 = 0;
    mUnk90 = 0;
    mUnk64 = atn::constant::VEC3_ZERO;
    mUnk98 = 0;
    mUnk94 = 1;
    mUnk00 = mUnk04 = mUnk08 = mUnk0C = 0;
    mUnk10 = atn::constant::VEC3_ZERO;
    mUnk1C = 0;
    mUnk20 = 0;
    mTarget = 0;
    mUnk28 = 0.0f;
    mUnk2C = 0;
}

bool CharaPointMove::fn_80125474() const {
    GameScene* scene = GetCurrentScene();
    if (scene == 0) {
        return false;
    }
    if ((mUnk04 > 0 && mUnk04 <= scene->mUnk74 && scene->mUnk98[mUnk04 - 1].mUnk2C == 0) ||
        (mUnk08 > 0 && mUnk08 <= scene->mUnk74 && scene->mUnk98[mUnk08 - 1].mUnk2C == 0) ||
        (mUnk0C > 0 && mUnk0C <= scene->mUnkA8 && scene->mUnkAC[mUnk0C - 1].mUnk38 == 0)) {
        return false;
    }
    if (mUnk08 <= 0) {
        return false;
    }
    if (mUnk40 == 0 && mUnk04 <= 0) {
        return false;
    }
    if (mUnk40 == 1 && mUnk0C <= 0) {
        return false;
    }
    if ((mUnk40 == 4 || mUnk40 == 6 || mUnk40 == 7) && mTarget == 0) {
        return false;
    }
    return true;
}

int CharaPointMove::fn_801255C8() {
    if (mOwner->fn_8013C404(0x20)) {
        mUnk48 |= 0x10;
    }
    if (fn_80125474()) {
        if (mOwner->mUnk12A4_80) {
            mOwner->fn_801539E0();
        }
        if (mOwner->mUnk12A7_40) {
            mOwner->SetCrouch(0);
        }
        GameScene* scene = GetCurrentScene();
        mUnk44 = mUnk40;
        if (!HasFlag(0x40) && fn_80128CF8()) {
            fn_80129144();
        } else {
            switch (mUnk40) {
            case 0:
                mUnk4C = GetPointPosition(mUnk04);
                break;
            case 1:
                if (mUnk04 > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mUnk04);
                } else {
                    mUnk4C = mUnk10;
                    mUnk94 = 0;
                }
                break;
            case 3:
                if (mUnk04 > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mUnk04);
                } else {
                    mUnk4C = scene->FindPoint(mUnk20)->mPosition;
                    mUnk94 = 0;
                }
                break;
            case 4:
                if (mUnk04 > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mUnk04);
                } else {
                    mUnk4C = mTarget->GetPosition();
                    mUnk94 = 0;
                }
                break;
            case 6:
                if (mUnk04 > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mUnk04);
                } else {
                    mUnk4C = mOwner->GetPosition();
                    mUnk94 = 0;
                }
                break;
            case 5:
                if (mUnk04 > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mUnk04);
                } else {
                    mUnk4C = mUnk30;
                    mUnk94 = 0;
                }
                break;
            case 7:
                if (mUnk04 > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mUnk04);
                } else {
                    mUnk4C = mTarget->GetPosition();
                    atn::Vector3 offset = mTarget->fn_8014052C();
                    offset.fn_80011410(atn::RotMatrixY(mUnk9C));
                    mUnk4C += offset * 15.0f;
                    mUnk94 = 0;
                }
                break;
            }
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        mUnk70 = fn_80129670(mUnk00, mUnk04);
        return 1;
    }
    mUnk2C = 1;
    return 0;
}

void CharaPointMove::fn_80126214() {
    if (!fn_80125474()) {
        fn_80127D8C(0, 0, 0);
        return;
    }
    GameScene* scene = GetCurrentScene();
    mUnk58 = mUnk4C - mOwner->GetPosition();
    switch (mUnk40) {
    case 0:
        if (mUnk44 == 4) {
            mUnk08 = scene->fn_803C1560(mTarget->GetPosition(), mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1);
        } else if (mUnk44 == 5) {
            mUnk08 = scene->fn_803C1560(mUnk30, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1);
        } else if (mUnk44 == 7) {
            atn::Vector3 position = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->fn_8014052C();
            offset.fn_80011410(atn::RotMatrixY(mUnk9C));
            position += offset * 15.0f;
            mUnk08 = scene->fn_803C1560(position, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1);
        }
        if (mUnk58.GetSquareLength() < 100.0f) {
            mUnk90 = 0;
            if (mUnk04 == mUnk08 || fn_80128CF8()) {
                fn_80129144();
            } else {
                mUnk00 = mUnk04;
                mUnk04 = scene->mUnkA0[mUnk04 - 1].fn_803CD958(mUnk08 - 1);
                if (mUnk04 > 0) {
                    mUnk4C = GetPointPosition(mUnk04);
                } else {
                    mUnk4C = mOwner->GetPosition();
                }
                mUnk58 = mUnk4C - mOwner->GetPosition();
            }
        } else if (mUnk44 == 4) {
            atn::Vector3 difference = mTarget->GetPosition() - mOwner->GetPosition();
            if (fabsf(difference.y) > 30.0f) {
                difference.y = 0.0f;
            }
            if (difference.GetSquareLength() < mUnk28 * mUnk28) {
                fn_80127D8C(0, 0, 0);
            }
        } else if (mUnk44 == 5) {
            if ((mOwner->GetPosition() - mUnk30).GetSquareLength() < mUnk28 * mUnk28) {
                fn_80129144();
            }
        } else if (mUnk44 == 6) {
            if ((mOwner->GetPosition() - mTarget->GetPosition()).GetSquareLength() < mUnk28 * mUnk28) {
                fn_80129144();
            }
        }
        break;
    case 1: {
        float radius = mOwner->GetUnk5B0();
        if (mUnk58.GetSquareLength() < radius * 2.0f * radius * 2.0f ||
            (fabsf(mUnk58.y) < 10.0f &&
             mUnk58.GetSquareLengthXZ() < mOwner->GetUnk5B0() * 1.5f * mOwner->GetUnk5B0() * 1.5f)) {
            GameScene::HideWall wall;
            if (GameTask::instance_->fn_8036DAF4(&wall, mOwner, 0, mUnk0C)) {
                mOwner->fn_80153698(wall, 0);
                if (mUnk1C == 3) {
                    fn_80127D8C(1, 0, 0);
                } else {
                    if (mUnk1C == 1) {
                        mOwner->mUnk12A4_20 = 1;
                    } else {
                        mOwner->mUnk12A4_20 = 0;
                    }
                    mUnk4C = scene->mUnkAC[mUnk0C - 1].mPosition;
                    mUnk58 = mUnk1C == 1 ? wall.mDirection : -wall.mDirection;
                    mUnk40 = 2;
                }
            }
        }
        break;
    }
    case 2:
        mUnk90++;
        if ((mUnk58.GetSquareLength() < 2.0f && mUnk90 > 1) || mUnk90 > 90) {
            fn_80127D8C(1, 0, 0);
        }
        break;
    case 3:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28) {
            const gs::WarpPoint* point = scene->FindPoint(mUnk20);
            float angle = atn::NormalizeAngle(point->mRotationY - mOwner->mRotation.y);
            if (HasFlag(8) || fabsf(angle) < (float)M_PI / 15.0f) {
                fn_80127D8C(0, 0, 0);
            } else {
                mUnk4C = mOwner->GetPosition();
                atn::Vector3 offset(0.0f, 0.0f, 0.1f);
                offset.fn_80011410(atn::RotMatrixY(point->mRotationY));
                mUnk4C += offset;
                mUnk58 = mUnk4C - mOwner->GetPosition();
            }
        }
        break;
    case 4:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28 ||
            (fabsf(mUnk58.y) > 30.0f && mUnk58.GetSquareLengthXZ() < mUnk28 * mUnk28)) {
            fn_80127D8C(0, 0, 0);
        } else {
            mUnk4C = mTarget->GetPosition();
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        break;
    case 5:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28) {
            float angle = atn::NormalizeAngle(mUnk3C - mOwner->mRotation.y);
            if (HasFlag(8) || fabsf(angle) < (float)M_PI / 15.0f) {
                fn_80127D8C(0, 0, 0);
            } else {
                mUnk4C = mOwner->GetPosition();
                atn::Vector3 offset(0.0f, 0.0f, 0.1f);
                offset.fn_80011410(atn::RotMatrixY(mUnk3C));
                mUnk4C += offset;
                mUnk58 = mUnk4C - mOwner->GetPosition();
            }
        } else {
            mUnk4C = mUnk30;
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        break;
    case 6:
        mUnk58 = atn::constant::VEC3_ZERO;
        if ((mOwner->GetPosition() - mTarget->GetPosition()).GetSquareLength() >= mUnk28 * mUnk28 * 1.2f * 1.2f) {
            int no = scene->fn_803C1560(mTarget->GetPosition(), mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1);
            if (no != mUnk08) {
                fn_80128090();
            }
        }
        break;
    case 7:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28) {
            fn_80127D8C(0, 0, 0);
        } else {
            mUnk4C = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->fn_8014052C();
            offset.fn_80011410(atn::RotMatrixY(mUnk9C));
            mUnk4C += offset * 15.0f;
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        break;
    }
    mUnk70 = fn_80129670(mUnk00, mUnk04);
    if (!HasFlag(0x20)) {
        if ((mUnk64 - mOwner->GetPosition()).GetSquareLength() < mOwner->mUnk574.GetSquareLength() * 0.25f) {
            if (++mUnk98 > 30) {
                fn_80128090();
            }
        } else {
            mUnk98 = 0;
        }
    }
    mUnk64 = mOwner->GetPosition();
}

float CharaPointMove::fn_801279E8() const {
    switch (mUnk40) {
    case 0:
        if (mUnk44 == 4) {
            return (mTarget->GetPosition() - mOwner->GetPosition()).fn_8000D3A4();
        } else if (mUnk44 == 5) {
            return (mUnk30 - mOwner->GetPosition()).fn_8000D3A4();
        } else if (mUnk44 == 7) {
            atn::Vector3 position = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->fn_8014052C();
            offset.fn_80011410(atn::RotMatrixY(mUnk9C));
            position += offset * 15.0f;
            return (position - mOwner->GetPosition()).fn_8000D3A4();
        }
        return (GetPointPosition(mUnk08) - mOwner->GetPosition()).fn_8000D3A4();
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        return mUnk58.fn_8000D3A4();
    case 6:
        return (mTarget->GetPosition() - mOwner->GetPosition()).fn_8000D3A4();
    }
    return -1.0f;
}

void CharaPointMove::fn_80127D8C(int a, int b, int c) {
    mUnk4C = mOwner->mPosition;
    mUnk58 = atn::constant::VEC3_ZERO;
    if (mOwner->IsUnkD()) {
        mOwner->fn_8016EB48(a, b, c);
    }
    mUnk2C = 1;
    if (!mOwner->mUnk12A4_80 && mUnk44 == 1) {
        int no = mUnk0C;
        if (no > 0) {
            GameScene* scene = GetCurrentScene();
            if (scene != 0 && scene->mUnkAC[no - 1].mUnk3C != 0) {
                scene->mUnkAC[no - 1].mUnk3C = 0;
            }
        }
    }
}

bool CharaPointMove::fn_80127EF4() {
    bool isStopped = !HasFlag(1);
    if (isStopped) {
        fn_80127D8C(0, 0, 0);
        return true;
    }
    return false;
}

void CharaPointMove::fn_80128090() {
    switch (mUnk44) {
    case 0:
        fn_80128508(mUnk08, mOwner->GetPosition(), mUnk48);
        break;
    case 1:
        fn_801286F0(mUnk0C, mOwner->GetPosition(), mUnk48);
        break;
    case 2:
        return;
    case 3:
        fn_80128818(mUnk20, mOwner->GetPosition(), mUnk48);
        break;
    case 4:
        fn_80128930(mTarget, mOwner->GetPosition(), mUnk48);
        break;
    case 5:
        fn_80128A30(mUnk30, mOwner->GetPosition(), mUnk3C, mUnk48);
        break;
    case 6:
        fn_80128B20(mTarget, mOwner->GetPosition(), mUnk28, mUnk48);
        break;
    case 7:
        fn_80128C08(mTarget, mOwner->GetPosition(), mUnk9C, mUnk48);
        break;
    }
    fn_801255C8();
}

void CharaPointMove::fn_80128508(int no, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0 && no > 0) {
        fn_8012539C();
        int start = scene->fn_803C1560(position, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1);
        if (start > 0) {
            mUnk40 = 0;
            mUnk48 = flags;
            mUnk08 = no;
            mUnk00 = start;
            mUnk04 = scene->mUnkA0[start - 1].fn_803CD958(no - 1);
            gs::MovePoint* point = &scene->mUnk98[mUnk00 - 1];
            if (mUnk04 > 0) {
                if ((point->mPosition - position).GetSquareLength() >= point->mRadius * point->mRadius) {
                    const gs::MovePoint* next = &scene->mUnk98[mUnk04 - 1];
                    atn::Vector3 offset(0.0f, 10.0f, 0.0f);
                    atn::Vector3 from = position + offset;
                    atn::Vector3 to = next->mPosition + offset;
                    if (lbl_8087EE98->fn_8004ECC0(0, from, to, 0x80000000, 0, 0)) {
                        mUnk04 = mUnk00;
                    }
                }
            }
        }
    }
}

void CharaPointMove::fn_801286F0(int no, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0 && no > 0) {
        fn_8012539C();
        atn::Vector3 hidePosition;
        int unk;
        int isFound = AIManager::Instance()->fn_80019E88(&hidePosition, &unk, no, 0);
        if (isFound) {
            int point = scene->fn_803C1560(scene->mUnkAC[no - 1].mPosition, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1);
            fn_80128508(point, position, flags);
            scene->mUnkAC[no - 1].mUnk3C = 1;
            mUnk0C = no;
            mUnk10 = hidePosition;
            mUnk1C = unk;
        }
        mUnk40 = 1;
        mUnk48 = flags;
    }
}

void CharaPointMove::fn_80128818(int id, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0) {
        const gs::WarpPoint* point = scene->FindPoint(id);
        if (point != 0) {
            fn_8012539C();
            fn_80128508(scene->fn_803C1560(point->mPosition, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1), position,
                        flags);
            mUnk40 = 3;
            mUnk48 = flags;
            mUnk20 = id;
            mUnk28 = 3.0f;
        }
    }
}

void CharaPointMove::fn_80128930(CharaTask* target, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    fn_8012539C();
    fn_80128508(scene->fn_803C1560(target->mPosition, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1), position, flags);
    mUnk40 = 4;
    mUnk48 = flags;
    mTarget = target;
    float distance = 5.0f + (mOwner->GetUnk5B0() + target->GetUnk5B0());
    mUnk28 = 30.0f > distance ? 30.0f : distance;
}

void CharaPointMove::fn_80128A30(const atn::Vector3& target, const atn::Vector3& position, float rotationY, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0) {
        fn_8012539C();
        fn_80128508(scene->fn_803C1560(target, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1), position, flags);
        mUnk40 = 5;
        mUnk48 = flags;
        mUnk30 = target;
        mUnk3C = rotationY;
        mUnk28 = 3.0f;
    }
}

void CharaPointMove::fn_80128B20(CharaTask* target, const atn::Vector3& position, float distance, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    fn_8012539C();
    fn_80128508(scene->fn_803C1560(target->mPosition, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1), position, flags);
    mUnk40 = 6;
    mUnk48 = flags;
    mTarget = target;
    mUnk28 = distance;
}

void CharaPointMove::fn_80128C08(CharaTask* target, const atn::Vector3& position, float a, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    fn_8012539C();
    fn_80128508(scene->fn_803C1560(target->mPosition, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1), position, flags);
    mUnk40 = 7;
    mUnk48 = flags;
    mTarget = target;
    mUnk28 = 30.0f;
    mUnk9C = a;
}

bool CharaPointMove::fn_80128CF8() const {
    if (Config::instance_->mUnk060 == 0) {
        return false;
    }
    if (HasFlag(2) || HasFlag(4)) {
        return false;
    }
    GameScene* scene = GetCurrentScene();
    atn::Vector3 offset(0.0f, mOwner->GetUnk5B0(), 0.0f);
    atn::Vector3 from = mOwner->GetPosition() + offset;
    atn::Vector3 to;
    switch (mUnk44) {
    case 1:
        to = mUnk10 + offset;
        break;
    case 3:
        to = scene->FindPoint(mUnk20)->mPosition + offset;
        break;
    case 4:
    case 7:
        if (mUnk04 <= 0) {
            return true;
        }
        return false;
    case 5:
        to = mUnk30 + offset;
        break;
    default:
        return false;
    }
    atn::Vector3 direction = to - from;
    if (direction.GetSquareLength() < 0.0001f) {
        return true;
    }
    direction.fn_800F7FF0();
    atn::Vector3 side = direction.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
    if (fabsf(side.GetSquareLength()) < FLT_EPSILON) {
        side = direction.CrossProduct(atn::Vector3(0.0f, 0.0f, -1.0f));
        if (fabsf(side.GetSquareLength()) < FLT_EPSILON) {
            return true;
        }
    }
    side.fn_800F7FF0();
    side *= mOwner->GetUnk5B0();
    if (lbl_8087EE98->fn_8004ECC0(0, from + side, to + side, 0x80000000, 0, 0) ||
        lbl_8087EE98->fn_8004ECC0(0, from - side, to - side, 0x80000000, 0, 0)) {
        return false;
    }
    return true;
}

void CharaPointMove::fn_80129144() {
    GameScene* scene = GetCurrentScene();
    switch (mUnk44) {
    case 1:
        mUnk00 = mUnk08;
        mUnk4C = mUnk10;
        mUnk58 = mUnk4C - mOwner->GetPosition();
        break;
    case 3:
        mUnk00 = mUnk08;
        mUnk4C = scene->FindPoint(mUnk20)->mPosition;
        mUnk58 = mUnk4C - mOwner->GetPosition();
        break;
    case 4:
    case 6:
    case 7:
        if (mOwner->GetAIData()->mUnkB4 > 0 && mTarget->GetAIData()->mUnkB4 > 0 &&
            mOwner->GetAIData()->mUnkB4 != mTarget->GetAIData()->mUnkB4) {
            fn_80127D8C(0, 0, 0);
        } else {
            mUnk00 = mUnk08;
            mUnk4C = mTarget->GetPosition();
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        if (mUnk44 == 6) {
            mUnk48 |= 0x20;
        }
        break;
    case 5:
        mUnk00 = mUnk08;
        mUnk4C = mUnk30;
        mUnk58 = mUnk4C - mOwner->GetPosition();
        break;
    default:
        fn_80127D8C(0, 0, 0);
        break;
    }
    mUnk40 = mUnk44;
    mUnk94 = 0;
}

CharaPointMove::Section CharaPointMove::fn_80129670(int start, int end) {
    GameScene* scene = GetCurrentScene();
    Section section;
    if (start > 0 && end > 0 && start != end) {
        section.mPosition = scene->mUnk98[start - 1].mPosition;
        section.mDirection = scene->mUnk98[end - 1].mPosition - section.mPosition;
        section.mStartRadius = scene->mUnk98[start - 1].mRadius;
        section.mEndRadius = scene->mUnk98[end - 1].mRadius;
    } else if (end > 0) {
        section.mPosition = mOwner->GetPosition();
        section.mDirection = scene->mUnk98[end - 1].mPosition - section.mPosition;
        section.mStartRadius = scene->mUnk98[end - 1].mRadius;
        section.mEndRadius = scene->mUnk98[end - 1].mRadius;
    } else {
        section.mPosition = mUnk70.mPosition;
        section.mDirection = mUnk70.mDirection;
        section.mStartRadius = mUnk70.mStartRadius;
        section.mEndRadius = mUnk70.mEndRadius;
    }
    return section;
}
