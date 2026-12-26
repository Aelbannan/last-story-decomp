#include "Event/Dialog.h"

#include "CharaTask.h"
#include "Config.h"
#include "Event/Action.h"
#include "Event/Actor.h"
#include "Event/DialogHead.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "GameCamera.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "MemoryTag.h"
#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/PostFxManager.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/TextAnimation.h"

namespace Event {

static const char* const sUnk80883078 = "SE_UICOM_027";

static float sUnk8087DBB8 = 1.0f;
static float sUnk8087DBBC = 500.0f;
static float sUnk8087DBC0 = 30.0f;
static float sUnk8087DBC4 = 10.0f;
static float sUnk8087DBC8 = 0.8f;
static float sUnk8087DBCC = 0.8f;
static float sUnk8087DBD0 = 0.0f;
static float sUnk8087DBD4 = 0.3f;

static const Dialog::PlaceInfo sUnk80742E58[4] = {
    { 0.07f, 0.645f, 1 },
    { 0.9f, 0.645f, 2 },
    { 0.6f, 0.4f, 1 },
    { 0.3f, 0.2f, 1 },
};

inline unsigned int Dialog::MakeKey(const Actor* actor, int expression) {
    union {
        unsigned int key;
        struct {
            unsigned short charaNo;
            unsigned char kind;
            unsigned char expr;
        } parts;
    } u;
    u.key = 0;
    const CharaTask* chara = actor->fn_80012934();
    if (chara != 0) {
        u.parts.kind = chara->fn_80179AB4();
        u.parts.charaNo = chara->fn_80179A34() / 10000;
        u.parts.expr = expression;
    }
    return u.key;
}

inline Dialog::Head* Dialog::FindHead(const Actor* actor, int expression) {
    unsigned int key = MakeKey(actor, expression);
    for (int i = 0; i < 16; i++) {
        if (key == mHeads[i].mKey) {
            return &mHeads[i];
        }
    }
    fn_80228928(actor, expression);  // the game does not use the name (0x80228BB0)
    return 0;
}

// 0x802280B4
Dialog::Dialog(atn::Task* parent)
    : atn::Task(parent), mUnk110(0), mUnk114(-1), mUnk118(0), mUnk11C(-1), mFilterFrame(-1), mUnk198(0), mUnk199(0) {
    for (int i = 0; i < 4; i++) {
        mPlaces[i].mRate = &sUnk80742E58[i];
        mPlaces[i].mHead = 0;
    }
    for (int i = 0; i < 16; i++) {
        mHeads[i].mTask = 0;
    }
    float width = atn::GraphicsDevice::instance_->GetWidth();
    float height = atn::GraphicsDevice::instance_->GetHeight();
    for (int i = 0; i < 4; i++) {
        mPlaces[i].mPos.x = width * sUnk80742E58[i].mX;
        mPlaces[i].mPos.y = height * sUnk80742E58[i].mY;
    }
    mUnk198 = 0;
    mHeadNum = 0;

    Sequence* sequence = (Sequence*)mParent;
    for (int i = 0; i < sequence->GetCutNum(); i++) {
        Cut* cut = sequence->GetCut(i);
        for (int j = 0; j < cut->GetSectionCount(); j++) {
            Section* section = cut->GetSection(j);
            if (section->mUnk0C != 4) {
                continue;
            }
            for (int k = 0; k < section->GetChannelCount(); k++) {
                Channel* channel = section->GetChannel(k);
                if (channel->mUnk0C != 0x29) {
                    continue;
                }
                for (int l = 0; l < channel->GetActionCount(); l++) {
                    Action* action = channel->GetAction(l);
                    const Actor* actor = sequence->mActors.Find(action->GetParamInt(0));
                    if (actor == 0) {
                        continue;
                    }
                    int expression = action->GetParamInt(1);
                    int number = action->GetParamInt(3);
                    Head* head = FindHead(actor, expression);
                    if (head == 0) {
                        if (mHeadNum >= 16) {
                            break;
                        }
                        mHeads[mHeadNum].mKey = MakeKey(actor, expression);
                        std::string name = fn_80228928(actor, expression);
                        if (atn::FileExist(name.c_str())) {
                            mHeads[mHeadNum].mTask = DialogHead::SetTask(this, actor->fn_80012934());
                            mHeads[mHeadNum].mTask->SetTaskPause(1);
                        }
                        head = &mHeads[mHeadNum++];
                    }
                    if (head->mTask != 0) {
                        head->mTask->fn_80227D2C(expression, number);
                    }
                }
            }
        }
    }

    mButton = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_c_event_button.d2a", 0);
    mButton->SetTaskPause(1);
    mFilter.LoadRequest("/data/texture/ui_c_event_under_filter.texture");
    mFilter.mUnk2D = 0;
    mFilter.mUnk2E = 0;
    mUnk190.Create(8, MEMORY_TAG_4, "");
    for (unsigned int i = 0; i < mUnk190.size(); i++) {
        mUnk190[i].mUnk00 = 5;
        mUnk190[i].mUnk04 = 1.0f;
    }
    mLipSync.mParams = mUnk190;
}

// 0x802288D0
Dialog* Dialog::SetTask(atn::Task* parent) {
    return new (MEMORY_TAG_1, "", "", 0) Dialog(parent);
}

// 0x80228928
std::string Dialog::fn_80228928(const Actor* actor, int expression) {
    const CharaTask* chara = actor->fn_80012934();
    if (chara == 0) {
        return std::string("");
    }
    if (chara->mModel.fn_8000DD04() == 0) {
        return std::string("");
    }
    std::string name(chara->mModel.GetName());
    return name;
}

// 0x80228AF4
void Dialog::fn_80228AF4(int place, const Actor* actor, int expression, int number, int length, int a) {
    fn_80228AF8(place, actor, expression, number, length, a);
}

// 0x80228AF8
void Dialog::fn_80228AF8(int place, const Actor* actor, int expression, int number, int length, int a) {
    Head* head = FindHead(actor, expression);
    if (head == 0) {
        return;
    }
    if (mPlaces[place].mHead != 0) {
        mPlaces[place].mHead->FreezeTask();
    }
    DialogHead* task = head->mTask;
    if (task == 0) {
        return;
    }
    mPlaces[place].mHead = task;
    task->fn_80227434(expression, number, place == 1);
    int scene = 0;
    if (GameTask::instance_ != 0 &&
        ((GameTask::instance_->mOption.mMapId == 14 && GameTask::instance_->mOption.mMapSubId == 6) ||
         (GameTask::instance_->mOption.mMapId == 29 && GameTask::instance_->mOption.mMapSubId == 6))) {
        scene = 1;
    }
    task->fn_80226B28(scene, place == 1);
    task->MeltTask();
    task->SetTaskPause(0);
}

// 0x80228CA0
void Dialog::fn_80228CA0(int section, const wchar_t* text, int effect, int sizeType, int arg4, int color, int lineType,
                         float length, float scale, int line) {
    float fontSize;
    if (sizeType == 0) {
        fontSize = 16.0f;
    } else if (sizeType == 1) {
        fontSize = 20.0f;
    } else {
        fontSize = 28.0f;
    }

    if (lineType == 0) {
        mPlaces[section].mPos.x = atn::GraphicsDevice::instance_->mWidth * mPlaces[section].mRate->mX;
        mPlaces[section].mPos.y += 26.0f;
        if (line == 0) {
            mPlaces[section].mPos.y += 2.0f;
        }
        if (line == 1) {
            mPlaces[section].mPos.y += -2.0f;
        }
        if (line == 2) {
            mPlaces[section].mPos.y += -3.0f;
        }
    } else if (lineType == 2) {
        mPlaces[section].mPos.x += atn::Font::instance_->GetFontSizeUnicode(fontSize, L"\x3000", true, 1, 0.0f);
    }

    if (mUnk11C != section) {
        atn::TextAnimation::instance_->fn_800DAA3C(0);
    }
    mUnk11C = section;

    atn::TextAnimation::Text animText;
    animText.mId = section;
    animText.mTimerMax = length;
    animText.mText = text;
    animText.mPosition = mPlaces[section].mPos;
    animText.mEffect = effect;
    animText.mAlign = mPlaces[section].mRate->mAlign;
    switch (animText.mAlign) {
    case 1:
        animText.mEffect = 1;
        break;
    case 2:
        animText.mEffect = 2;
        break;
    }
    animText.mFlags = 1;
    animText.mColor = atn::Color((unsigned int)color);
    animText.mSize = fontSize;
    animText.mSpeed = scale;
    animText.mWait = line;
    atn::TextAnimation::instance_->fn_800DAB68(animText);

    mPlaces[section].mPos.x += atn::Font::instance_->GetFontSizeUnicode(fontSize, text, true, 1, 0.0f);
}

// 0x80228FD8
void Dialog::fn_80228FD8() {
    Sequence* sequence = (Sequence*)mParent;
    for (int i = 0; i < sequence->mActors.GetCount(); i++) {
        Actor* actor = &sequence->mActors[i];
        if (actor->IsChara()) {
            if (actor->GetChara()->mCtrlMode == 6) {
                actor->GetChara()->fn_8016EB48(0, 0, 0);
            }
            if (actor->GetChara()->GetUnk12A7_40()) {
                actor->GetChara()->fn_80155DAC(0);
            }
            if (actor->GetChara()->mUnk1208 != 0) {
                actor->GetChara()->fn_801750FC();
            }
            actor->fn_80012054(0, 1, 20, 1.0f, 0.0f);
        }
    }
    if (GameTask::instance_ != 0) {
        mUnk118 = GameTask::instance_->GetGlobalFlag(3);
        GameTask::instance_->SetGlobalFlag(3, 1, 0);
        GameCamera& camera = GameTask::instance_->GetCamera();
        if (camera.mMode != 0) {
            camera.SetMode(0);
        }
    }
    atn::TextAnimation::instance_->fn_800DAA3C(0);
    lbl_8087EF8C->mUnk778 = 17;
    mFilterFrame = 0;
    mDof = atn::RenderConfig::instance_->mDof;
    mUnk198 = 0;
    mUnk199 = 1;
}

// 0x802291BC
bool Dialog::fn_802291BC() {
    atn::TextAnimation* textAnim = atn::TextAnimation::instance_;
    if (textAnim->GetFade() == 0) {
        return false;
    }
    if (mButton->IsFreezeTask() && textAnim->GetFade() <= -1) {
        mButton->SetTimerStep(1.0f);
        mButton->SetTaskPause(0);
        mButton->MeltTask();
    }
    return true;
}

// 0x80229240
void Dialog::fn_80229240() {
    lbl_8087EF8C->mUnk778 = 14;
    if (GameTask::instance_ != 0) {
        GameTask::instance_->SetGlobalFlag(3, mUnk118, 0);
    }
    mFilterFrame = -1;
    fn_802292AC(1);
    mUnk199 = 0;
}

// 0x802292AC
void Dialog::fn_802292AC(int hideHeads) {
    if (hideHeads != 0) {
        for (int i = 0; i < 4; i++) {
            DialogHead* head = mPlaces[i].mHead;
            if (head != 0) {
                head->FreezeTask();
                head->SetTaskPause(1);
            }
        }
    }
    float width = atn::GraphicsDevice::instance_->GetWidth();
    float height = atn::GraphicsDevice::instance_->GetHeight();
    for (int i = 0; i < 4; i++) {
        mPlaces[i].mPos.x = width * sUnk80742E58[i].mX;
        mPlaces[i].mPos.y = height * sUnk80742E58[i].mY;
    }
    mUnk198 = 0;
    mButton->SetTimerStep(-1.0f);
    mButton->MeltTask();
    mButton->SetTaskPause(0);
    atn::TextAnimation::instance_->fn_800DAA3C(10);
    Manager::s_Instance->mUnk2390 = 0;
    mUnk110 = 0;
}

// 0x80229414
void Dialog::fn_80229414() {
    if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) || Manager::s_Instance->mUnk2448 != 0) {
        if (mUnk110 == 1 && atn::TextAnimation::instance_->GetFade() <= -1) {
            if (atn::TextAnimation::instance_->fn_800DBCC8()) {
                Manager::s_Instance->fn_80489C98();
                atn::TextAnimation::instance_->fn_800DBC1C();
                mUnk110 = 3;
            } else {
                Manager::s_Instance->fn_80489C98();
                atn::TextAnimation::instance_->fn_800DBC1C();
                mUnk110 = 2;
                mUnk114 = 2;
                mUnk198 = 1;
            }
        }
        if (mUnk110 == 3) {
            atn::SE::Play(sUnk80883078, 1.0f, 0, -1);
            fn_802292AC(0);
            for (int i = 0; i < 4; i++) {
                if (mPlaces[i].mHead != 0) {
                    mPlaces[i].mHead->fn_80227F78(&mLipSync);
                }
            }
            if (GameVoice::instance_ != 0) {
                GameVoice::instance_->fn_803EBAC8(15, 1);
            }
        }
    }
    if (mUnk110 == 1 && atn::TextAnimation::instance_->GetFade() <= -1 && atn::TextAnimation::instance_->fn_800DBCC8()) {
        Manager::s_Instance->fn_80489C98();
        atn::TextAnimation::instance_->fn_800DBC1C();
        mUnk110 = 2;
        mUnk114 = 2;
        mUnk198 = 1;
    }
    if (mUnk110 == 0 && Manager::s_Instance->mSequence != 0 && Manager::s_Instance->mSequence->GetState() == 10) {
        mUnk110 = 1;
    }
    if (mUnk110 == 2) {
        if (mUnk114 == 0) {
            mUnk110 = 3;
        }
        if (mUnk114 > 0) {
            mUnk114--;
        }
    }
}

