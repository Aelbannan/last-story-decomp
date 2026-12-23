#include "NewCampTask.h"

#include <math.h>
#include <string.h>

#include "CharaStatus.h"
#include "CharaTask.h"
#include "Config.h"
#include "CosEditProtector.h"
#include "GameTask.h"
#include "Inventory.h"
#include "MapPartsArea.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "NewCampPartsGmk.h"
#include "NewCampPartsHint.h"
#include "NewCampPartsItem.h"
#include "NewCampPartsMapSelect.h"
#include "NewCampPartsOption.h"
#include "NewCampPartsStatus.h"
#include "NewCampPartsTop.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SetConfig.h"
#include "TownTask.h"
#include "XscaCamera.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/FadeColor.h"
#include "atn/GraphicsDevice.h"
#include "atn/Loader.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/ModelBase.h"
#include "atn/Pad.h"
#include "atn/PostFxManager.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "chr/ControlExtern.h"
#include "db/CharaParam.h"

// Members of the party by chapter, sizeof 0x14. The names are descriptive.
struct PartyMemberTable {
    int mChapter;               // +0x00
    int mUnk04;                 // +0x04
    int mUnk08;                 // +0x08
    unsigned char mMembers[8];  // +0x0C, by player type
};

// Colors of one text of the menu, sizeof 0x64. Line of database/camp/camp_font_conf.csv; the names are those of the debug
// menu.
struct CampFontConf {
    struct Color {
        Color() : mA(0), mR(0), mG(0), mB(0) {}

        int mA;  // +0x00
        int mR;  // +0x04
        int mG;  // +0x08
        int mB;  // +0x0C
    };

    int mUnk00;       // +0x00
    char mName[0x20];  // +0x04
    Color mBase;      // +0x24
    Color mBaseSdw;   // +0x34
    Color mAfter;     // +0x44
    Color mAfterSdw;  // +0x54
};

extern "C" {
const PartyMemberTable* fn_80217D9C(int chapter);

// Creators of the pages.
NewCampPartsTop* fn_8052911C(NewCampTask* parent);
NewCampPartsStatus* fn_805268CC(NewCampTask* parent);
CosEditProtector* fn_801CFD68(NewCampTask* parent);
NewCampPartsHint* fn_80514724(NewCampTask* parent);

int fn_801D0BAC(CosEditProtector* page);               // is a dialog or a list open
int fn_805294E8(NewCampPartsTop* page);                // is a dialog open
void fn_80512C94(NewCampPartsGmk* page, int pageNo);   // starts the effects of a page
void fn_80513024(NewCampPartsGmk* page, int backType, int pageNo);

void fn_80470364(atn::MotionSetRefHolder* holder, const char* name, int a, int b, int c);
float fn_80076FF8(atn::GraphicsDevice* device);  // screen width / height, corrected for 4:3 and 16:9
void fn_8046ECDC(atn::Loader* loader, int arg);
void fn_8036E624(GameTask* game);
// Starts the fade of the screen.
void fn_8037529C(GameTask* game, unsigned int colorStart, unsigned int colorEnd, int start, int hold, int duration);
void fn_800CFBA0(atn::SoundManager* manager, int category, int a, int b, int frame);
void fn_8023A664(atn::EffectManager* manager, int layer);
void fn_8004BF64(atn::Camera* camera, float moveSpeed, float rotateSpeed);  // moves it with the pad
void fn_8008C828(atn::ModelBase* model, int no);
void fn_800A97C4(atn::PostFxManager* manager);
}

static std::vector<CampFontConf> sFontConfs;
static NewCampTask::Member sNoMember;

NewCampTask* NewCampTask::SetTask(atn::Task* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewCampTask(parent);
    }
    return 0;
}

