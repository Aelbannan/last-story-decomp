// The running event: owns the cuts, the resources and the texts, and goes through the states of loading and playing.
#include "Event/Sequence.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>

#include "CharaTask.h"
#include "Config.h"
#include "CrowdManager.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "Event/Dialog.h"
#include "Event/Manager.h"
#include "GameMessageWindow.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "MapTask.h"
#include "NewStaffRoll.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SetConfig.h"
#include "atn/Crc.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/FadeColor.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/MathUtil.h"
#include "atn/Matrix3x4.h"
#include "atn/MemoryManager.h"
#include "atn/RenderConfig.h"
#include "db/EventTable.h"

extern "C" {
// Methods of Event::Actor.
void fn_8000EE8C(Event::Actor* actor);  // updates it
void fn_8000F1EC(Event::Actor* actor);  // prepares its character at the start of the event
void fn_8000FAE8(Event::Actor* actor);  // and gives it back
void fn_800127CC(Event::Actor* actor, int, int);
void fn_8001282C(Event::Actor* actor, int, int);  // changes the weapon
CharaTask* fn_800128FC(const Event::Actor* actor);

// Methods of Event::Dialog.
void fn_80228FD8(Event::Dialog* dialog);
void fn_80229240(Event::Dialog* dialog);
void fn_802297AC(Event::Dialog* dialog);

// Methods of Event::Sequence in other files.
void fn_805501E0(Event::Sequence* sequence, int);
void fn_80550258(Event::Sequence* sequence);  // runs the actions of the current frame
void fn_80575FD0(Event::Sequence* sequence);  // frees the file
void fn_8057625C(Event::Sequence* sequence);

void fn_80112784(Event::Camera* camera);  // resets it

// Methods of GameMessageTable.
void fn_803B3AC4(GameMessageTable* table);                    // releases the file
void fn_803B3C10(GameMessageTable* table, const char* name);  // requests it
int fn_803B3CA8(GameMessageTable* table);                     // is it loading

int fn_803EB234(GameVoice* voice);  // is a voice loading

void fn_800C3094(const char* name);  // loads a sound group
int fn_800C310C(const char* name);   // is it loading
void fn_800C3124(const char* name);  // releases it

// The file of all resources.
void fn_80470364(atn::MotionSetRefHolder* holder, const char* name, int, int, int);
int fn_8047054C(atn::MotionSetRefHolder* holder);  // is it loading

wchar_t* fn_800DC3C8(wchar_t* str, const wchar_t* separators, wchar_t** next);  // wcstok
}

namespace Event {

// Attributes of a sequence in its file. The struct has the layout of ActionType::Param; the names are descriptive.
struct SequenceParam {
    union Value {
        Value(int value) : mInt(value) {}
        // The start-up code copies the bits through the stack (0x80545E00).
        Value(float value) {
            union {
                float mFloat;
                int mInt;
            } bits;
            bits.mFloat = value;
            mInt = bits.mInt;
        }
        Value(const char* value) : mString(value) {}

        int mInt;
        float mFloat;
        const char* mString;
    };

    // Texts of a selection.
    struct Selection {
        const char* mName;
        const char* mLabel;
    };