// 0x8022960C
CharaTask* Dialog::fn_8022960C(const Actor* actor) {
    if (actor == 0 || actor->fn_80012934() == 0) {
        return 0;
    }
    for (int i = 0; i < mHeadNum; i++) {
        if (mHeads[i].mTask != 0 && !mHeads[i].mTask->IsFreezeTask() &&
            mHeads[i].mTask->GetChara() == actor->fn_80012934()) {
            return mHeads[i].mTask;
        }
    }
    return 0;
}

// 0x802296BC
bool Dialog::Query() {
    for (int i = 0; i < mHeadNum; i++) {
        if (mHeads[i].mTask != 0) {
            if (mHeads[i].mTask->IsQueriedTask()) {
                mHeads[i].mTask->SetTaskPause(0);
                mHeads[i].mTask->FreezeTask();
            } else {
                return false;
            }
        }
    }
    if (!mButton->IsQueriedTask()) {
        return false;
    }
    if (mFilter.IsLoading() != 0) {
        return false;
    }
    mButton->FreezeTask();
    mButton->SetLoop(0);
    return true;
}

// 0x802297AC
void Dialog::fn_802297AC() {
    if (!mButton->IsFreezeTask() && mButton->GetTimerStep() < 0.0f && mButton->GetTimer() <= 1.0f) {
        mButton->FreezeTask();
    }
    if (Config::GetInstance() != 0) {
        atn::Vector4 uv = Config::GetInstance()->GetKeyInput().fn_80124C6C(0);
        mButton->SetVariableUv("btnUv", uv);
        mButton->SetVariableUv("btnUvMask", uv);
    }
    fn_80229414();
    atn::TextAnimation::instance_->fn_800D9560();
    if (Config::GetInstance() != 0) {
        Config::GetInstance()->GetKeyInput().fn_80122330(0);
    }
    if (mFilterFrame >= 0) {
        mFilterFrame++;
        if (mFilterFrame <= 30) {
            float rate = MIN(1.0f, mFilterFrame / 30.0f);
            atn::RenderConfig::Dof dof = mDof;
            dof.mEnabled = 1;
            dof.mUnk10 = atn::Lerp(mDof.mUnk10, sUnk8087DBB8, rate);
            dof.mUnk14 = atn::Lerp(mDof.mUnk14, sUnk8087DBBC, rate);
            dof.mUnk18 = atn::Lerp(mDof.mUnk18, sUnk8087DBC0, rate);
            dof.mUnk1C = atn::Lerp(mDof.mUnk1C, sUnk8087DBC4, rate);
            dof.mUnk28 = atn::Lerp(mDof.mUnk28, sUnk8087DBC8, rate);
            // The game reads mUnk28 here too (0x80229974).
            dof.mUnk2C = atn::Lerp(mDof.mUnk28, sUnk8087DBCC, rate);
            atn::RenderConfig::instance_->SetDof(dof);

            atn::RenderConfig::ColorMatrix cm = atn::RenderConfig::instance_->mColorMatrix;
            cm.mEnabled = 1;
            cm.mUnk48 = 1;
            cm.mUnk4C = atn::Lerp(sUnk8087DBD0, sUnk8087DBD4, rate);
            atn::RenderConfig::instance_->SetColorMatrix(cm);
        }
    }
}

// 0x80229AC0
void Dialog::Draw() {
    if (mFilterFrame >= 0) {
        float width = atn::GraphicsDevice::instance_->mWidth;
        float height = atn::GraphicsDevice::instance_->mHeight;
        float rate = MIN(1.0f, mFilterFrame / 30.0f);
        atn::Color color(0.0f, 0.0f, 0.0f, 0.75f * rate);
        atn::DrawHelper::instance_->fn_8005E7F4(0.0f, height - 256.0f, 100.0f, width, 256.0f, 0.0f, 0.0f, 1.0f, 1.0f,
                                                color.ToArgb(), 0, &mFilter);
    }
}

// 0x80229D20
Dialog::~Dialog() {}

// 0x80229DEC
void Dialog::LoopExecute() {}

}  // namespace Event