NewCampTask::NewCampTask(atn::Task* parent)
    : atn::Task(parent),
      mUnk5C(0),
      mUnk60(0),
      mUnk454(0),
      mUnk458(0.0f),
      mUnk45C(3.0f),
      mUnk464(0),
      mUnk11F0(0),
      mUnk11F4(0),
      mUnk11F8(0),
      mUnk11FC(40.0f, 0.0f, 210.0f),
      mUnk1208(40.0f, 0.0f, -20.0f),
      mCamAng(atn::math::DegreeToRadian(55.0f)),
      mFreeCamera(0),
      mDispLocId(0),
      mUnk12AC(0),
      mUnk12D0(0.0f),
      mUnk12D4(lbl_807C7030),
      mUnk12E0(lbl_807C7030),
      mUnk12EC(lbl_807C7030),
      mUnk12F8(lbl_807C7030),
      mUnk1304(1),
      mUnk1308(0),
      mUnk133C(0),
      mUnlockMapAll(0),
      mBackType(0),
      mUnk1358(0),
      mInfoOnTime(60),
      mMapLinkDebug(0),
      mCameraSpeed(3.0f),
      mUnk136C(0),
      mCameraOfsAspect43(0.0f, 0.0f, 80.0f) {
    fn_80470364(&mUnk134C, "/preload/camp.pk", 0, 0, 1);
    sFontConfs.clear();
    mUnk1344.VFunc01("database/camp/camp_font_conf.csv");
    mUnk6C.SetAspectRate(fn_80076FF8(atn::GraphicsDevice::GetInstance()));
    if (fn_80076FF8(atn::GraphicsDevice::GetInstance()) < 1.5f) {
        mUnk136C = 1;
        mUnk6C.SetAspectRate(4.0f / 3.0f);
    }
    atn::Vector3 offset = mUnk136C != 0 ? mCameraOfsAspect43 : atn::Vector3(0.0f, 0.0f, 0.0f);
    mUnk6C.SetPosition(mUnk11FC + offset);
    mUnk6C.SetTarget(mUnk1208 + offset);
    mUnk6C.SetAngleOfView(mCamAng);

    mUnk460 = MapTask::SetTask(this, "database/map/ui_campmenu.map");
    mUnk460->SetMapType(6);
    mUnk460->SetTaskPause(1);
    mUnk11D0 = fn_8052911C(this);
    mUnk11D0->SetTaskPause(1);
    mUnk11D4 = fn_805268CC(this);
    mUnk11D4->SetTaskPause(1);
    mUnk11D8 = NewCampPartsMapSelect::SetTask(this);
    mUnk11D8->SetTaskPause(1);
    mUnk11DC = NewCampPartsItem::SetTask(this);
    mUnk11DC->SetTaskPause(1);
    mUnk11E0 = NewCampPartsOption::SetTask(this);
    mUnk11E0->SetTaskPause(1);
    mUnk11E4 = fn_801CFD68(this);
    mUnk11E4->SetTaskPause(1);
    mUnk11EC = NewCampPartsGmk::SetTask(this);
    mUnk11EC->SetTaskPause(1);
    mUnk11E8 = fn_80514724(this);
    mUnk11E8->SetTaskPause(1);
    mUnk1334.VFunc01("database/camp/camp_config.csv");
    mUnk64 = atn::FadeColor::fn_8006A250(this, 0, 0, 0);
    mUnk1360 = -1;
    mUnk12B0.Clear();
}

NewCampTask::~NewCampTask() {}