    const char* mName;            // +0x00
    unsigned int mId;             // +0x04: CRC of the name
    int mType;                    // +0x08: as in Action::Param
    Value mDefault;               // +0x0C
    int mSelectionCount;          // +0x10
    const Selection* mSelection;  // +0x14
};

static const SequenceParam::Selection s_TypeSelection[] = {
    {"invalid", "invalid"},
    {"main", "main"},
    {"backgound", "backgound"},
    {"in game", "in game"},
};
static const SequenceParam::Selection s_WaitModeSelection[] = {
    {"continue", "continue"},
    {"freeze", "freeze"},
    {"black out", "black out"},
};
static const SequenceParam::Selection s_MapTypeSelection[] = {
    {"world", "world"}, {"town", "town"}, {"dungeon", "dungeon"}, {"mp coop", "mp coop"}, {"mp pvp", "mp pvp"},
};

static SequenceParam s_Params[] = {
    {"name", fn_800DC880("name", 0), 28, "", 0, 0},
    {"type", fn_800DC880("type", 0), 31, 1, 4, s_TypeSelection},
    {"wait_mode", fn_800DC880("wait_mode", 0), 31, 0, 3, s_WaitModeSelection},
    {"map_type", fn_800DC880("map_type", 0), 36, 2, 5, s_MapTypeSelection},
    {"map_id", fn_800DC880("map_id", 0), 37, 0, 0, 0},
    {"map_sub", fn_800DC880("map_sub", 0), 38, 0, 0, 0},
    {"msg_file", fn_800DC880("msg_file", 0), 35, "", 0, 0},
    {"start_cut", fn_800DC880("start_cut", 0), 26, 0, 0, 0},
    {"hands", fn_800DC880("hands", 0), 2, 1, 0, 0},
    {"fov", fn_800DC880("fov", 0), 2, 1, 0, 0},
    {"origin_x", fn_800DC880("origin_x", 0), 4, 0.0f, 0, 0},
    {"origin_y", fn_800DC880("origin_y", 0), 5, 0.0f, 0, 0},
    {"origin_z", fn_800DC880("origin_z", 0), 6, 0.0f, 0, 0},
    {"pos_x", fn_800DC880("pos_x", 0), 4, 0.0f, 0, 0},
    {"pos_y", fn_800DC880("pos_y", 0), 5, 0.0f, 0, 0},
    {"pos_z", fn_800DC880("pos_z", 0), 6, 0.0f, 0, 0},
    {"angle_y", fn_800DC880("angle_y", 0), 3, 0.0f, 0, 0},
    {"cut_num", fn_800DC880("cut_num", 0), 0, 0, 0, 0},
    {"cam_pos_x", fn_800DC880("cam_pos_x", 0), 4, 0.0f, 0, 0},
    {"cam_pos_y", fn_800DC880("cam_pos_y", 0), 5, 0.0f, 0, 0},
    {"cam_pos_z", fn_800DC880("cam_pos_z", 0), 6, 0.0f, 0, 0},
    {"cam_tar_x", fn_800DC880("cam_tar_x", 0), 4, 0.0f, 0, 0},
    {"cam_tar_y", fn_800DC880("cam_tar_y", 0), 5, 0.0f, 0, 0},
    {"cam_tar_z", fn_800DC880("cam_tar_z", 0), 6, 0.0f, 0, 0},
    {"bgm", fn_800DC880("bgm", 0), 2, 1, 0, 0},
    {"c-event", fn_800DC880("c-event", 0), 2, 0, 0, 0},
    {"backup_loc", fn_800DC880("backup_loc", 0), 2, 0, 0, 0},
};

static GameScene* GetGameScene() {
    if (GameTask::instance_ != 0) {
        return GameTask::instance_->GetScene();
    }
    return Manager::s_Instance->mScene != 0 ? Manager::s_Instance->mScene : 0;
}

static int GetFreeMemory() {
    return atn::MemoryManager::Instance()->mUnk150.GetField10() + atn::MemoryManager::Instance()->mUnk138.GetField10();
}

Sequence::Sequence(atn::Task* parent)
    : atn::Task(parent), mUnk50(0), mUnk54(0), mUnk94(0), mUnkB4(0.0f), mUnk190(-1), mUnk194(STATE_CREATED),
      mUnk198(0.0f), mUnk19C(0.0f), mCurrentCutIndex(0), mUnk1A4(-1), mUnk1A8(0), mUnk1AC(0), mUnk1BC(0), mUnk1C0(0),
      mFileSize(0), mFileBuffer(0), mMessageWindow(0), mDialog(0), mUnk28C(0), mUnk290(0) {
    mUnk98 = 0;
    SetUnk98Bit28(1);
    SetUnk98Bit27(1);
    SetUnk98Bit24(0);
    SetUnk98Bit23(0);
    SetUnk98Bit22(0);
    mUnk9C = lbl_807C7030;
    mUnkA8 = lbl_807C7030;
    mTransition.mType = 0;
    mTransition.mCut = 0;
    mTransition.mFrame = 0;
    for (int i = 0; i < 4; i++) {
        mTexts[i].Clear();
    }
    strcpy(mUnk74, "");
    mUnk284 = mUnk288 = 0;
    mMotions.SetSequence(this);
    mAnimations.SetSequence(this);
    mEffects.SetSequence(this);
    mModels.SetSequence(this);
    mDummies.SetSequence(this);
    mCameras.SetSequence(this);
    mPoses.SetSequence(this);
    mMovies.SetSequence(this);
    mPaths.SetSequence(this);
    mActors.SetSequence(this);
    mActors.Add("!world", 0);
    mUnk184.clear();
    mContinueEffects.Create(4, MEMORY_TAG_4, "ContinueEffectList");
}

Sequence::~Sequence() {
    fn_805406C0(0);
}

Sequence* Sequence::SetTask(atn::Task* parent) {
    return new (MEMORY_TAG_4, "", "", 0) Sequence(parent);
}

bool Sequence::Query() {
    return true;
}

void Sequence::SetState(int state) {
    mUnk194 = state;
}

void Sequence::fn_8053E8D4() {
    if (Manager::s_Instance == 0) {
        return;
    }
    if (mUnk50 == 1 || mUnk50 == 3) {
        int id = mUnk190;
        db::Event::Table::Entry* entry = db::Event::Table::Instance()->GetEntryById(id);
        if (entry != 0) {
            GameScene* scene = GetGameScene();
            if ((entry->mUnk4C & 1) == 1 && PlayerManager::instance_ != 0) {
                PlayerManager::instance_->FreezeTask();
            }
            if ((entry->mUnk4C & 2) == 2 && EnemyManager::instance_ != 0) {
                if (scene != 0) {
                    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                        if (!enemy->IsFreezeTask()) {
                            GameTask::instance_->GetScene()->fn_803CCC84(2, enemy->mUnk58);
                            enemy->fn_8016E4C4(0);
                        }
                    }
                }
                EnemyManager::instance_->FreezeTask();
            }
            if ((entry->mUnk4C & 4) == 4 && NpcManager::instance_ != 0) {
                NpcManager::instance_->FreezeTask();
            }
            if ((entry->mUnk4C & 8) == 8 && CrowdManager::sInstance != 0) {
                CrowdManager::sInstance->FreezeTask();
            }
        }
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        for (; player != 0; player = player->GetNext()) {
            player->fn_8016E71C(0, 0);
        }
        EnemyTask* enemy = EnemyManager::instance_ != 0 ? EnemyManager::instance_->GetHead() : 0;
        for (; enemy != 0; enemy = enemy->GetNext()) {
            enemy->fn_8016E71C(0, 0);
        }
        NpcTask* npc = NpcManager::instance_ != 0 ? NpcManager::instance_->GetHead() : 0;
        for (; npc != 0; npc = npc->GetNext()) {
            npc->fn_8016E71C(0, 0);
        }
    }
    fn_805501E0(this, 0);
    for (int i = 0; i < mActors.GetCount(); i++) {
        fn_8000F1EC(&mActors[i]);
    }
    if (mUnk98Bit28) {
        for (int i = 0; i < mActors.GetCount(); i++) {
            if (mActors[i].mUnk18Bit24 != 1) {
                fn_8001282C(&mActors[i], -1, 0);
            }
        }
    }
    if (Manager::s_Instance->mUnk2400 != 0 && (mUnk190 == 9998 || mUnk190 == 5403)) {
        Manager::s_Instance->mUnk2400->SetTaskPause(0);
        Manager::s_Instance->mUnk2400->mUnk48 = 0.0f;
    }
    if (mUnk50 == 1 || mUnk50 == 3) {
        Manager::s_Instance->fn_80482ED8();
        if (atn::RenderConfig::instance_ != 0) {
            atn::RenderConfig::ColorMatrix& matrix = atn::RenderConfig::instance_->GetColorMatrix();
            matrix.mUnk48 = 0;
            matrix.mUnk4C = 0.0f;
            atn::RenderConfig::instance_->SetColorMatrix(matrix);
        }
        for (int i = 0; i < 4; i++) {
            fn_80112784(&Manager::s_Instance->mCameras[i]);
            if (mUnk98Bit27 == 1) {
                Camera& camera = Manager::s_Instance->mCameras[i];
                camera.mAngleOfView = camera.mUnk1FC = atn::math::DegreeToRadian(30.0f);
            } else {
                Camera& camera = Manager::s_Instance->mCameras[i];
                camera.mAngleOfView = camera.mUnk1FC = atn::math::DegreeToRadian(60.0f);
            }
        }
        Manager::s_Instance->mActiveCamera = 0;
        if (mDialog != 0) {
            fn_80228FD8(mDialog);
        }
        if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0 && PlayerManager::instance_ != 0) {
            PlayerTask* player = PlayerManager::instance_->GetHead();
            if (player != 0) {
                GameTask::instance_->GetCurrentMap()->fn_804A0580(1, player->mPosition);
            }
        }
    }
}

