#include "TeamAI.h"

#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "AIManager.h"
#include "BattleCharaTask.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "GameTask.h"
#include "PlayerManager.h"
#include "TeamAIManager.h"
#include "atn/ErrorMessage.h"
#include "db/CharaParam.h"
#include "std/map.h"

extern "C" {
void fn_80017EB0(AIManager* manager, CharaTask* chara, int gimmickId, int no);  // aims at a gimmick
}

namespace {

// Operators of a FlagCommand, the same numbers as in GameEventScript. The names are descriptive.
enum {
    OPERATOR_SET = 0,
    OPERATOR_ADD = 1,
    OPERATOR_SUBTRACT = 2,
    OPERATOR_MULTIPLY = 3,
    OPERATOR_DIVIDE = 4,
    OPERATOR_EQUAL = 5,
    OPERATOR_NOT_EQUAL = 6,
    OPERATOR_LESS = 7,
    OPERATOR_LESS_EQUAL = 8,
    OPERATOR_GREATER = 9,
    OPERATOR_GREATER_EQUAL = 10,
    OPERATOR_AND = 11,
    OPERATOR_OR = 12
};

// How the points of a group are given to the members.
enum {
    SELECT_ORDER = 0,    // in the order of the lists
    SELECT_RANDOM = 1,
    SELECT_NEAREST = 2,
    SELECT_SIDE = 3,     // sorted on a line across the way
    SELECT_FORWARD = 4   // sorted on a line along the way
};

}  // namespace

// Is the character there, and is it no enemy that cannot move. Always inlined, the names are descriptive.
static inline bool CanMove(const CharaTask* chara) {
    bool canMove = true;
    if (chara->mType == 2 && chara->IsUnkI()) {
        canMove = false;
    }
    return canMove;
}
static inline bool IsPresent(const CharaTask* chara) {
    bool present = false;
    if (!chara->IsFreezeTask() && CanMove(chara)) {
        present = true;
    }
    return present;
}
static inline bool IsAbsent(const CharaTask* chara) {
    return chara->IsFreezeTask() || (chara->mType == 2 && chara->IsUnkI());
}

inline CharaTask* TeamAI::GetMagician() const {
    for (int i = 0; i < mUnk24C; i++) {
        CharaTask* chara = mUnk250[i];
        if (chara->mParam->mUnk122 == 2) {
            return chara;
        }
    }
    return mUnk250[0];
}

// 0x805AE270
void TeamAI::fn_805AE270(int side, const gs::CharaTeam* team) {
    mSide = side;
    mUnk218 = team;
    if (team->mUnk08 == 0) {
        fn_805AE9BC(GetUnk218_08());
        fn_805AE9BC(0);
    } else {
        fn_805AE9BC(team->mUnk08);
    }
    mUnk243 = 0;
    mUnk244 = 0;
    mUnk378 = 1;
    mUnk350.push_back(0);
    mUnk378 = 1;
    memset(mUnk2D0, 0, sizeof(mUnk2D0));
    fn_805AE3C8();
}

// 0x805AE3C8
void TeamAI::fn_805AE3C8() {
    memset(mUnk250, 0, sizeof(mUnk250));
    mUnk24C = 0;
    if (TeamAIManager::instance_->fn_805B38A0(this)) {
        mUnk24C = fn_805AEC50(mUnk250, 0);
    }
    for (int i = 0; i < mUnk24C; i++) {
        mUnk250[i]->mAIData.mUnkD4 = this;
    }
}

// 0x805AE458
float TeamAI::fn_805AE458() {
    int maximum = 0;
    float hp = 0.0f;
    for (int i = 0; i < mUnk24C; i++) {
        hp += mUnk250[i]->mStatus.mHP;
        maximum += mUnk250[i]->mStatus.mUnkE8.mUnk84;
    }
    if (maximum == 0) {
        return 0.0f;
    }
    return 100.0f * hp / maximum;
}

