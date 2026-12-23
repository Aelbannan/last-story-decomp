#include "CharaStatus.h"

#include "BattleTask.h"
#include "CharaTask.h"
#include "Config.h"
#include "GameTask.h"
#include "db/CharaParam.h"

#include <macros.h>

#include <math.h>
#include <stdlib.h>

// 0x8012D628
void CharaStatus::fn_8012D628(ParamCommon* param, const ParamCommon* add) {
    if (add == 0) {
        return;
    }
    param->mUnk00 += add->mUnk00;
    param->mUnk04 += add->mUnk04;
    param->mUnk08 += add->mUnk08;
    param->mUnk0C += add->mUnk0C;
    param->mUnk10 *= add->mUnk10;
    param->mUnk14 *= add->mUnk14;
    param->mUnk28 += add->mUnk28;
    param->mUnk2C += add->mUnk2C;
    param->mUnk20 += add->mUnk20;
    param->mUnk24 += add->mUnk24;
    param->mUnk18 += add->mUnk18;
    param->mUnk1C += add->mUnk1C;
    param->mUnk30 += add->mUnk30;
    param->mUnk34 += add->mUnk34;
}

// 0x8012D714
void CharaStatus::fn_8012D714(ParamCommon* param, const ParamCommon* a, const ParamCommon* b) {
    if (a == 0) {
        return;
    }
    if (b == 0) {
        return;
    }
    param->mUnk00 += (a->mUnk00 + b->mUnk00) / 2.0f;
    param->mUnk04 += (a->mUnk04 + b->mUnk04) / 2.0f;
    param->mUnk08 += (a->mUnk08 + b->mUnk08) / 2.0f;
    param->mUnk0C += (a->mUnk0C + b->mUnk0C) / 2.0f;
    param->mUnk10 *= (a->mUnk10 + b->mUnk10) / 2.0f;
    param->mUnk14 *= (a->mUnk14 + b->mUnk14) / 2.0f;
    param->mUnk28 += (a->mUnk28 + b->mUnk28) / 2.0f;
    param->mUnk2C += (a->mUnk2C + b->mUnk2C) / 2.0f;
    param->mUnk20 += (a->mUnk20 + b->mUnk20) / 2;
    param->mUnk24 += (a->mUnk24 + b->mUnk24) / 2;
    param->mUnk18 += (a->mUnk18 + b->mUnk18) / 2.0f;
    param->mUnk1C += (a->mUnk1C + b->mUnk1C) / 2.0f;
    param->mUnk30 += (a->mUnk30 + b->mUnk30) / 2;
    param->mUnk34 += (a->mUnk34 + b->mUnk34) / 2;
}

// 0x8012DB04
float CharaStatus::fn_8012DB04() const {
    int stage = mUnk430;
    if (fn_8013A16C(0x8)) {
        stage += 3;
    } else if (fn_8013A16C(0x200)) {
        stage += 2;
    }
    if (fn_8013A16C(0x800000)) {
        stage += 4;
    }
    float speed = 1.0f - 0.1f * stage;
    if ((mUnk18 & 0x8) == 0 && (mUnk18 & 0x800000) == 0) {
        if (fn_8013A16C(0x800) && mUnk434 < 180.0f) {
            speed = MIN(MAX(speed - 0.6f * (180.0f - mUnk434) / 180.0f, 0.05f), 1.0f);
        }
        if (fn_8013A16C(0x800) && mOwner != 0) {
            CharaTask* target = mOwner->mAIData.mTarget;
            if (target != 0 && target->mStatus.fn_80134134(0x44) != 0) {
                int rate = target->mStatus.fn_80134168(0x44, -1);
                speed = MIN(MAX(speed - 0.1f * rate / 100.0f, 0.05f), 1.0f);
            }
        }
    }
    if (fn_8013A16C(0x1000000)) {
        speed = 0.05f;
    }
    return speed;
}

// 0x8012E534
bool CharaStatus::fn_8012E534() const {
    return (mUnk0C >> 12) & 1;
}