bool NewCampTask::Query() {
    fn_8046ECDC(atn::Loader::GetInstance(), 0);
    if (mUnk60 == 0) {
        mUnk60 = 1;
    } else if (mUnk60 == 1) {
        mUnk60 = 2;
    } else if (mUnk60 == 2) {
        if (IsChildTaskAllQueried() && !mUnk1334.IsLoading() && !mUnk1344.IsLoading()) {
            mUnk460->SetTaskPause(0);
            mUnk11D0->VFunc05(mUnk460);
            mUnk11D0->SetTaskPause(0);
            mUnk11D4->VFunc05(mUnk460);
            mUnk11D4->SetTaskPause(0);
            mUnk11D8->VFunc05(mUnk460);
            mUnk11D8->SetTaskPause(0);
            mUnk11DC->VFunc05(mUnk460);
            mUnk11DC->SetTaskPause(0);
            mUnk11E0->VFunc05(mUnk460);
            mUnk11E0->SetTaskPause(0);
            mUnk11E4->VFunc05(mUnk460);
            mUnk11E4->SetTaskPause(0);
            mUnk11EC->VFunc05(mUnk460);
            mUnk11EC->SetTaskPause(0);
            mUnk11E8->VFunc05(mUnk460);
            mUnk11E8->SetTaskPause(0);
            fn_8052DEF0(0);
            atn::RenderConfig::GetInstance()->GetGamma().mEnabled = 0;
            mUnk468.fn_8052E1A4();
            atn::RenderConfig::GetInstance()->ResetEffects();
            fn_805303D4();
            fn_805305D4();

            atn::MindowsFolder* folder = mUnk1218.CreateFolder("NewCamp");
            folder->AddBool("FreeCamera", &mFreeCamera, 0, 0);
            folder->AddVector3("CameraOfs(Aspect4:3)", &mCameraOfsAspect43, -1000.0f, 1000.0f, 1.0f, 0, 0);
            folder->AddFloat("CameraSpeed", &mCameraSpeed, 0.0f, 100.0f, 1.0f, 0, 0);
            folder->AddBool("DispLocId", &mDispLocId, 0, 0);
            folder->AddInt("InfoOnTime", &mInfoOnTime, 0, 999999, 1, 0, 0);
            folder->AddRadian("CamAng", &mCamAng, 0.0f, 360.0f, 1.0f, 0, 0);
            folder->AddBool("UnlockMapAll", &mUnlockMapAll, 0, 0);
            folder->AddBool("MapLinkDebug", &mMapLinkDebug, 0, 0);
            folder->AddInt("BackType", &mBackType, 0, 7, 1, 0, 0);
            mUnk11D0->VFunc14(folder);
            mUnk11D4->VFunc14(folder);
            mUnk11D8->VFunc14(folder);
            mUnk11DC->VFunc14(folder);
            mUnk11E0->VFunc14(folder);
            mUnk11E4->VFunc14(folder);
            mUnk11EC->VFunc14(folder);
            mUnk11E8->VFunc14(folder);
            for (int i = 0; i < sFontConfs.size(); i++) {
                CampFontConf& conf = sFontConfs[i];
                atn::MindowsFolder* font = folder->AddFolder(conf.mName);
                atn::MindowsFolder* base = font->AddFolder("base");
                base->AddInt("R", &conf.mBase.mR, 0, 255, 1, 0, 0);
                base->AddInt("G", &conf.mBase.mG, 0, 255, 1, 0, 0);
                base->AddInt("B", &conf.mBase.mB, 0, 255, 1, 0, 0);
                atn::MindowsFolder* baseSdw = font->AddFolder("base_sdw");
                baseSdw->AddInt("A", &conf.mBaseSdw.mA, 0, 255, 1, 0, 0);
                baseSdw->AddInt("R", &conf.mBaseSdw.mR, 0, 255, 1, 0, 0);
                baseSdw->AddInt("G", &conf.mBaseSdw.mG, 0, 255, 1, 0, 0);
                baseSdw->AddInt("B", &conf.mBaseSdw.mB, 0, 255, 1, 0, 0);
                atn::MindowsFolder* after = font->AddFolder("after");
                after->AddInt("R", &conf.mAfter.mR, 0, 255, 1, 0, 0);
                after->AddInt("G", &conf.mAfter.mG, 0, 255, 1, 0, 0);
                after->AddInt("B", &conf.mAfter.mB, 0, 255, 1, 0, 0);
                atn::MindowsFolder* afterSdw = font->AddFolder("after_sdw");
                afterSdw->AddInt("A", &conf.mAfterSdw.mA, 0, 255, 1, 0, 0);
                afterSdw->AddInt("R", &conf.mAfterSdw.mR, 0, 255, 1, 0, 0);
                afterSdw->AddInt("G", &conf.mAfterSdw.mG, 0, 255, 1, 0, 0);
                afterSdw->AddInt("B", &conf.mAfterSdw.mB, 0, 255, 1, 0, 0);
            }
            return true;
        }
    }
    return false;
}

void NewCampTask::LoopExecute() {
    if (mUnk133C != 0) {
        fn_8052CA70();
        mUnk133C = 0;
        if (GameTask::instance_ != 0) {
            fn_8037529C(GameTask::instance_, 0xFFFFFFFF, 0x00FFFFFF, 0, 0, 10);
        }
        mUnk5C = 0;
        return;
    }

    if (fabsf(atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_4, 0)) > 2.0f && mUnk1308 == 0) {
        SetConfig::instance_->mUnk1C = 1;
        mUnk1308 = 15;
    }
    if (mUnk1308 > 0) {
        mUnk1308--;
    }
    if (mUnk1360 != SetConfig::instance_->GetUnk()) {
        fn_80530DB8();
        mUnk1360 = SetConfig::instance_->GetUnk();
    }
    fn_8052D46C();

    int isActive = 1;
    if (lbl_8087F580 != 0 &&
        (lbl_8087F580->mUnk4C != 0 || lbl_8087F580->mUnk54 != 0 || lbl_8087F580->mUnk64 != 0)) {
        isActive = 0;
    }
    if (isActive && mUnk11F8 == 0) {
        if (mUnk464 != 0) {
            mUnk11D0->VFunc13(0);
        }
        switch (mUnk464) {
            case 0:
                mUnk11D0->VFunc09();
                if (mUnk1304 == 0 && mUnk11F4 != 0 && mUnk11F4 != mUnk11D0) {
                    mUnk11F4->VFunc13(0);
                }
                mUnk1304 = 1;
                break;
            case 1:
                mUnk11D4->VFunc09();
                break;
            case 2:
                mUnk11D8->VFunc09();
                break;
            case 4:
                mUnk11DC->VFunc09();
                break;
            case 5:
            case 7:
                mUnk11E4->VFunc09();
                break;
            case 6:
                mUnk11E0->VFunc09();
                break;
            case 8:
                mUnk11E8->VFunc09();
                break;
        }
    }

    if (Config::instance_->mUnk48C.fn_801231D0(0x10) && mUnk11F0->VFunc12() && !fn_801D0BAC(mUnk11E4) &&
        !fn_805294E8(mUnk11D0) && mUnk11D8->mUnk1998 != NewCampPartsMapSelect::STATE_LEAVE && mUnk11D4->mUnk5DC == 0 &&
        mUnk11E8->mUnk138 == 0) {
        fn_80530178();
        fn_8052C9C8();
        if (atn::SoundManager::instance_ != 0) {
            fn_800CFBA0(atn::SoundManager::instance_, 1, 0, 0x20, 30);
            fn_800CFBA0(atn::SoundManager::instance_, 2, 0, 0x20, 15);
        }
    }

    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->fn_8023A614(6);
    }
    if (mUnk1358 != mBackType) {
        fn_80513024(mUnk11EC, mBackType, mUnk464);
    }
    mUnk1358 = mBackType;
}