// The same checks as in CharaTask::IsUnkD in another form. Always inlined, the names are descriptive.
static inline bool IsGone(const CharaTask* chara) {
    return chara->IsFreezeTask() || chara->IsDeletedTask();
}
static inline bool IsActive(const CharaTask* chara) {
    bool active = false;
    if (!IsGone(chara) && !chara->IsUnkI() && !chara->IsUnkC()) {
        active = true;
    }
    return active;
}

// 0x805AE5EC
float TeamAI::fn_805AE5EC() {
    int count = 0;
    if (mSide == 2) {
        for (int i = 0; i < mUnk24C; i++) {
            if (mUnk250[i]->IsUnkA()) {
                count++;
            }
        }
    } else {
        for (int i = 0; i < mUnk24C; i++) {
            const CharaTask* chara = mUnk250[i];
            if (chara->IsFreezeTask()) {
                continue;
            }
            if (IsActive(chara) || chara->mStatus.mUnk224 > 0) {
                count++;
            }
        }
    }
    if (mUnk24C == 0) {
        return 0.0f;
    }
    return 100.0f * count / mUnk24C;
}

// 0x805AE750
float TeamAI::fn_805AE750() {
    const CharaTask* leader = GetLeader();
    if (leader == 0) {
        return 0.0f;
    }
    return 100.0f * leader->mStatus.mHP / leader->mStatus.mUnkE8.mUnk84;
}

// 0x805AE7B8
int TeamAI::fn_805AE7B8() const {
    int count = 0;
    for (int i = 0; i < mUnk24C; i++) {
        const CharaTask* chara = mUnk250[i];
        if (chara->IsUnkD()) {
            count++;
        }
    }
    return count;
}

// 0x805AE868
void TeamAI::fn_805AE868(int value) {
    for (int i = 0; i < mUnk24C; i++) {
        CharaTask* chara = mUnk250[i];
        chara->mStatus.mHP = value * chara->mStatus.mUnkE8.mUnk84 / 100.0f;
        chara->mStatus.fn_801333E4();
        if (value <= 0 && BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_800FDE60(0, chara, -chara->fn_8014052C());
        }
    }
}

// 0x805AE9BC
void TeamAI::fn_805AE9BC(unsigned int value) {
    if (value <= 2) {
        mUnk23F = value;
        mUnk378 = 1;
    }
}

// 0x805AE9D4
void TeamAI::fn_805AE9D4(int value) {
    mUnk240 = value;
    mUnk378 = 1;
    for (int i = 0; i < mUnk24C; i++) {
        mUnk250[i]->mAIData.mUnkC0 = value;
    }
}

// 0x805AEA0C
void TeamAI::fn_805AEA0C(int value) {
    mUnk241 = value;
    mUnk378 = 1;
    for (int i = 0; i < mUnk24C; i++) {
        mUnk250[i]->mAIData.mUnkB4 = value;
    }
}

// 0x805AEA44
void TeamAI::fn_805AEA44(int value) {
    mUnk242 = value;
    for (int i = 0; i < mUnk24C; i++) {
        mUnk250[i]->mAIData.mUnkB8 = value;
    }
}

// 0x805AEA74
void TeamAI::fn_805AEA74(Command& command) {
    mCommands.push_front(command);
}

// 0x805AEAC4
void TeamAI::fn_805AEAC4() {
    mCommands.clear();
    mUnk23E = 0;
    for (int i = 0; i < mUnk24C; i++) {
        mUnk250[i]->fn_80171DB0();
    }
}

// 0x805AEB38
int TeamAI::fn_805AEB38(int wait) const {
    switch (wait) {
        case 0:
        case 1:
            for (int i = 0; i < mUnk24C; i++) {
                const CharaTask* chara = mUnk250[i];
                if ((chara->IsUnkD() || wait == 0) && chara->mPointMove.mUnk2C == 0) {
                    return 0;
                }
            }
            return 1;
        case 2:
            for (int i = 0; i < mUnk24C; i++) {
                if (mUnk250[i]->mPointMove.mUnk2C != 0) {
                    return 1;
                }
            }
            return 0;
    }
    return 1;
}