void Sequence::fn_8053ED50() {
    if (Manager::s_Instance == 0) {
        return;
    }
    if (Manager::s_Instance->mUnk2400 != 0 && mUnk190 != 5403 && mUnk190 != 5407 && mUnk190 != 5406) {
        Manager::s_Instance->mUnk2400->SetTaskPause(1);
        Manager::s_Instance->mUnk2400->mUnk48 = 0.0f;
    }
    if (mUnk50 == 1 || mUnk50 == 3) {
        if (Config::instance_->mUnk194 == 0 || mUnk190 != 413) {
            Manager::s_Instance->fn_80483714(GetUnk98Bit24(), GetUnk98Bit16());
        }
        for (int i = 0; i < 4; i++) {
            fn_80112784(&Manager::s_Instance->mCameras[i]);
        }
        Manager::s_Instance->fn_8047F994(1, 0);
        Manager::s_Instance->fn_804817D4();
        Manager::s_Instance->fn_8047F8B0();
        mMessageWindow->CloseChoice();
        Manager::s_Instance->mUnk1AA0 = 0;
        Manager::s_Instance->fn_8048169C(0);
        Manager::s_Instance->fn_8048E904();
        Manager::s_Instance->fn_80484FBC();
        Manager::s_Instance->fn_8048F184(0);
        Manager::s_Instance->fn_8048F184(1);
    }
    if (mDialog != 0) {
        fn_80229240(mDialog);
    }
    for (int i = 0; i < 4; i++) {
        mTexts[i].Clear();
    }
    if (!mUnk98Bit16) {
        fn_8053EF74();
    }
}