void NewCampTask::Draw() {
    if (atn::EffectManager::instance_ != 0) {
        fn_8023A664(atn::EffectManager::instance_, 1);
    }
}

void NewCampTask::fn_8052C10C(const OpenOption& option) {
    mUnk5C = 1;
    fn_80117228(31);
    mUnk1224.clear();
    mUnk1268.clear();
    Member member;
    member.mPlayerType = 0;
    member.mChara = PlayerManager::GetInstance()->fn_8054A340(member.mPlayerType);
    mUnk1224.push_back(member);
    mUnk1268.push_back(member);

    const PartyMemberTable* party = fn_80217D9C(GameTask::GetInstance()->GetSceneNo());
    if (party != 0) {
        for (unsigned int i = 1; i < Inventory::PARTY_MAX; i++) {
            int isAway = 0;
            switch (i) {
                case 0:
                    isAway = GameTask::GetInstance()->GetGlobalFlag(292);
                    break;
                case 1:
                    isAway = GameTask::GetInstance()->GetGlobalFlag(293);
                    if (GameTask::GetInstance()->GetSceneNo() <= 109000 &&
                        GameTask::GetInstance()->GetGlobalFlag(1892) < 1) {
                        isAway = 1;
                    }
                    break;
                case 2:
                    isAway = GameTask::GetInstance()->GetGlobalFlag(294);
                    break;
                case 3:
                    isAway = GameTask::GetInstance()->GetGlobalFlag(295);
                    break;
                case 4:
                    isAway = GameTask::GetInstance()->GetGlobalFlag(296);
                    break;
                case 5:
                    isAway = GameTask::GetInstance()->GetGlobalFlag(298);
                    break;
                case 6:
                    isAway = GameTask::GetInstance()->GetGlobalFlag(297);
                    break;
            }
            if (party->mMembers[i] && isAway == 0) {
                member.mPlayerType = i;
                CharaTask* chara = PlayerManager::GetInstance()->FindByKey(i);
                if (chara == 0) {
                    int charaId = db::GetCharaIdFromPlayerType(member.mPlayerType);
                    for (NpcTask* npc = NpcManager::GetInstance()->GetHead(); npc != 0; npc = npc->GetNext()) {
                        if (charaId == npc->GetCharaId() && npc->IsQueriedTask() && !npc->IsFreezeTask()) {
                            chara = npc;
                            break;
                        }
                    }
                } else {
                    CharaStatus* status = chara->GetStatus();
                    Inventory::GetInstance()->GetStatus(member.mPlayerType).fn_8052C668(*status);
                    Inventory::GetInstance()->GetStatus(member.mPlayerType).SetOwner(0);
                    Inventory::GetInstance()->GetStatus(member.mPlayerType).ClearUnk380();
                }
                if (chara != 0 && (!chara->IsQueriedTask() || chara->IsFreezeTask())) {
                    chara = 0;
                }
                member.mChara = chara;
                mUnk1224.push_back(member);
                if (chara != 0) {
                    mUnk1268.push_back(member);
                }
            }
        }
    }

    if (GameTask::GetInstance() != 0) {
        fn_8037529C(GameTask::GetInstance(), 0xFFFFFFFF, 0, 0, 0, 10);
    }
    mUnk48 = option;
    mUnk11D0->VFunc07();
    mUnk11D4->VFunc07();
    mUnk11D8->VFunc07();
    mUnk11DC->VFunc07();
    mUnk11E0->VFunc07();
    mUnk11E4->VFunc07();
    mUnk11EC->VFunc07();
    mUnk11E8->VFunc07();
    mUnk1308 = 0;
    mUnkB1C.fn_8052E1A4();
    mUnk468.fn_8052FA48();

    atn::Vector3 offset = mUnk136C != 0 ? mCameraOfsAspect43 : atn::Vector3(0.0f, 0.0f, 0.0f);
    XscaCamera* anim = fn_805BDCC0(mUnk11D4->GetXsca(), 0);
    mUnk11FC = anim->GetPosition(0.0f);
    mUnk1208 = anim->GetTarget(0.0f);
    mUnk6C.SetPosition(mUnk11FC + offset);
    mUnk6C.SetTarget(mUnk1208 + offset);
    mUnk6C.SetAngleOfView(mCamAng);
    mUnk6C.CalcMatrix();
    atn::RenderManager::GetInstance()->SetCamera(mUnk6C);
    mUnk260 = mUnk6C;
    atn::RenderManager::GetInstance()->fn_8052C6C4();
    atn::RenderManager::GetInstance()->SetUnk558(mUnk260);
    mUnk1310.mEnabled = 1;
    atn::RenderConfig::GetInstance()->SetUnk374(mUnk1310);
    if (mUnk48.mUnk00 != 0) {
        fn_8052DEF0(mUnk48.mUnk00);
    } else {
        fn_80512C94(mUnk11EC, mUnk464);
    }
    fn_80513024(mUnk11EC, mBackType, mUnk464);
    mUnk1360 = SetConfig::GetInstance()->GetUnk();
    fn_80530DB8();
    fn_800A97C4(atn::PostFxManager::GetInstance());
}