// 0x805AEC50
int TeamAI::fn_805AEC50(CharaTask** list, int count) const {
    if (count == -1) {
        return -1;
    }
    CharaTask** end = &list[count];
    for (int i = 0; i < 32; i++) {
        CharaTask* chara = mUnk218->mMembers[i];
        if (chara == 0) {
            continue;
        }
        if (count >= 32) {
            return -1;
        }
        bool found = false;
        for (int j = 0; j < count; j++) {
            if (list[j] == chara) {
                found = true;
                break;
            }
        }
        if (!found) {
            *end++ = chara;
            count++;
        }
    }
    if (mUnk04 != 0) {
        count = mUnk04->fn_805AEC50(list, count);
    }
    if (!TeamAIManager::instance_->fn_805B38A0(this) && mNext != 0) {
        count = mNext->fn_805AEC50(list, count);
    }
    return count;
}

// 0x805AED78
void TeamAI::fn_805AED78(MoveCommand& command) {
    if (!(mUnk23E & 1)) {
        if (command.mSelect == SELECT_SIDE || command.mSelect == SELECT_FORWARD) {
            if (command.mPointType == 0) {
                MoveToPoints(command.mPointType, command.mMovePoints, command.mFlags, command.mSelect);
            } else if (command.mPointType == 1) {
                MoveToPoints(command.mPointType, command.mHidePoints, command.mFlags, command.mSelect);
            } else if (command.mPointType == 2) {
                MoveToPoints(command.mPointType, command.mWarpPoints, command.mFlags, command.mSelect);
            }
        } else {
            mUnk23C = 0;
            memset(mUnk21C, 0, sizeof(mUnk21C));
            for (int i = 0; i < mUnk24C; i++) {
                CharaTask* chara = mUnk250[i];
                if ((command.mFlags & 4) == 4 && chara == GetLeader()) {
                    continue;
                }
                if (IsAbsent(chara)) {
                    continue;
                }
                switch (command.mPointType) {
                    case 0:
                        chara->fn_8016F824(SelectPoint(i, command.mMovePoints->mPoints, SELECT_NEAREST), 0);
                        break;
                    case 1:
                        chara->fn_8016FDCC(SelectPoint(i, command.mHidePoints->mPoints, SELECT_NEAREST), 0);
                        break;
                    case 2:
                        chara->fn_8017039C(SelectPoint(i, command.mWarpPoints->mPoints, SELECT_NEAREST), 0);
                        break;
                    default:
                        return;
                }
                if (command.mWait == 2 && mUnk23C != 0) {
                    break;
                }
            }
        }
        mUnk23E |= 1;
    } else if (fn_805AEB38(command.mWait)) {
        mUnk23E = 0;
    }
}

// 0x805AEFA0, 0x805AF1C8, 0x805AF3F0: the id of a point for the member with this index, -1 if there is none
template <typename T>
int TeamAI::SelectPoint(int index, T* const* points, int select) {
    int count = 0;
    while (count < 32 && points[count] != 0) {
        count++;
    }
    switch (select) {
        case SELECT_ORDER:
            return points[index % count]->mId;
        case SELECT_RANDOM: {
            int start = count * (rand() / 32767.0f);
            for (int i = 0; i < count; i++) {
                int no = (start + i) % count;
                if (mUnk21C[no] <= mUnk23C / count) {
                    mUnk21C[no]++;
                    mUnk23C++;
                    return points[no]->mId;
                }
            }
            break;
        }
        case SELECT_NEAREST: {
            float nearest = FLT_MAX;
            int no = -1;
            for (int i = 0; i < count; i++) {
                if (mUnk21C[i] <= mUnk23C / count) {
                    const T* point = points[i];
                    float length = (point->mPosition - mUnk250[index]->mPosition).GetSquareLength();
                    if (length < nearest) {
                        no = i;
                        nearest = length;
                    }
                }
            }
            mUnk21C[no]++;
            mUnk23C++;
            return points[no]->mId;
        }
        default:
            return -1;
    }
    return -1;
}