void Sequence::fn_8053EF74() {
    if (Manager::s_Instance == 0) {
        return;
    }
    for (int i = 0; i < mActors.GetCount(); i++) {
        fn_8000FAE8(&mActors[i]);
    }
    if (mUnk50 == 1 || mUnk50 == 3) {
        db::Event::Table::Entry* entry = db::Event::Table::Instance()->GetEntryById(mUnk190);
        if (entry != 0) {
            GameScene* scene = GetGameScene();
            if (scene != 0) {
                scene->fn_803CCCC0();
            }
            if ((entry->mUnk4C & 1) == 1 && PlayerManager::instance_ != 0) {
                PlayerManager::instance_->MeltTask();
            }
            if ((entry->mUnk4C & 2) == 2 && EnemyManager::instance_ != 0) {
                EnemyManager::instance_->MeltTask();
            }
            if ((entry->mUnk4C & 4) == 4 && NpcManager::instance_ != 0) {
                NpcManager::instance_->MeltTask();
            }
            if ((entry->mUnk4C & 8) == 8 && CrowdManager::sInstance != 0) {
                CrowdManager::sInstance->MeltTask();
            }
        }
        if (Config::instance_->mUnk194 == 0 || mUnk190 != 413) {
            Manager::s_Instance->fn_80483E94(mUnk98Bit24);
        }
    }
}

void Sequence::LoopExecute() {
    fn_8053F1B8();
    for (int i = 0; i < mActors.GetCount(); i++) {
        fn_8000EE8C(&mActors[i]);
    }
    if (mDialog != 0 && GetState() >= STATE_UNPREPARED && !IsState11Or12()) {
        fn_802297AC(mDialog);
    }
}

void Sequence::fn_8053F1B8() {
    switch (mUnk194) {
    case STATE_LOADING_XML:
    case STATE_LOADING_BIN:
        if (!mFile.IsLoading()) {
            fn_8057D8C4();
            fn_80575FD0(this);
            fn_80541F1C();
            mUnk194 = STATE_LOADED;
            fn_8057625C(this);
        }
        break;
    case STATE_LOADED:
        mUnk194 = STATE_UNPREPARED;
        if (mUnk98Bit21 == 1) {
            fn_8053F6F0();
            mUnk98Bit21 = 0;
        } else {
            FreezeTask();
        }
        break;
    case STATE_PREPARING:
        Manager::s_Instance->fn_80489A50(0, 0);
        if (mUnk98Bit19) {
            if (!fn_8047054C(&mUnk29C)) {
                fn_8053F81C();
                mUnk98Bit19 = 0;
            }
        } else if (fn_80540120()) {
            fn_80470528(&mUnk29C);
            if (IsUnk98Bit20()) {
                mUnk194 = STATE_PLAY;
                mUnk98Bit20 = 0;
            } else {
                mUnk194 = STATE_READY;
            }
        }
        break;
    case STATE_STOP:
        fn_8053ED50();
        mUnk194 = STATE_READY;
        break;
    case STATE_PLAY:
        if (Manager::s_Instance->mUnk2380 > 0) {
            Manager::s_Instance->fn_8047F580();
        }
        fn_8053E8D4();
        mUnk194 = STATE_PLAYING;
        if (mUnk190 >= 9101 && mUnk190 <= 9106) {
            atn::D2A_Task* task = mAnimations[0].GetObject();
            float width = atn::Font::instance_->GetFontSizeUnicode(
                20.0f, task->GetVars().GetVariableString("mapName")->GetValue(0, 0).c_str(), true, 1, 0.0f);
            task->SetVariableFloat("strLength", width);
        }
        // fall through
    case STATE_PLAYING:
        fn_80550258(this);
        break;
    case STATE_PAUSE:
        mUnk194 = STATE_PAUSED;
        mUnk2C4 = 0;
        // fall through
    case STATE_PAUSED:
        if (Config::instance_->mUnk194 != 0 && mUnk190 == 413) {
            if (mUnk2C4 > 0) {
                if (--mUnk2C4 == 0) {
                    mUnk194 = STATE_FINISH;
                }
            } else {
                mUnk2C0->SetTaskPause(0);
                if (mUnk2C0->IsFinished() && Config::instance_->mUnk48C.fn_801231D0(0)) {
                    mUnk2C0->SetTimerStep(-1.5f);
                    mUnk2C4 = 30;
                    atn::FadeColor* fade = atn::FadeColor::fn_8006A250(this, 30, 0xFFFFFFFF, 0xFF000000);
                    fade->mActive = 1;
                    fade->mHold = 10;
                    fade->mDeleteAtEnd = 1;
                    fade->mDepth = -0.01f;
                }
            }
        }
        break;
    case STATE_FINISH:
        fn_8053ED50();
        mUnk194 = STATE_FINISHED;
        break;
    }
}