void NewCampTask::fn_8052C9C8() {
    if (mUnk133C == 0) {
        if (GameTask::instance_ != 0) {
            GameTask::instance_->mUnk563C = 18;
        }
        mUnk133C = 1;
        fn_80117228(32);
    } else {
        fn_8052CA70();
        mUnk133C = 0;
        if (GameTask::instance_ != 0) {
            fn_8037529C(GameTask::instance_, 0xFFFFFFFF, 0x00FFFFFF, 0, 0, 10);
        }
    }
    mUnk5C = 0;
}

void NewCampTask::fn_8052CA70() {
    if (GameTask::instance_ != 0) {
        fn_8036E624(GameTask::instance_);
    }
    mUnkB1C.fn_8052FA48();
    mUnk11D0->VFunc08();
    mUnk11D4->VFunc08();
    mUnk11D8->VFunc08();
    mUnk11DC->VFunc08();
    mUnk11E0->VFunc08();
    mUnk11E4->VFunc08();
    mUnk11EC->VFunc08();
    mUnk11E8->VFunc08();
    mUnk1310.mEnabled = 0;
    atn::RenderConfig::instance_->SetUnk374(mUnk1310);
    atn::RenderConfig::MotionBlur effect = atn::RenderConfig::instance_->GetMotionBlur();
    effect.mUnk00 = 0;
    atn::RenderConfig::instance_->SetMotionBlur(effect);
    atn::RenderManager::instance_->mUnk554 = 0;
    fn_800A97C4(lbl_8087EF8C);
    if (mUnk1340.fn_800CB58C()) {
        mUnk1340.Stop(10, 0);
    }
    mUnk5C = 0;
}