// 0x805AF618, 0x805B01C4, 0x805B0D70: the members and the points are sorted on the same line
template <typename T>
void TeamAI::MoveToPoints(int pointType, const gs::PointGroup<T>* group, unsigned int flags, int select) {
    atn::Vector3 start;
    atn::Vector3 end;
    atn::Vector3 center(0.0f, 0.0f, 0.0f);
    int count = 0;
    for (unsigned int i = 0; i < mUnk24C; i++) {
        const CharaTask* chara = mUnk250[i];
        if ((flags & 4) == 4 && chara == GetLeader()) {
            continue;
        }
        if (IsPresent(chara)) {
            center += chara->mPosition;
            count++;
        }
    }
    if (count > 0) {
        float scale = 1.0f / count;
        center *= scale;
    }
    atn::Vector3 goal(0.0f, 0.0f, 0.0f);
    int pointCount = 0;
    while (group->mPoints[pointCount] != 0) {
        goal += group->mPoints[pointCount]->mPosition;
        pointCount++;
    }
    if (pointCount > 0) {
        float scale = 1.0f / pointCount;
        goal *= scale;
    }

    atn::Vector3 direction = goal - center;
    atn::Vector3 line;
    if (select == SELECT_SIDE) {
        atn::Vector3 side = direction.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
        end = (goal + center) / 2.0f - side;
        start = (goal + center) / 2.0f + side;
        line = side * 2.0f;
    } else if (select == SELECT_FORWARD) {
        end = goal;
        start = center;
        line = goal - center;
    }

    std::map<float, CharaTask*> charas;
    std::map<float, int> points;
    for (unsigned int i = 0; i < mUnk24C; i++) {
        CharaTask* chara = mUnk250[i];
        if ((flags & 4) == 4 && chara == GetLeader()) {
            continue;
        }
        if (IsAbsent(chara)) {
            continue;
        }
        float length = line.GetSquareLength();
        float key = -line.fn_801A03E8(end - chara->mPosition) / length;
        if (charas.find(key) != charas.end()) {
            key += 0.001f * (rand() % 1001 / 1000.0f);
        }
        charas.insert(std::map<float, CharaTask*>::value_type(key, chara));
    }
    for (int i = 0; i < pointCount; i++) {
        float length = line.GetSquareLength();
        float key = -line.fn_801A03E8(end - group->mPoints[i]->mPosition) / length;
        if (points.find(key) != points.end()) {
            key += 0.001f * (rand() % 1001 / 1000.0f);
        }
        points.insert(std::map<float, int>::value_type(key, group->mPoints[i]->mId));
    }

    unsigned int number = points.size();
    unsigned int charaCount = charas.size();
    if (charaCount < number) {
        number = charaCount;
    }
    std::map<float, CharaTask*>::const_iterator chara = charas.begin();
    std::map<float, int>::const_iterator point = points.begin();
    for (unsigned int i = 0; i < number; i++) {
        if (pointType == 0) {
            chara->second->fn_8016F824(point->second, 0);
        } else if (pointType == 1) {
            chara->second->fn_8016FDCC(point->second, 0);
        } else if (pointType == 2) {
            chara->second->fn_8017039C(point->second, 0);
        }
        ++chara;
        ++point;
    }
}