// 0x8012F034
void CharaStatus::AddTension(float rate) {
    static const float sRates[5] = {0.6f, 0.8f, 1.0f, 1.2f, 1.4f};
    if (mOwner->fn_8016E484()) {
        if (fn_80219344(mOwner, 5) == 0) {
            return;
        }
    } else if (mUnk2CC[3].mUnk00 <= 0) {
        return;
    }
    float before = mUnk228;
    rate *= mUnk2FC;
    rate *= 1.0f + fn_80134168(0x35, -1) / 100.0f;
    if (mOwner != 0 && mOwner->mCharaId == 1) {
        rate *= sRates[MIN(4, mUnk1A8.mUnk54[0])];
    }
    mUnk228 += rate;
    if (before < 1.0f && mUnk228 >= 1.0f) {
        mOwner->fn_8017AC2C();
    }
}

// 0x8012F3D8
int CharaStatus::fn_8012F3D8() const {
    if (mOwner == 0 || !mOwner->mUnk12A4_10) {
        return 0;
    }
    if (mUnk42C < 0.0f) {
        return 0;
    }
    if (mUnk42C < 3.0f) {
        return 1;
    }
    if (mUnk42C < 5.0f) {
        return 2;
    }
    return 3;
}

// 0x8013310C
void CharaStatus::SetCondition(unsigned int condition, int a) {
    mUnk0C |= condition;
    if (a != 0) {
        mUnk10 |= condition;
    }
}

// 0x80133130
void CharaStatus::fn_80133130(unsigned int condition, int time, int a) {
    SetCondition(condition, a);
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            mUnk24C[i] = time;
        }
    }
}

// 0x801333A4
int CharaStatus::fn_801333A4(unsigned int condition) const {
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            return mUnk24C[i];
        }
    }
    return -1;
}

// 0x801333E4
void CharaStatus::fn_801333E4() {
    mHP = MIN(MAX(mHP, 0.0f), mUnkE8.mUnk84);
    mUnk08 = MIN(MAX(mUnk08, 0.0f), mUnkE8.mUnk88);
}

// 0x801334CC
int CharaStatus::GetNextLevelExp(int level) {
    if (level >= 99) {
        return 0;
    }
    return 50.0f * (float)pow((float)MIN(69, level), 2.0);
}

// 0x80133B30
void CharaStatus::fn_80133B30(int levelOffset) {
    bool lower = mUnk1C > levelOffset;
    mUnk1C = levelOffset;
    CalcNakedParam();
    CalcBaseParam();
    if (!lower) {
        mHP = MIN(mHP, mUnkE8.mUnk84);
    }
}

// 0x80133E24
void CharaStatus::fn_80133E24(int id, int a) {
    db::wp::SP* sp = mUnk304.begin();
    while (sp != mUnk304.end()) {
        if ((a < 0 || sp->mUnk08 == a) && (id < 0 || sp->mUnk00 == id)) {
            mUnk304.erase(sp);
        } else {
            sp++;
        }
    }
}

// 0x80133EE8
db::wp::SP* CharaStatus::fn_80133EE8(int id) {
    for (unsigned int i = 0; i < mUnk304.size(); i++) {
        db::wp::SP& sp = mUnk304[i];
        if (sp.mUnk00 == id) {
            return &sp;
        }
    }
    return 0;
}

// 0x80133F18
int CharaStatus::fn_80133F18(int id, int a) const {
    int sum = 0;
    for (unsigned int i = 0; i < mUnk304.size(); i++) {
        const db::wp::SP& sp = mUnk304[i];
        if ((id < 0 || sp.mUnk00 == id) && (a < 0 || sp.mUnk08 == a)) {
            sum += sp.mUnk04;
        }
    }
    return sum;
}

// 0x80133F6C
int CharaStatus::fn_80133F6C(int id, int a) const {
    int count = 0;
    for (unsigned int i = 0; i < mUnk304.size(); i++) {
        const db::wp::SP& sp = mUnk304[i];
        if ((id < 0 || sp.mUnk00 == id) && (a < 0 || sp.mUnk08 == a)) {
            count++;
        }
    }
    return count;
}

// Element of mUnk380 with this id and mUnk04 or null (inlined, the name is descriptive).
inline db::wp::BuffSP* CharaStatus::FindBuff(int id, unsigned int a) {
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id && buff.mUnk04 == a) {
            return &buff;
        }
    }
    return 0;
}

