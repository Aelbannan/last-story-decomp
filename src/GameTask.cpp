#include "GameTask.h"

#include <stdio.h>

#include "atn/ErrorMessage.h"

extern "C" {
void fn_800697D8(atn::ErrorMessage* message, const char* text);
int fn_8021CF08(int id, int no);
void fn_803AB96C(GameEventScript* script, int isGlobal, int index, int oldValue, int newValue);
}

GameTask::StageSelectData GameTask::stageSelectData_;
GameTask* GameTask::instance_;

// 0x8036823C
bool GameTask::fn_8036823C() const {
    if (mOption.mMapType == 1) {
        return true;
    }
    if (mOption.mMapType == 2 && mOption.mMapId == 0x44 && mOption.mMapSubId == 1) {
        return true;
    }
    return false;
}

// 0x80370174
int GameTask::GetGlobalFlag(int index) const {
    if ((unsigned int)index > GLOBAL_FLAG_LAST) {
        if (atn::ErrorMessage::instance_ != 0) {
            char text[0x100];
            sprintf(text, "GetGlobalFlag:Index Out Of Bounds! %d", index);
            fn_800697D8(atn::ErrorMessage::instance_, text);
        }
        return 0;
    }
    return mGlobalFlag[index];
}

// 0x80370A78
int GameTask::GetLocalFlag(int index) const {
    if ((unsigned int)index > LOCAL_FLAG_LAST) {
        if (atn::ErrorMessage::instance_ != 0) {
            char text[0x100];
            sprintf(text, "GetLocalFlag:Index Out Of Bounds! %d", index);
            fn_800697D8(atn::ErrorMessage::instance_, text);
        }
        return 0;
    }
    return mLocalFlag[index];
}

// 0x80370AE4
void GameTask::SetLocalFlag(int index, int value) {
    if ((unsigned int)index > LOCAL_FLAG_LAST) {
        if (atn::ErrorMessage::instance_ != 0) {
            char text[0x100];
            sprintf(text, "SetLocalFlag:Index Out Of Bounds! %d", index);
            fn_800697D8(atn::ErrorMessage::instance_, text);
        }
    } else {
        int oldValue = mLocalFlag[index];
        mLocalFlag[index] = value;
        if (mUnk10D8 != 0 && mUnk10D8->mEventScript != 0) {
            fn_803AB96C(mUnk10D8->mEventScript, 0, index, oldValue, value);
        }
    }
}

// 0x8036DAA8
bool GameTask::fn_8036DAA8(int value) {
    if (mUnk56D8 != 0 || mUnk56D4 != 0 || mUnkD18.mUnk000 != 0) {
        return false;
    }
    if (mUnk54E4 != 0) {
        return false;
    }
    mUnk56D8 = value;
    return true;
}

// 0x8037177C
void GameTask::fn_8037177C() {
    mUnk5768 = 0;
    mUnk5774 = 0;
    mUnk5770 = 0;
}

// 0x80373148
MapTask* GameTask::GetCurrentMap() {
    return mUnk10D8 != 0 ? mUnk10D8->GetMap() : 0;
}

// 0x80373164
void GameTask::fn_80373164(CharaTask* chara, const atn::Vector3& position, int arg2) {
    if (mUnk56D4 != 0 && mUnk56D4 == chara) {
        if (arg2 != 0) {
            mUnkD18.mUnk358 = (int)mUnkD18.mUnk3B0 - 30;
        }
    } else if (mUnk5594 != 0 && mUnkD18.mUnk004 == 0 && mUnkD18.mUnk210 == chara) {
        mUnkD18.mUnk2FC = position;
        mUnk5614 = mUnk5598;
    }
}

// 0x803750E4
void GameTask::fn_803750E4(int index) {
    if (GetGlobalFlag(index) == 0) {
        SetGlobalFlag(index, 1, 0);
    }
}

// 0x80375184
bool GameTask::fn_80375184() const {
    return mUnk5638 == 0;
}

// 0x80375254
int GameTask::fn_80375254() const {
    int result = fn_8021CF08(mUnk5644, mUnk5640);
    if (result == 0) {
        result = fn_8021CF08(0, mUnk5640);
    }
    return result;
}

// 0x80376194
void GameTask::fn_80376194(int value) {
    mGlobalFlag[4] = !value;
}

// 0x803761AC
bool GameTask::fn_803761AC() const {
    return GetGlobalFlag(6) == 0;
}

// 0x803761BC
bool GameTask::fn_803761BC() const {
    return GetGlobalFlag(5) == 0;
}

// 0x803761CC
bool GameTask::fn_803761CC() const {
    return GetGlobalFlag(11) == 0;
}

// 0x803761DC
int GameTask::fn_803761DC() const {
    return GetGlobalFlag(2);
}

// 0x803761E4
void GameTask::fn_803761E4(int value) {
    mGlobalFlag[13] = value;
}

// 0x803761EC
int GameTask::fn_803761EC() const {
    return GetGlobalFlag(14);
}

// 0x803761F4
void GameTask::fn_803761F4(int value) {
    mGlobalFlag[14] = value;
}

// 0x803761FC
bool GameTask::fn_803761FC() const {
    return GetGlobalFlag(32) != 0;
}

// 0x80376210
bool GameTask::fn_80376210() const {
    return GetGlobalFlag(38) != 0;
}

// 0x80376224
bool GameTask::fn_80376224() const {
    return GetGlobalFlag(39) != 0;
}

// 0x80376238
bool GameTask::fn_80376238() const {
    return GetGlobalFlag(44) != 0;
}

// 0x8037624C
void GameTask::fn_8037624C(int value) {
    mGlobalFlag[44] = value;
}