// 0x805B191C
void TeamAI::fn_805B191C(MoveCommand& command) {
    if (!(mUnk23E & 1)) {
        if (command.mSelect == SELECT_SIDE || command.mSelect == SELECT_FORWARD) {
            MoveToPoints(command.mPointType, command.mHidePoints, command.mFlags, command.mSelect);
        } else {
            mUnk23C = 0;
            memset(mUnk21C, 0, sizeof(mUnk21C));
            for (int i = 0; i < mUnk24C; i++) {
                CharaTask* chara = mUnk250[i];
                if ((command.mFlags & 4) == 4 && chara == GetLeader()) {
                    continue;
                }
                if (IsAbsent(chara)) {
                    continue;
                }
                switch (command.mPointType) {
                    case 1:
                        chara->fn_8016FDCC(SelectPoint(i, command.mHidePoints->mPoints, SELECT_NEAREST), 0);
                        break;
                    default:
                        return;
                }
                if (command.mWait == 2 && mUnk23C != 0) {
                    break;
                }
            }
        }
        mUnk23E |= 1;
    } else if (fn_805AEB38(command.mWait)) {
        mUnk23E = 0;
    }
}

// 0x805B1AA0
void TeamAI::fn_805B1AA0(FlagCommand& command) {
    int result;
    switch (command.mFlagType) {
        case 0:
            result = GameTask::instance_->GetLocalFlag(command.mIndex);
            break;
        case 1:
            result = GameTask::instance_->GetGlobalFlag(command.mIndex);
            break;
        default:
            return;
    }
    int value;
    switch (command.mValueType) {
        case 0:
            value = command.mValue;
            break;
        case 1:
            value = GameTask::instance_->GetLocalFlag(command.mValue);
            break;
        case 2:
            value = GameTask::instance_->GetGlobalFlag(command.mValue);
            break;
        case 3:
            value = rand();
        default:
            return;
    }
    switch (command.mOperator) {
        case OPERATOR_SET:
            result = value;
            break;
        case OPERATOR_ADD:
            result += value;
            break;
        case OPERATOR_SUBTRACT:
            result -= value;
            break;
        case OPERATOR_MULTIPLY:
            result *= value;
            break;
        case OPERATOR_DIVIDE:
            result /= value;
            break;
        case OPERATOR_EQUAL:
            result = result == value;
            break;
        case OPERATOR_NOT_EQUAL:
            result = result != value;
            break;
        case OPERATOR_LESS:
            result = result < value;
            break;
        case OPERATOR_LESS_EQUAL:
            result = result <= value;
            break;
        case OPERATOR_GREATER:
            result = result > value;
            break;
        case OPERATOR_GREATER_EQUAL:
            result = result >= value;
            break;
        case OPERATOR_AND:
            result &= value;
            break;
        case OPERATOR_OR:
            result |= value;
            break;
        default:
            return;
    }
    switch (command.mFlagType) {
        case 0:
            GameTask::instance_->SetLocalFlag(command.mIndex, result);
            break;
        case 1:
            GameTask::instance_->SetGlobalFlag(command.mIndex, result, 0);
            break;
    }
}

// 0x805B1C88
void TeamAI::fn_805B1C88(AimGimmickCommand& command) {
    switch (command.mType) {
        case 0:
        case 1:
            for (int i = 0; i < mUnk24C; i++) {
                CharaTask* chara = mUnk250[i];
                if (chara->IsUnkD() || command.mType == 0) {
                    fn_80017EB0(lbl_8087EE68, chara, command.mGimmickId, command.mNo);
                }
            }
            break;
        case 2: {
            CharaTask* chara = GetMagician();
            if (chara != 0) {
                fn_80017EB0(lbl_8087EE68, chara, command.mGimmickId, command.mNo);
            } else if (atn::ErrorMessage::instance_ != 0) {
                char text[0x100];
                sprintf(text, "[TeamAI] Error: ExecuteAimGimmick chara not found [gm%03d_%03d_%04d]",
                        command.mGimmickId / 1000, command.mGimmickId % 1000, command.mNo);
                atn::ErrorMessage::instance_->AddError(text);
            }
            break;
        }
    }
}