// 0x80133FBC
void CharaStatus::fn_80133FBC(const db::wp::BuffSP& buff, int merge) {
    if (merge != 0) {
        db::wp::BuffSP* found = FindBuff(buff.mUnk00->mUnk00, buff.mUnk04);
        if (found != 0) {
            found->mUnk0C = buff.mUnk0C;
            return;
        }
    }
    if (!mUnk380.full()) {
        mUnk380.push_back(buff);
    }
}

// 0x8013407C
void CharaStatus::fn_8013407C() {
    if (mOwner == 0) {
        return;
    }
    db::wp::BuffSP* buff = mUnk380.begin();
    while (buff != mUnk380.end()) {
        if (buff->mUnk08 == mOwner) {
            mUnk380.erase(buff);
        } else {
            buff++;
        }
    }
}

// 0x80134134
const db::wp::BuffSP* CharaStatus::fn_80134134(int id) const {
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        const db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id) {
            return &buff;
        }
    }
    return 0;
}

// 0x80134168
int CharaStatus::fn_80134168(int id, int a) const {
    int sum = 0;
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        const db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id && (a < 0 || buff.mUnk00->mUnk08 == a)) {
            sum += buff.mUnk00->mUnk04;
        }
    }
    return sum;
}

// 0x801341B8
int CharaStatus::fn_801341B8(int id, int a) const {
    int sum = 0;
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        const db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id && (a < 0 || buff.mUnk00->mUnk08 == a)) {
            sum += buff.mUnk00->mUnk10;
        }
    }
    return sum;
}

// 0x80134208
bool CharaStatus::fn_80134208() const {
    return mOwner->mParam->mUnk122 == 1 || mOwner->mParam->mUnk122 == 0;
}

// 0x80134234
bool CharaStatus::fn_80134234() const {
    return mOwner->mParam->mUnk11C == 2;
}

// 0x80134250
bool CharaStatus::fn_80134250() const {
    return mOwner->mParam->mUnk122 == 4;
}

// 0x80134270
bool CharaStatus::fn_80134270() const {
    return mOwner->mParam->mUnk122 == 2;
}

// 0x80134290
bool CharaStatus::fn_80134290() const {
    return mOwner->mParam->mUnk122 == 3;
}

// 0x801342B0
bool CharaStatus::fn_801342B0() const {
    return mOwner->mParam->mUnk122 == 3;
}

// 0x8013459C
void CharaStatus::fn_8013459C() {
    static const int sRates[6][2] = {{30, 0}, {50, 1}, {70, 2}, {80, 3}, {90, 4}, {100, 5}};
    if (Config::instance_->mPlayer.mLvBonusEnemyRandOfs == 0) {
        return;
    }
    bool enable = false;
    if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->mUnk5694 != 0) {
        enable = true;
    }
    if (enable) {
        int value = rand() % 100;
        for (int i = 0; i < 6; i++) {
            if (value < sRates[i][0]) {
                mUnk424 = sRates[i][1];
                break;
            }
        }
    } else {
        mUnk424 = 0;
    }
}

// 0x80134674
void CharaStatus::fn_80134674(int no) {
    if (no < 0 || no >= 128) {
        return;
    }
    int bit = 1 << (no % 32);
    if ((mUnk1A8.mUnk44[no / 32] & bit) != bit) {
        mUnk1A8.mUnk44[no / 32] |= bit;
    }
}

// 0x801346C8
bool CharaStatus::fn_801346C8(int no, int a) const {
    if (0 > no || no >= 128) {
        return false;
    }
    int bit = 1 << (no % 32);
    return (mUnk1A8.mUnk44[no / 32] & bit) == bit;
}

// 0x80134724
void CharaStatus::fn_80134724(int add) {
    mUnk430 = MIN(MAX(mUnk430 + add, 0), 4);
    mUnk434 = 0.0f;
    if (mUnk430 > 0) {
        mUnk438 = 150.0f;
    }
}

// 0x80134774
void CharaStatus::fn_80134774(int no, int on) {
    if (no < 0) {
        return;
    }
    if (no >= 4) {
        return;
    }
    if (on != 0) {
        mUnk230 |= 1 << no;
    } else {
        mUnk230 &= ~(1 << no);
    }
}

// 0x801347C8
bool CharaStatus::fn_801347C8(int no) const {
    if (0 <= no) {
        if (no < 4) {
            int bit = 1 << no;
            return (mUnk230 & bit) == bit;
        }
    }
    return false;
}