void Sequence::Draw() {
    if (mUnk194 == STATE_PLAYING) {
        for (int i = 0; i < 4; i++) {
            if (mTexts[i].mMessage != 0) {
                float frame = mUnk198;
                float start = mTexts[i].mStart;
                float end = start + mTexts[i].mLength;
                if ((frame < start || end < frame) && !(mTexts[i].mFlags & 0x01000000)) {
                    mTexts[i].Clear();
                } else {
                    float alpha = 1.0f;
                    if (frame < start + 5.0f && !(mTexts[i].mFlags & 0x02000000)) {
                        alpha = (frame - start) / 5.0f;
                    } else if (frame > end - 5.0f && !(mTexts[i].mFlags & 0x01000000)) {
                        alpha = (end - frame) / 5.0f;
                    }
                    DrawText(mTexts[i].mMessage->mText, mTexts[i].mX, mTexts[i].mY, alpha, mTexts[i].mUnk14,
                             mTexts[i].mAlign, mTexts[i].mColor, mTexts[i].mFlags);
                }
            }
        }
    }
    if (mUnk98Bit25 == 1) {
        fn_805406C0(1);
        mUnk98Bit25 = 0;
    }
    if (mUnk98Bit15 == 1) {
        if (mUnk98Bit30 == 1) {
            mActors.Release();
            mUnk98Bit30 = 0;
            mUnk98Bit16 = 0;
            mUnk98Bit15 = 0;
        }
        mUnk98Bit15 = 0;
    }
}

void Sequence::fn_8053F6F0() {
    mUnk284 = GetFreeMemory();
    if (mUnk194 < STATE_UNPREPARED) {
        mUnk98Bit21 = 1;
    } else if (mUnk98Bit30 != 1) {
        char path[256];
        sprintf(path, "/eventpacks/%s", mUnk2A0.c_str());
        if (atn::FileExist(path)) {
            fn_80470364(&mUnk29C, path, 0, 1, 0);
            mUnk98Bit19 = 1;
        } else {
            fn_8053F81C();
            mUnk98Bit19 = 0;
        }
        sprintf(mUnk74, "GROUP_EV%04d", mUnk190);
        fn_800C3094(mUnk74);
        mUnk98Bit30 = 1;
        mUnk194 = STATE_PREPARING;
        MeltTask();
    }
}