// 0x805B1E60
void TeamAI::fn_805B1E60(AimCharaCommand& command) {
    switch (command.mType) {
        case 0:
        case 1:
            for (int i = 0; i < mUnk24C; i++) {
                CharaTask* chara = mUnk250[i];
                if (chara->IsUnkD() || command.mType == 0) {
                    BattleTask::instance_->fn_80102A40(chara, command.mTarget, 100000, -1);
                }
            }
            break;
        case 2: {
            const CharaTask* target = command.mTarget;
            CharaTask* nearestChara = mUnk250[0];
            float nearest = FLT_MAX;
            for (int i = 0; i < mUnk24C; i++) {
                CharaTask* chara = mUnk250[i];
                float length = (target->mPosition - chara->mPosition).GetSquareLength();
                if (length < nearest) {
                    nearestChara = chara;
                    nearest = length;
                }
            }
            BattleTask::instance_->fn_80102A40(nearestChara, command.mTarget, 100000, -1);
            break;
        }
    }
}

// 0x805B202C
void TeamAI::fn_805B202C(InfoCommand& command) {
    int value;
    switch (command.mType) {
        case 0:
            value = command.mValue;
            break;
        case 1:
            value = GameTask::instance_->GetLocalFlag(command.mValue);
            break;
        case 2:
            value = GameTask::instance_->GetGlobalFlag(command.mValue);
            break;
        case 3:
            value = rand();
        default:
            return;
    }
    switch (command.mInfo) {
        case 0:
            fn_805AE868(value);
            break;
        case 3:
            fn_805AE9BC(value);
            break;
        case 4:
            fn_805AE9D4(value);
            break;
        case 5:
            fn_805AEA0C(value);
            break;
    }
}

// 0x805B2290
void TeamAI::fn_805B2290(InfoCommand& command) {
    int value;
    switch (command.mInfo) {
        case 0:
            value = fn_805AE458();
            break;
        case 1:
            value = fn_805AE5EC();
            break;
        case 2:
            value = fn_805AE750();
            break;
        case 3:
            value = mUnk23F;
            break;
        case 4:
            value = mUnk240;
            break;
        case 5:
            value = mUnk241;
            break;
        default:
            return;
    }
    switch (command.mType) {
        case 0:
            GameTask::instance_->SetLocalFlag(command.mValue, value);
            break;
        case 1:
            GameTask::instance_->SetGlobalFlag(command.mValue, value, 0);
            break;
    }
}

// 0x805B2564
void TeamAI::fn_805B2564() {
    for (Command* command = mCommands.GetNext(); command != 0; command = mCommands.GetNext()) {
        switch (command->mType) {
            case COMMAND_MOVE:
                fn_805AED78(command->mData.mMove);
                break;
            case COMMAND_HIDE:
                fn_805B191C(command->mData.mMove);
                break;
            case COMMAND_FLAG:
                fn_805B1AA0(command->mData.mFlag);
                break;
            case COMMAND_AIM_GIMMICK:
                fn_805B1C88(command->mData.mAimGimmick);
                break;
            case COMMAND_AIM_CHARA:
                fn_805B1E60(command->mData.mAimChara);
                break;
            case COMMAND_SET_INFO:
                fn_805B202C(command->mData.mInfo);
                break;
            case COMMAND_GET_INFO:
                fn_805B2290(command->mData.mInfo);
                break;
        }
        if (mUnk23E & 1) {
            break;
        }
        mCommands.pop_back();
    }
    if (fn_805AE7B8() > 0) {
        fn_805B27A4();
    }
}