void NewCampTask::fn_8052D46C() {
    atn::Camera camera(mUnk260);
    atn::Vector3 first = mUnk260.GetDirection();
    atn::Vector3 direction = mUnk6C.GetDirection();
    direction = direction + first;
    direction.fn_800F7FF0();
    direction = direction + first;
    direction.fn_800F7FF0();
    direction += camera.GetPosition();
    camera.SetTarget(direction);
    camera.CalcMatrix();
    atn::RenderManager::GetInstance()->SetUnk558(camera);

    atn::RenderConfig::MotionBlur effect = atn::RenderConfig::GetInstance()->GetMotionBlur();
    effect.mUnk00 = 0;
    atn::RenderConfig::GetInstance()->SetMotionBlur(effect);

    atn::Vector3 offset = mUnk136C != 0 ? mCameraOfsAspect43 : atn::Vector3(0.0f, 0.0f, 0.0f);
    atn::Pad* pad = atn::Pad::GetInstance();
    if (mFreeCamera != 0) {
        fn_8004BF64(&mUnk6C, 3.0f, 3.0f);
        mUnk11FC = mUnk6C.GetPosition();
        mUnk1208 = mUnk6C.GetTarget();
    } else {
        if (mUnk12AC == 1) {
            mUnk12D0 = atn::Lerp(mUnk12D0, 1.0f, 0.3f);
            mUnk12EC = mUnk12B0.GetPosition(mUnk12D0);
            mUnk12F8 = mUnk12B0.GetPosition(mUnk12D0);
        } else {
            mUnk12EC = atn::Lerp(mUnk12EC, mUnk12D4, 0.3f);
            mUnk12F8 = atn::Lerp(mUnk12F8, mUnk12E0, 0.3f);
        }
        if (mUnk11F8 == 0) {
            atn::Vector3 pageOffset = mUnk136C != 0 && mUnk11F0 != 0 ? mUnk11F0->GetUnk64() : lbl_807C7030;
            pageOffset += mUnk136C == 0 && mUnk11F0 != 0 ? mUnk11F0->GetUnk70() : lbl_807C7030;
            mUnk6C.SetPosition(mUnk11FC + mUnk12EC + offset + pageOffset);
            mUnk6C.SetTarget(mUnk1208 + mUnk12F8 + offset + pageOffset);
        } else if (mUnk11F8 == 1 && mUnk454 != 0) {
            mUnk458 += mUnk45C;
            XscaCamera* anim = fn_805BDCC0(mUnk454, 0);
            mUnk11FC = anim->GetPosition(mUnk458);
            mUnk1208 = anim->GetTarget(mUnk458);
            atn::Vector3 pageOffset = mUnk136C != 0 && mUnk11F0 != 0 ? mUnk11F0->GetUnk64() : lbl_807C7030;
            atn::Vector3 lastOffset = mUnk136C != 0 && mUnk11F4 != 0 ? mUnk11F4->GetUnk64() : lbl_807C7030;
            pageOffset += mUnk136C == 0 && mUnk11F0 != 0 ? mUnk11F0->GetUnk70() : lbl_807C7030;
            lastOffset += mUnk136C == 0 && mUnk11F4 != 0 ? mUnk11F4->GetUnk70() : lbl_807C7030;
            atn::Vector3 moveOffset = atn::Lerp(lastOffset, pageOffset, mUnk458 / anim->GetLength());
            mUnk6C.SetPosition(mUnk11FC + mUnk12EC + offset + moveOffset);
            mUnk6C.SetTarget(mUnk1208 + mUnk12F8 + offset + moveOffset);
            if (mUnk458 > anim->GetLength() || mUnk458 < 0.0f) {
                mUnk11F8 = 0;
            }
            int isMoving = 0;
            if (mUnk45C > 0.0f) {
                if (mUnk458 < anim->GetLength() - 5.0f) {
                    isMoving = 1;
                }
            } else if (mUnk45C < 0.0f) {
                if (mUnk458 > 5.0f) {
                    isMoving = 1;
                }
            }
            if (isMoving) {
                atn::RenderConfig::MotionBlur effect = atn::RenderConfig::GetInstance()->GetMotionBlur();
                effect.mUnk00 = 0;
                atn::RenderConfig::GetInstance()->SetMotionBlur(effect);
            }
        }
    }

    if (mUnk1340.fn_800CB58C() && fn_8052DED8()) {
        mUnk1340.Stop(20, 0);
    }
    mUnk6C.SetAngleOfView(mCamAng);
    mUnk6C.CalcMatrix();
    atn::RenderManager::GetInstance()->SetCamera(mUnk6C);
}