void Sequence::fn_8053F81C() {
    mMotions.Load();
    mAnimations.Load();
    mEffects.Load();
    mModels.Load();
    mDummies.Load();
    mCameras.Load();
    mPoses.Load();
    mMovies.Load();
    mPaths.Load();
    mActors.Load();
    if (!mUnk68.empty()) {
        int position = mUnk68.rfind('_');
        if (position == std::string::npos) {
            mUnk68 = atn::FileGetNameWithoutExtension(mUnk68) + "_xx.u16";
        } else if (mUnk68.substr(position).size() == 7) {
            mUnk68 = mUnk68.substr(0, position) + "_xx.u16";
        } else {
            mUnk68 = atn::FileGetNameWithoutExtension(mUnk68) + "_xx.u16";
        }
        fn_803B3C10(&mMessages, mUnk68.c_str());
    }
    if (mMessageWindow == 0) {
        mMessageWindow = GameMessageWindow::SetTask(this);
        if (mDialog == 0) {
            if (mUnk98Bit23 == 1 && (mUnk50 == 1 || mUnk50 == 3)) {
                mDialog = Dialog::SetTask(this);
            }
            for (int i = 0; i < GetCutNum(); i++) {
                Cut* cut = GetCut(i);
                for (int j = 0; j < cut->GetSectionCount(); j++) {
                    Section* section = cut->GetSection(j);
                    if (section->mUnk0C == 3) {
                        for (int k = 0; k < section->GetChannelCount(); k++) {
                            Channel* channel = section->GetChannel(k);
                            if (channel->mUnk0C == 38) {
                                for (int l = 0; l < channel->GetActionCount(); l++) {
                                    Action* action = channel->GetAction(l);
                                    if (action->GetParamInt(0) == 2) {
                                        Actor* actor = mActors.Find(section->mUnk10);
                                        int number = action->GetParam(1)->mShort[1];
                                        fn_800127CC(actor, number, action->GetParam(1)->mShort[0]);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (mUnk190 == 9998) {
                Manager::s_Instance->fn_8048FE88();
                Manager::s_Instance->mUnk2400->SetTaskPause(1);
            }
            if (mUnk190 == 5403) {
                Manager::s_Instance->fn_8048FE88();
                Manager::s_Instance->mUnk2400->SetTaskPause(1);
                Manager::s_Instance->mUnk2400->mSpeed /= 1.31f;
                Manager::s_Instance->mUnk2400->mUnk54 = 1763.0f;
            }
            if (Config::instance_->mUnk194 != 0 && mUnk190 == 413) {
                mUnk2C0 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_demo_end.d2a", 0);
                mUnk2C0->SetTaskPause(1);
                mUnk2C0->SetLoop(0);
            }
        }
    }
}

int Sequence::fn_80540120() {
    if (mUnk98Bit30 != 1) {
        return 0;
    }
    if (mUnk98Bit19) {
        return 0;
    }
    for (int i = 0; i < mActors.GetCount(); i++) {
        Actor* actor = &mActors[i];
        if (actor != 0 && actor->IsChara()) {
            CharaTask* chara = fn_800128FC(actor);
            if (chara != 0 && chara->IsLoading()) {
                return 0;
            }
        }
    }
    if (!mMotions.Check()) {
        return 0;
    }
    if (!mAnimations.Check()) {
        return 0;
    }
    if (!mEffects.Check()) {
        return 0;
    }
    if (!mModels.Check()) {
        return 0;
    }
    if (!mDummies.Check()) {
        return 0;
    }
    if (!mCameras.Check()) {
        return 0;
    }
    if (!mPoses.Check()) {
        return 0;
    }
    if (!mMovies.Check()) {
        return 0;
    }
    if (!mActors.Check()) {
        return 0;
    }
    if (fn_803B3CA8(&mMessages)) {
        return 0;
    }
    if (!mMessageWindow->IsQueriedTask()) {
        return 0;
    }
    if (mDialog != 0 && !mDialog->IsQueriedTask()) {
        return 0;
    }
    if (fn_800C310C(mUnk74)) {
        return 0;
    }
    if (GameVoice::instance_ != 0 && fn_803EB234(GameVoice::instance_)) {
        return 0;
    }
    if (Manager::s_Instance->IsMultiAudioLoading()) {
        return 0;
    }
    int memory = mUnk284 - GetFreeMemory();
    mUnk288 = memory != 0 ? memory : mUnk288;
    for (int i = 0; i < mPoses.GetCount(); i++) {
        mPoses[i].fn_80204230();
    }
    return !Manager::s_Instance->fn_8048FF34();
}

void Sequence::fn_80540668(int keepActors) {
    if (mUnk98Bit30 == 1) {
        mUnk98Bit25 = 1;
    }
    if (!keepActors) {
        fn_805406A4();
    }
}

void Sequence::fn_805406A4() {
    if (mUnk98Bit30 == 1) {
        mUnk98Bit15 = 1;
    }
}

void Sequence::fn_805406C0(int deleteTasks) {
    if (mUnk98Bit30 != 1) {
        return;
    }
    mUnk98Bit26 = deleteTasks != 0;
    fn_80470528(&mUnk29C);
    mMotions.Release();
    mAnimations.Release();
    mEffects.Release();
    mModels.Release();
    mDummies.Release();
    mCameras.Release();
    mPoses.Release();
    mMovies.Release();
    mPaths.Release();
    if (!mUnk98Bit16) {
        mActors.Release();
    }
    fn_803B3AC4(&mMessages);
    if (deleteTasks) {
        if (mMessageWindow != 0) {
            mMessageWindow->DeleteTask();
            mMessageWindow = 0;
        }
        if (mDialog != 0) {
            mDialog->DeleteTask();
            mDialog = 0;
        }
        if (Manager::s_Instance->mUnk2400 != 0 && mUnk190 != 5403 && mUnk190 != 5407) {
            Manager::s_Instance->fn_8048FEF0();
        }
    }
    fn_800C3124(mUnk74);
    mUnk198 = 0.0f;
    mUnk19C = 0.0f;
    if (!mUnk98Bit16) {
        mUnk98Bit30 = 0;
    }
    mUnk98Bit17 = 0;
    mUnk194 = STATE_LOADED;
}

Cut* Sequence::AddCut() {
    int id = 0;
    for (int i = 0; i < (int)mCuts.size(); i++) {
        if (mCuts[i]->mUnk0C >= id) {
            id = mCuts[i]->mUnk0C + 1;
        }
    }
    mCuts.push_back(boost::shared_ptr<Cut>(new (MEMORY_TAG_4, "", "", 0) Cut(this, id)));
    return mCuts.back().get();
}

int Sequence::GetCutIndex(const Cut* cut) const {
    for (unsigned int i = 0; i < mCuts.size(); i++) {
        if (cut == mCuts[i].get()) {
            return i;
        }
    }
    return -1;
}

Cut* Sequence::fn_805411E0() const {
    if (mCurrentCutIndex < 0 || mCurrentCutIndex >= (short)mCuts.size()) {
        return 0;
    }
    return mCuts[mCurrentCutIndex].get();
}

Cut* Sequence::fn_80541214() {
    if (mCurrentCutIndex < 0 || mCurrentCutIndex >= (short)mCuts.size()) {
        return 0;
    }
    return mCuts[mCurrentCutIndex].get();
}

void Sequence::SetCurrentCut(int cut) {
    mCurrentCutIndex = cut;
    mUnk1A4 = -1;
    mUnk198 = 0.0f;
    mUnk19C = 0.0f;
    if (mUnk194 == STATE_PLAYING) {
        for (int i = 0; i < mActors.GetCount(); i++) {
            Actor* actor = &mActors[i];
            if (actor != 0) {
                actor->ClearMotions();
            }
        }
    }
}

Label* Sequence::FindLabel(int id) {
    for (int i = 0; i < GetCutNum(); i++) {
        Cut* cut = GetCut(i);
        for (int j = 0; j < cut->GetLabelCount(); j++) {
            Label* label = cut->GetLabel(j);
            if (id == label->mUnk0C) {
                return label;
            }
        }
    }
    return 0;
}

void Sequence::fn_80541370(int id) {
    if (id == -1) {
        return;
    }
    if (id & 0x8000) {
        fn_80541524(GetCutIndex(FindCut(id & ~0x8000)), 0);
    } else {
        Label* label = FindLabel(id);
        if (label != 0) {
            const Cut* cut = label->mCut;
            fn_80541524(GetCutIndex(cut), label->mUnk10);
        }
    }
}

void Sequence::fn_80541524(int cut, int frame) {
    mTransition.mType = 1;
    mTransition.mCut = cut;
    mTransition.mFrame = frame;
}

void Sequence::fn_80541538(int cut, int frame) {
    mTransition.mType = 2;
    mTransition.mCut = cut;
    mTransition.mFrame = frame;
}

void Sequence::SetText(int index, GameMessage* message, int arg2, int align, unsigned int color, unsigned int flags,
                       float start, float length, float x, float y) {
    mTexts[index].mMessage = message;
    mTexts[index].mStart = start;
    mTexts[index].mLength = length;
    mTexts[index].mX = x;
    mTexts[index].mY = y;
    mTexts[index].mUnk14 = arg2;
    mTexts[index].mAlign = align;
    mTexts[index].mColor = color;
    if (mTexts[index].mFlags & 0x01000000) {
        flags |= 0x02000000;
    }
    mTexts[index].mFlags = flags;
}

void Sequence::DrawText(const wchar_t* text, float x, float y, float alpha, int arg4, int align, unsigned int color,
                        unsigned int flags) {
    if (arg4 == 0 && align == 0 && SetConfig::instance_->mUnk78.mUnk00 == 0) {
        return;
    }
    float width = atn::GraphicsDevice::instance_->mWidth;
    float height = atn::GraphicsDevice::instance_->mHeight;
    int length = wcslen(text);
    if (length == 0) {
        return;
    }
    wchar_t buffer[256];
    wcscpy(buffer, text);
    int lineNum = 1;
    for (int i = 0; i < length - 1; i++) {
        if (buffer[i] == L'\\' && buffer[i + 1] == L'n') {
            buffer[i] = buffer[i + 1] = L'\n';
            lineNum++;
        }
    }
    float offset = lineNum > 1 ? 20.0f * -(lineNum - 1) * 0.5f : 0.0f;
    atn::Color textColor((1.0f / 255.0f) * ((color >> 16) & 0xFF), (1.0f / 255.0f) * ((color >> 8) & 0xFF),
                         (1.0f / 255.0f) * (color & 0xFF), alpha);
    int shadowAlpha = 255.0f * alpha;
    wchar_t* next;
    int i = 0;
    wchar_t* line = fn_800DC3C8(buffer, L"\n", &next);
    while (line != 0) {
        float left;
        switch (align) {
        case 0:
            left = width * x - 0.5f * atn::Font::instance_->GetFontSizeUnicode(20.0f, line, true, 1, 0.0f);
            break;
        case 1:
            left = width * x;
            break;
        case 2:
            left = width * x - atn::Font::instance_->GetFontSizeUnicode(20.0f, line, true, 1, 0.0f);
            break;
        }
        float lineTop = 20.0f * i++;
        float top = height * y + lineTop + offset;
        if (flags & 1) {
            atn::DrawHelper::instance_->DrawFontU(left - 1.0f, top - 1.0f, -1.0f, 20.0f, 20.0f, line, shadowAlpha << 24,
                                                  true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(left - 1.0f, top + 1.0f, -1.0f, 20.0f, 20.0f, line, shadowAlpha << 24,
                                                  true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(left + 1.0f, top + 1.0f, -1.0f, 20.0f, 20.0f, line, shadowAlpha << 24,
                                                  true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(left + 1.0f, top - 1.0f, -1.0f, 20.0f, 20.0f, line, shadowAlpha << 24,
                                                  true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        } else if (flags & 2) {
            atn::DrawHelper::instance_->DrawFontU(left + 1.0f, top + 1.0f, -1.0f, 20.0f, 20.0f, line, shadowAlpha << 24,
                                                  true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        }
        atn::DrawHelper::instance_->DrawFontU(left, top, -1.0f, 20.0f, 20.0f, line, textColor.ToArgb(), true, 1, 0.0f,
                                              false, 0, 0.0f, 0.0f, 0xFF000000);
        line = fn_800DC3C8(0, L"\n", &next);
    }
}

atn::Vector3 Sequence::fn_80541BDC(const atn::Vector3& position) const {
    atn::Matrix3x4 matrix;
    atn::Vector3 result = position;
    float angle = mUnkB4;
    result -= mUnk9C;
    PSMTXRotRad(matrix.m, 'y', angle);
    PSMTXMultVec(matrix.m, (Vec*)&result, (Vec*)&result);
    result += mUnkA8;
    return result;
}

atn::Vector3 Sequence::fn_80541C98(const atn::Vector3& direction) const {
    float angle = mUnkB4;
    atn::Vector3 result = direction;
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, 'y', angle);
    PSMTXMultVec(matrix.m, (Vec*)&result, (Vec*)&result);
    return result;
}

float Sequence::fn_80541CF4(float angle) const {
    return angle + mUnkB4;
}

int Sequence::fn_80541D00(int kind, int id) {
    for (int i = 0; i < mActors.GetCount(); i++) {
        Actor* actor = &mActors[i];
        if (actor->GetName().length() == 0 || actor->GetName()[0] == '!') {
            continue;
        }
        int found = 0;
        unsigned short prefix = (actor->GetName()[0] << 8) | actor->GetName()[1];
        switch (prefix) {
        case 'em':
            found = kind == 2;
            break;
        case 'fr':
            found = kind == 3;
            break;
        case 'np':
            found = kind == 1;
            break;
        }
        if (found) {
            char text[32];
            memset(text, 0, sizeof(text));
            int length = 0;
            for (int j = 2; j < (int)actor->GetName().length(); j++) {
                if (actor->GetName()[j] >= '0' && actor->GetName()[j] <= '9') {
                    text[length++] = actor->GetName()[j];
                }
            }
            int number = atoi(text);
            if (number == id) {
                return 1;
            }
        }
    }
    return 0;
}

void Sequence::fn_80541F1C() {
    for (int i = 0; i < mActors.GetCount(); i++) {
        mActors[i].mUnk18Bit24 = 1;
    }
    for (int i = 0; i < GetCutNum(); i++) {
        Cut* cut = GetCut(i);
        for (int j = 0; j < cut->GetSectionCount(); j++) {
            Section* section = cut->GetSection(j);
            if (section->mUnk0C == 3) {
                Actor* actor = mActors.Find(section->mUnk10);
                if (actor != 0) {
                    actor->mUnk18Bit24 = 0;
                }
            }
        }
    }
}

void Sequence::AddCurve(int id, const BezierCurve* curve) {
    Unk184 entry;
    std::vector<atn::Vector3> points;
    for (int i = 0; i < curve->GetCount(); i++) {
        points.push_back(curve->GetPoint(i));
    }
    if (!points.empty()) {
        entry.mCurve.SetPoints(points);
    }
    entry.mId = id;
    mUnk184.push_back(entry);
}

Sequence::BezierCurve* Sequence::FindCurve(int id) {
    for (int i = 0; i < (int)mUnk184.size(); i++) {
        if (id == mUnk184[i].mId) {
            return &mUnk184[i].mCurve;
        }
    }
    return 0;
}

void Sequence::SetContinueEffect(unsigned int index, int effectId, int group) {
    if (index <= 3) {
        ContinueEffectData& effect = mContinueEffects[index];
        effect.mEffectId = effectId;
        effect.mGroup = group;
    }
}

int Sequence::GetContinueEffect(unsigned int index, int effectId) {
    if (index <= 3 && effectId == mContinueEffects[index].mEffectId) {
        return mContinueEffects[index].mGroup;
    }
    return -1;
}

int StringData::check() const {
    return 1;
}

void StringData::release() {}

void StringData::load() {}

int DummyData::check() const {
    return 1;
}

void DummyData::release() {}

void DummyData::load() {}

}  // namespace Event