// 0x805B27A4
void TeamAI::fn_805B27A4() {
    if (mUnk378 == 0) {
        return;
    }
    mUnk378 = 0;
    const BattleTask::HateStruct* hates = BattleTask::instance_->mHate;
    if (hates == 0) {
        return;
    }
    float rates[BattleTask::CHARA_MAX];
    int others[BattleTask::CHARA_MAX];  // is it a character of another team
    for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
        rates[i] = 1.0f;
        others[i] = 0;
    }
    const atn::SimpleArray<TeamAI>& teams = TeamAIManager::instance_->GetTeams();
    for (int i = 0; i < (int)teams.size(); i++) {
        const TeamAI& team = teams[i];
        if (GetSide() != team.GetSide() && team.fn_805AE7B8() > 0) {
            CharaTask* const* member = team.mUnk250;
            for (int j = 0; j < team.mUnk24C; j++, member++) {
                int index = BattleTask::instance_->GetCharaIndex(*member);
                if (index >= 0) {
                    others[index] = 1;
                }
            }
        }
    }

    const unsigned char* state = mUnk350.GetNext();
    if (*state == 0) {
        switch (mUnk243) {
            case 0:
                mUnk245 = 2;
                break;
            case 1:
                mUnk245 = 1;
                break;
            case 2:
                mUnk245 = 4;
                break;
        }
        switch (mUnk244) {
            case 1: {
                float minimum = 1e16f;
                int no = -1;
                for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                    if (others[i] != 0) {
                        const CharaTask* chara = hates[i].mChara;
                        if (chara->mStatus.mHP < minimum) {
                            minimum = chara->mStatus.mHP;
                            no = i;
                        }
                    }
                }
                if (no >= 0) {
                    for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                        if (others[i] != 0) {
                            if (i == no) {
                                rates[i] = 2.0f;
                            } else {
                                rates[i] = 0.5f;
                            }
                        }
                    }
                }
                break;
            }
            case 2: {
                float maximum = 0.0f;
                int no = -1;
                for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                    if (others[i] != 0) {
                        const CharaTask* chara = hates[i].mChara;
                        if (chara->mStatus.mHP > maximum) {
                            maximum = chara->mStatus.mHP;
                            no = i;
                        }
                    }
                }
                if (no >= 0) {
                    for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                        if (others[i] != 0) {
                            if (i == no) {
                                rates[i] = 2.0f;
                            } else {
                                rates[i] = 0.5f;
                            }
                        }
                    }
                }
                break;
            }
            case 3:
                for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                    if (others[i] != 0) {
                        const CharaTask* chara = hates[i].mChara;
                        rates[i] = 0.5f;
                        for (int j = 0; j < (int)teams.size(); j++) {
                            if (chara == teams[j].GetLeader()) {
                                rates[i] = 2.0f;
                                break;
                            }
                        }
                    }
                }
                break;
            case 4:
                for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                    if (others[i] != 0) {
                        if (hates[i].mChara->fn_8014FCC4()) {
                            rates[i] = 2.0f;
                        } else {
                            rates[i] = 0.5f;
                        }
                    }
                }
                break;
            case 5:
                for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                    if (others[i] != 0) {
                        if (hates[i].mChara->fn_8014FCE8()) {
                            rates[i] = 2.0f;
                        } else {
                            rates[i] = 0.5f;
                        }
                    }
                }
                break;
            case 6:
                for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
                    if (others[i] != 0) {
                        if (hates[i].mChara->fn_8014FD0C()) {
                            rates[i] = 2.0f;
                        } else {
                            rates[i] = 0.5f;
                        }
                    }
                }
                break;
        }
    } else if (*state == 1) {
        int index = BattleTask::instance_->GetCharaIndex(PlayerManager::instance_->GetHead());
        if (index >= 0) {
            rates[index] = 0.0f;
        }
    }
    for (int i = 0; i < mUnk24C; i++) {
        BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(mUnk250[i]);
        if (hate != 0) {
            for (int j = 0; j < BattleTask::CHARA_MAX; j++) {
                if (others[j] != 0) {
                    hate->mUnk128[j] = rates[j];
                }
            }
        }
    }
}