void NewCampTask::fn_8052DEF0(int page) {
    int lastPage = mUnk464;
    int isTop = 0;
    mUnk11F4 = mUnk11F0;
    mUnk464 = page;
    switch (page) {
        case 0:
            isTop = 1;
            mUnk11F0 = mUnk11D0;
            break;
        case 1:
            GameTask::instance_->fn_803750E4(326);
            mUnk11F0 = mUnk11D4;
            break;
        case 2:
            GameTask::instance_->fn_803750E4(236);
            if (TownTask::instance_ != 0) {
                GameTask::instance_->fn_803750E4(442);
            }
            mUnk11F0 = mUnk11D8;
            break;
        case 4:
            mUnk11F0 = mUnk11DC;
            break;
        case 5:
            mUnk11F0 = mUnk11E4;
            mUnk11E4->mUnk1E0 = 0;
            break;
        case 7:
            mUnk11F0 = mUnk11E4;
            mUnk11E4->mUnk1E0 = 1;
            break;
        case 6:
            mUnk11F0 = mUnk11E0;
            break;
        case 8:
            mUnk11F0 = mUnk11E8;
            break;
    }
    mUnk11F0->VFunc10();
    if (mUnk464 != 6 && mUnk464 != 1) {
        mUnk11F0->VFunc13(1);
    }
    if (lastPage == 0 && mUnk464 != 0) {
        mUnk1340 = fn_80117228(7);
    }
    if (isTop) {
        if (mUnk11F4 != 0) {
            mUnk11F8 = 1;
            mUnk454 = mUnk11F4->GetXsca();
            mUnk458 = fn_805BDCC0(mUnk11F4->GetXsca(), 0)->GetLength();
            mUnk45C = -mCameraSpeed;
        } else {
            mUnk11F8 = 0;
            mUnk11FC = fn_805BDCC0(mUnk11D4->GetXsca(), 0)->GetPosition(0.0f);
            mUnk1208 = fn_805BDCC0(mUnk11D4->GetXsca(), 0)->GetTarget(0.0f);
        }
    } else {
        mUnk11F8 = 1;
        mUnk454 = mUnk11F0->GetXsca();
        mUnk458 = 0.0f;
        mUnk45C = mCameraSpeed;
    }
    if (mUnk5C != 0) {
        fn_80512C94(mUnk11EC, mUnk464);
    }
    mUnk1304 = 0;
}

void NewCampTask::Unk468::fn_8052E1A4() {
    mScene = *atn::RenderManager::instance_->fn_800C16B4();
    mCamera = atn::RenderManager::instance_->mCamera;
    mShadow = atn::RenderConfig::instance_->mShadow;
    mClearColor = atn::RenderConfig::instance_->mClearColor;
    mBloom = atn::RenderConfig::instance_->mBloom;
    mDof = atn::RenderConfig::instance_->mDof;
    mColorMatrix = atn::RenderConfig::instance_->mColorMatrix;
    mGamma = atn::RenderConfig::instance_->mGamma;
}

void NewCampTask::Unk468::fn_8052FA48() {
    *atn::RenderManager::instance_->fn_800C16B4() = mScene;
    atn::RenderManager::instance_->SetCamera(mCamera);
    atn::RenderConfig::instance_->SetClearColor(mClearColor);
    atn::RenderConfig::instance_->SetDof(mDof);
    atn::RenderConfig::instance_->SetBloom(mBloom);
    atn::RenderConfig::instance_->SetShadowParams(mShadow);
    atn::RenderConfig::instance_->SetColorMatrix(mColorMatrix);
    atn::RenderConfig::instance_->SetGamma(mGamma);
}

void NewCampTask::fn_80530178() {
    mUnk11F8 = 0;
    mUnk11FC = atn::Vector3(40.0f, 0.0f, 210.0f);
    mUnk1208 = atn::Vector3(40.0f, 0.0f, -20.0f);
    mCamAng = atn::math::DegreeToRadian(55.0f);
    mUnk458 = 0.0f;
    mUnk45C = mCameraSpeed;
    mFreeCamera = 0;
    mDispLocId = 0;
    mUnk11F0 = 0;
    mUnk12EC = lbl_807C7030;
    mUnk12F8 = lbl_807C7030;
    mUnk12D4 = lbl_807C7030;
    mUnk12E0 = lbl_807C7030;
    atn::Vector3 offset = mUnk136C != 0 ? mCameraOfsAspect43 : atn::Vector3(0.0f, 0.0f, 0.0f);
    mUnk6C.SetPosition(mUnk11FC + offset);
    mUnk6C.SetTarget(mUnk1208 + offset);
    mUnk6C.SetAngleOfView(mCamAng);
    fn_8052DEF0(0);
}

void NewCampTask::fn_80530330(atn::Vector3 a, atn::Vector3 b) {
    mUnk12AC = 0;
    mUnk12B0.Clear();
    mUnk12D4 = a;
    mUnk12E0 = b;
}

const NewCampTask::Member& NewCampTask::fn_80530388(int playerType) const {
    for (unsigned int i = 0; i < mUnk1224.size(); i++) {
        if (playerType == mUnk1224[i].mPlayerType) {
            return mUnk1224[i];
        }
    }
    return sNoMember;
}

