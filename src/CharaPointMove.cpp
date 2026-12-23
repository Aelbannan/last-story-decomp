#include "CharaPointMove.h"

#include "AIManager.h"
#include "CharaTask.h"
#include "Event/Manager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "atn/ColliBase.h"


// Covers 0x80125320-0x80129144. The functions that are not written yet are left out.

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

CharaPointMove::CharaPointMove()
    : mUnk0C(0), mUnk2C(1), mUnkA0(0), mOwner(0) {
    mUnk70.Set(0.0f, 0.0f, 0.0f);
    mUnk7C.Set(0.0f, 0.0f, 1.0f);
    mUnk88 = 0.0f;
    mUnk8C = 0.0f;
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
    mUnk64 = lbl_807C7030;
    mUnk98 = 0;
    mUnk94 = 1;
    mUnk0C = 0;
    mUnk08 = 0;
    mUnk04 = 0;
    mUnk00 = 0;
    mUnk10 = lbl_807C7030;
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

void CharaPointMove::fn_80127D8C(int a, int b, int c) {
    mUnk4C = mOwner->mPosition;
    mUnk58 = lbl_807C7030;
    if (mOwner->IsUnkD()) {
        mOwner->fn_8016EB48(a, b, c);
    }
    mUnk2C = 1;
    if (!mOwner->mUnk12A4_80 && mUnk44 == 1 && mUnk0C > 0) {
        GameScene* scene = GetCurrentScene();
        if (scene != 0 && scene->mUnkAC[mUnk0C - 1].mUnk3C != 0) {
            scene->mUnkAC[mUnk0C - 1].mUnk3C = 0;
        }
    }
}

bool CharaPointMove::fn_80127EF4() {
    bool isKept = (mUnk48 & 1) != 1;
    if (isKept) {
        fn_80127D8C(0, 0, 0);
        return true;
    }
    return false;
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
            GameScene::Unk98* point = &scene->mUnk98[mUnk00 - 1];
            if (mUnk04 > 0) {
                if ((point->mPosition - position).GetSquareLength() >= point->mRadius * point->mRadius) {
                    atn::Vector3 offset(0.0f, 10.0f, 0.0f);
                    atn::Vector3 from = position + offset;
                    atn::Vector3 to = scene->mUnk98[mUnk04 - 1].mPosition + offset;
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
        if (AIManager::Instance()->fn_80019E88(&hidePosition, &unk, no, 0)) {
            fn_80128508(scene->fn_803C1560(scene->mUnkAC[no - 1].mPosition, mOwner->fn_80179D44(), 0, mUnkA0, -1.0f, 1),
                        position, flags);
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
        const GameScene::Point* point = scene->FindPoint(id);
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
    float distance = 5.0f + (mOwner->mUnk5B0 + target->mUnk5B0);
    mUnk28 = 30.0f > distance ? 30.0f : distance;
}

void CharaPointMove::fn_80128A30(const atn::Vector3& target, const atn::Vector3& position, int flags, float rotationY) {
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

void CharaPointMove::fn_80128B20(CharaTask* target, const atn::Vector3& position, int flags, float distance) {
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

void CharaPointMove::fn_80128C08(CharaTask* target, const atn::Vector3& position, int flags, float a) {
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