void NewCampTask::fn_805303D4() {
    atn::Csv csv;
    mUnk1310 = atn::RenderConfig::instance_->mUnk374;
    csv.SetData(mUnk1334.GetBuffer(), mUnk1334.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "angle") == 0) {
            mUnk1310.mAngle = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "color") == 0) {
            mUnk1310.mColor.r = atn::atof(csv.GetNextCell());
            mUnk1310.mColor.g = atn::atof(csv.GetNextCell());
            mUnk1310.mColor.b = atn::atof(csv.GetNextCell());
            mUnk1310.mColor.a = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "scale") == 0) {
            mUnk1310.mScale = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "zoom") == 0) {
            mUnk1310.mZoom = atn::atof(csv.GetNextCell());
        }
    } while (csv.NextLine());
    mUnk1334.Release();
}

void NewCampTask::fn_805305D4() {
    atn::Csv csv;
    csv.SetData(mUnk1344.GetBuffer(), mUnk1344.GetSize());
    CampFontConf conf;
    do {
        const char* cell = csv.GetNextCell();
        if (*cell != '\0' && *cell != ';') {
            strcpy(conf.mName, cell);
            conf.mUnk00 = atn::atoi(csv.GetNextCell());
            conf.mBase.mA = atn::atoi(csv.GetNextCell());
            conf.mBase.mR = atn::atoi(csv.GetNextCell());
            conf.mBase.mG = atn::atoi(csv.GetNextCell());
            conf.mBase.mB = atn::atoi(csv.GetNextCell());
            conf.mBaseSdw.mA = atn::atoi(csv.GetNextCell());
            conf.mBaseSdw.mR = atn::atoi(csv.GetNextCell());
            conf.mBaseSdw.mG = atn::atoi(csv.GetNextCell());
            conf.mBaseSdw.mB = atn::atoi(csv.GetNextCell());
            conf.mAfter.mA = atn::atoi(csv.GetNextCell());
            conf.mAfter.mR = atn::atoi(csv.GetNextCell());
            conf.mAfter.mG = atn::atoi(csv.GetNextCell());
            conf.mAfter.mB = atn::atoi(csv.GetNextCell());
            conf.mAfterSdw.mA = atn::atoi(csv.GetNextCell());
            conf.mAfterSdw.mR = atn::atoi(csv.GetNextCell());
            conf.mAfterSdw.mG = atn::atoi(csv.GetNextCell());
            conf.mAfterSdw.mB = atn::atoi(csv.GetNextCell());
            sFontConfs.push_back(conf);
        }
    } while (csv.NextLine());
    mUnk1344.Release();
}

void NewCampTask::fn_80530CD4(int frame) {
    mUnk64->mTime = 0;
    mUnk64->mStart = 0;
    mUnk64->mDuration = frame;
    mUnk64->mHold = 999999;
    mUnk64->mColorStart = 0;
    mUnk64->mColorEnd = 0xFF000000;
    mUnk64->mDepth = -100000.0f;
    mUnk64->mActive = 1;
    mUnk68 = 1;
}

void NewCampTask::fn_80530D34(int frame) {
    mUnk64->mTime = 0;
    mUnk64->mStart = 0;
    mUnk64->mDuration = frame;
    mUnk64->mHold = 0;
    mUnk64->mColorStart = 0xFF000000;
    mUnk64->mColorEnd = 0;
    mUnk64->mDepth = -100000.0f;
    mUnk64->mActive = 1;
    mUnk68 = 0;
}

void NewCampTask::fn_80530D8C(int no, atn::ModelBase* model) {
    if (model == 0) {
        return;
    }
    if (no < 0) {
        return;
    }
    if (no < 3) {
        fn_8008C828(model, 0);
    }
}

void NewCampTask::fn_80530DB8() {
    mBackType = 0;
    mUnk1358 = 0;
    fn_80513024(mUnk11EC, mBackType, mUnk464);
    mUnk11D0->VFunc15();
    mUnk11D4->VFunc15();
    mUnk11D8->VFunc15();
    mUnk11DC->VFunc15();
    mUnk11E0->VFunc15();
    mUnk11E4->VFunc15();
    mUnk11E8->VFunc15();
    mUnk11D0->VFunc16();
    mUnk11D4->VFunc16();
    mUnk11D8->VFunc16();
    mUnk11DC->VFunc16();
    mUnk11E0->VFunc16();
    mUnk11E4->VFunc16();
    mUnk11E8->VFunc16();
    mUnk460->GetCurrentArea()->mAreas[0]->mScene.mFog.mColor =
        atn::Color(174.0f / 255.0f, 185.0f / 255.0f, 196.0f / 255.0f, 1.0f);
}
