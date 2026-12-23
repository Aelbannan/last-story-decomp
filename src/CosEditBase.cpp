#include "CosEditBase.h"

#include <stdio.h>
#include <string.h>

#include "BattleTask.h"
#include "ChaseManager.h"
#include "CostumeEditChara.h"
#include "EnemyManager.h"
#include "Inventory.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "Protector.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/GraphicsDevice.h"
#include "atn/Loader.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"

extern "C" {
void fn_8046ECDC(atn::Loader* loader, int a);
float fn_80076FF8(atn::GraphicsDevice* device);  // screen width / height, corrected for 4:3 and 16:9
}

static const atn::Vector3 lbl_807C7CB8(17.0f, 17.0f, 17.0f);  // scale of a character
static const atn::Vector3 lbl_807C7CC4(1200.0f, -280.0f, -420.0f);
static const atn::Vector3 lbl_807C7CD0(-110.0f, -60.0f, 150.0f);
static const atn::Vector3 lbl_807C7CDC(-110.0f, 65.0f, 150.0f);
static const atn::Vector3 lbl_807C7CE8(-85.0f, 0.0f, 0.0f);
// Places of the characters: the one before, the current one and the next one.
static const atn::Vector3 lbl_807C7CF4 = lbl_807C7CC4 + atn::Vector3(-700.0f, 0.0f, 100.0f);
static const atn::Vector3 lbl_807C7D00 = lbl_807C7CC4;
static const atn::Vector3 lbl_807C7D0C = lbl_807C7CC4 + atn::Vector3(700.0f, 0.0f, 100.0f);

// Its own copy is not in the game, only its empty string in front of the ones of the constructor. The other pages
// have this function at the same place.
CosEditBase* CosEditBase::SetTask(NewCampTask* parent) {
    if (parent == 0) {
        return 0;
    }
    return new (MEMORY_TAG_1, "", "", 0) CosEditBase(parent);
}

// 0x801CCE50
CosEditBase::CosEditBase(NewCampTask* parent)
    : NewCampPartsBase(parent), mUnkD4(0), mUnkD8(0), mUnkDC(0), mUnkE0(0.0f), mUnkE4(0.0f), mUnkE8(0), mUnkEC(0),
      mUnkF0(0), mUnkF4(0), mUnkF8(0.0f), mUnkFC(0), mUnk100(0), mUnk104(0), mUnk1E0(0), mUnk1E4(0), mUnk1E8(0),
      mUnk1EC(0), mUnk1F0(0), mUnk1F4(0), mUnk414(fn_80076FF8(atn::GraphicsDevice::instance_)),
      mUnk418(0.69813168f), mUnk41C(1), mUnk424(0.23f), mUnk430(-90.0f, 210.0f, 450.0f),
      mUnk43C(-90.0f, 210.0f, 400.0f), mUnk448(-110.0f, 190.0f, 450.0f), mUnk454(-110.0f, 190.0f, 350.0f),
      mUnk46C(0.0f, 0.0f, 0.0f), mUnkA8C(-1), mUnkA98(0), mUnkA9C(0.0f), mUnkAA4(0.4f), mCharaUpperOfs(lbl_807C7CD0),
      mCharaLowerOfs(lbl_807C7CDC), mCharaZoomOfs(lbl_807C7CE8) {
    mUnk484.clear();
    mUnkA88 = 0;
    mUnkA90 = 0;
    mUnkA94 = 0;
    mUnk1F8 = 0;
    mUnk1FC = 0;
    mUnk200 = 0;
    mUnk204 = 0;
    for (int i = 0; i < 13; i++) {
        mUnk108[0].mUnk00[i] = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_list.d2a", 1);
        mUnk108[0].mUnk00[i]->SetTaskPause(1);
        mUnk108[1].mUnk00[i] = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_list.d2a", 1);
        mUnk108[1].mUnk00[i]->SetTaskPause(1);
        mUnk108[2].mUnk00[i] = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_parts_list.d2a", 1);
        mUnk108[2].mUnk00[i]->SetTaskPause(1);
    }
    mUnk108[0].mUnk34 = atn::D3Anime::SetTask(this, "data/d2anime/equip_list_base.d2a", 1);
    mUnk108[0].mUnk34->SetTaskPause(1);
    mUnk108[1].mUnk34 = atn::D3Anime::SetTask(this, "data/d2anime/equip_color_list_base.d2a", 1);
    mUnk108[1].mUnk34->SetTaskPause(1);
    mUnk108[2].mUnk34 = atn::D3Anime::SetTask(this, "data/d2anime/equip_parts_list_base.d2a", 1);
    mUnk108[2].mUnk34->SetTaskPause(1);
    for (int i = 0; i < 3; i++) {
        mUnk108[i].mUnk38 = atn::D3AnimeInstance::SetTask(this, "scroll_bar.d2a", 1);
        mUnk108[i].mUnk38->SetTaskPause(1);
    }
    mUnk108[0].mUnk44 = 10;
    mUnk108[1].mUnk44 = 10;
}

// 0x801CD184
CosEditBase::~CosEditBase() {}

// Inlined in 0x801CD210; the name is descriptive.
inline void CosEditBase::ShowCharas() {
    if (mUnkF0 != 0 && (mUnkD4 == 0 || mUnkD4->IsQueriedTask()) && (mUnkD8 == 0 || mUnkD8->IsQueriedTask()) &&
        (mUnkDC == 0 || mUnkDC->IsQueriedTask())) {
        if (mUnkD4 != 0) {
            mUnkD4->fn_801E9218(atn::Vector3(0.0f, mUnkE0, 0.0f), lbl_807C7CB8);
        }
        if (mUnkD8 != 0) {
            mUnkD8->fn_801E9218(atn::Vector3(0.0f, mUnkE0, 0.0f), lbl_807C7CB8);
        }
        if (mUnkDC != 0) {
            mUnkDC->fn_801E9218(atn::Vector3(0.0f, mUnkE0, 0.0f), lbl_807C7CB8);
        }
        mUnkF0 = 0;
    }
}

// 0x801CD210
void CosEditBase::LoopExecute() {
    VFunc06();
    if (mUnk484.size() != 0) {
        fn_8046ECDC(atn::Loader::sInstance, 0);
        mUnkA88 = 3;
        int isLoading = 0;
        for (unsigned int i = 0; i < mUnk484.size(); i++) {
            if (mUnk484[i].mUnk00 == 0) {
                if (mUnk484[i].mUnk04->IsLoading()) {
                    isLoading = 1;
                    break;
                }
            } else if (mUnk484[i].mUnk00 == 1) {
                if (mUnk484[i].mUnk08->IsLoadingArms()) {
                    isLoading = 1;
                    break;
                }
            }
        }
        if (!isLoading) {
            for (unsigned int i = 0; i < mUnk484.size(); i++) {
                if (mUnk484[i].mUnk00 == 0) {
                    mUnk484[i].mUnk04->CreateMatrixMap();
                    mUnk484[i].mUnk08->SetProtector(mUnk484[i].mUnk04->mKind, mUnk484[i].mUnk04);
                    mUnk484[i].mUnk04->fn_805659B8();
                    if (BattleTask::instance_ != 0) {
                        mUnk484[i].mUnk08->GetStatus()->fn_8013407C();
                        BattleTask::instance_->fn_8010C00C(mUnk484[i].mUnk08);
                    }
                    mUnk484[i].mUnk08->GetStatus()->CalcBaseParam();
                    if (mUnk484[i].mUnk08->mUnk674 < 0 &&
                        (ChaseManager::sInstance == 0 || ChaseManager::sInstance->GetState() == ChaseManager::STATE_0)) {
                        mUnk484[i].mUnk08->GetStatus()->ResetHpMp();
                    }
                }
            }
            mUnk484.clear();
            if (mUnkA98 == 1) {
                mUnkA98 = 2;
                mUnkA9C = 15.0f;
            }
            atn::Loader::sInstance->fn_8046EED8();
            if (mUnkA8C >= 0) {
                fn_80117228(mUnkA8C);
                mUnkA8C = -1;
            }
        }
    } else {
        mUnkA88--;
        if (mUnkA88 < 0) {
            mUnkA88 = 0;
        }
    }

    int isShown = mUnkA98 == 1 ? 0 : mUnkA98 != 2;
    if (!isShown) {
        if (mUnkA98 == 2) {
            mUnkA9C -= 1.0f;
            if (mUnkA9C < 0.0f) {
                mUnkA98 = 0;
            }
        }
        return;
    }
    ShowCharas();
    fn_801CD648();
}

// 0x801CD5A4
void CosEditBase::VFunc06() {
    if (!mUnk96) {
        return;
    }
    int isLoaded = 1;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->IsLoading()) {
            isLoaded = 0;
            break;
        }
    }
    if (isLoaded) {
        VFunc16();
        mUnk96 = false;
    }
}

// 0x801CD644
void CosEditBase::VFunc24() {}

// 0x801CD648
void CosEditBase::fn_801CD648() {
    if (mUnkF8 > 0.0f) {
        mUnkF8 = mUnkF8 - 0.1f > 0.0f ? mUnkF8 - 0.1f : 0.0f;
    } else if (mUnkF8 < 0.0f) {
        mUnkF8 = mUnkF8 + 0.1f < 0.0f ? mUnkF8 + 0.1f : 0.0f;
    }

    atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->GetMotionBlur();
    blur.mUnk00 = 0;
    if (mUnkF4 != 0) {
        blur.mUnk00 = 1;
        mUnkE0 = 0.0f;
        mUnkE4 = 0.0f;
        int isReady = 1;
        if (mUnkD4 != 0 && !mUnkD4->fn_801E91B4()) {
            isReady = 0;
        }
        if (mUnkD8 != 0 && !mUnkD8->fn_801E91B4()) {
            isReady = 0;
        }
        if (mUnkDC != 0 && !mUnkDC->fn_801E91B4()) {
            isReady = 0;
        }
        if (isReady) {
            fn_801CE148(mUnk104);
            blur.mUnk00 = 0;
            mUnkF4 = 0;
        }
        if (mUnkD4 != 0) {
            mUnkD4->mUnk478 = 1;
        }
        if (mUnkD8 != 0) {
            mUnkD8->mUnk478 = 1;
        }
        if (mUnkDC != 0) {
            mUnkDC->mUnk478 = 1;
        }
    } else {
        if (mUnkD4 != 0) {
            if (fn_8050FD24() && mUnk48->mUnk458 >= 25.0f) {
                mUnkD4->mUnk478 = 1;
            } else {
                mUnkD4->mUnk478 = 0;
            }
        }
        if (mUnkD8 != 0) {
            mUnkD8->mUnk478 = 0;
        }
        if (mUnkDC != 0) {
            mUnkDC->mUnk478 = 0;
        }
    }
    atn::RenderConfig::instance_->SetMotionBlur(blur);

    if (mUnkD4 == 0) {
        return;
    }
    if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_9)) {
        mUnkE0 -= 1.57079637f;
        if (mUnkE0 <= -6.28318548f) {
            mUnkE0 += 6.28318548f;
            mUnkE4 += 6.28318548f;
        }
    }
    atn::Vector3 rotation(0.0f, mUnkE4 + 0.2f * (mUnkE0 - mUnkE4), 0.0f);
    mUnkE4 = rotation.y;
    mUnkD4->fn_801E91A0(rotation);
    mUnkD4->SetUnk4A0(mUnk478);
    if (mUnkD8 != 0) {
        mUnkD8->fn_801E91A0(rotation);
        mUnkD8->SetUnk4A0(mUnk478);
    }
    if (mUnkDC != 0) {
        mUnkDC->fn_801E91A0(rotation);
        mUnkDC->SetUnk4A0(mUnk478);
    }
}

// 0x801CDA00
void CosEditBase::fn_801CDA00(Unk108* anime) {
    if (anime->mUnk34 != 0) {
        anime->mUnk34->SetVisible(0);
    }
    if (anime->mUnk38 != 0) {
        anime->mUnk38->SetVisible(0);
    }
    for (int i = 0; i < 13; i++) {
        if (anime->mUnk00[i] != 0) {
            anime->mUnk00[i]->SetVisible(0);
        }
    }
    if (anime != 0 && anime->mUnk3C >= 0 && anime->mUnk40 >= 0) {
        LayoutPart* part = &mUnk50[anime->mUnk3C];
        atn::D3Anime* base = anime->mUnk34;
        if (base != 0 && base->GetModel() != 0) {
            char name[0x40];
            atn::D2ARect rect;
            atn::D3AnimeInstance* scrollBar = anime->mUnk38;
            base->SetVisible(1);
            fn_8051125C(part, base, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
            if (scrollBar != 0) {
                scrollBar->SetVisible(1);
                fn_805112AC(part, scrollBar, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                if (scrollBar->GetModel() != 0) {
                    sprintf(name, "scroll_point");
                    rect = base->GetModel()->GetRect(name);
                    scrollBar->GetModel()->SetVariableRect("basePos", rect);
                }
            }
            for (int i = 0; i < 13; i++) {
                if (i < anime->mUnk44) {
                    atn::D3AnimeInstance* item = anime->mUnk00[i];
                    item->SetVisible(1);
                    fn_805112AC(part, item, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                    if (item->GetModel() != 0) {
                        sprintf(name, "camp_list%d", i + 1);
                        rect = base->GetModel()->GetRect(name);
                        item->GetModel()->SetVariableRect("base_point", rect);
                    }
                }
            }
        }
    }
}

// 0x801CDD2C
void CosEditBase::Draw() {
    VFunc23();
    for (int i = 0; i < 3; i++) {
        fn_801CDA00(&mUnk108[i]);
    }
}

// 0x801CDD98
void CosEditBase::VFunc23() {}

// 0x801CDD9C
NewCampTask::Member* CosEditBase::fn_801CDD9C(int move) {
    if (mUnkD4 == 0) {
        return 0;
    }
    int num;
    if (mUnk1E0 == 0) {
        num = mUnk48->mUnk1224.size();
    } else {
        num = mUnk48->mUnk1268.size();
    }
    int index = mUnk100 + move;
    if (index < 0) {
        index = num - 1;
    }
    if (index >= num) {
        index = 0;
    }
    NewCampTask::Member* member;
    if (mUnk1E0 == 0) {
        member = &mUnk48->mUnk1224[index];
    } else {
        member = &mUnk48->mUnk1268[index];
    }
    return member;
}

// 0x801CDE14
void CosEditBase::fn_801CDE14(NewCampTask::Member* chara, int move) {
    if (mUnkD4 == 0) {
        return;
    }
    mUnk104 = chara;
    if (move > 0) {
        if (mUnkD8 != 0 && mUnkD8->GetPlayerType() == chara->mPlayerType) {
            mUnkD4->fn_801E92D4(lbl_807C7D00, lbl_807C7CF4);
            mUnkD8->fn_801E92D4(lbl_807C7D0C, lbl_807C7D00);
        } else if (mUnkDC != 0 && mUnkDC->GetPlayerType() == chara->mPlayerType) {
            CostumeEditChara* next = mUnkD8;
            mUnkD8 = mUnkDC;
            mUnkDC = next;
            mUnkD4->fn_801E92D4(lbl_807C7D00, lbl_807C7CF4);
            mUnkD8->fn_801E92D4(lbl_807C7D0C, lbl_807C7D00);
        }
        mUnkF4 = 1;
        mUnkF8 = 1.0f;
        VFunc25();
    } else {
        if (mUnkD8 != 0 && mUnkD8->GetPlayerType() == chara->mPlayerType) {
            CostumeEditChara* next = mUnkD8;
            mUnkD8 = mUnkDC;
            mUnkDC = next;
            mUnkD4->fn_801E92D4(lbl_807C7D00, lbl_807C7D0C);
            mUnkDC->fn_801E92D4(lbl_807C7CF4, lbl_807C7D00);
        } else if (mUnkDC != 0 && mUnkDC->GetPlayerType() == chara->mPlayerType) {
            mUnkD4->fn_801E92D4(lbl_807C7D00, lbl_807C7D0C);
            mUnkDC->fn_801E92D4(lbl_807C7CF4, lbl_807C7D00);
        }
        mUnkF4 = -1;
        mUnkF8 = -1.0f;
        VFunc25();
    }

    int num = mUnk1E0 == 0 ? mUnk48->mUnk1224.size() : mUnk48->mUnk1268.size();
    mUnk100 += mUnkF4;
    if (mUnk100 < 0) {
        mUnk100 = num - 1;
    }
    if (mUnk100 >= num) {
        mUnk100 = 0;
    }
}

// 0x801CE144
void CosEditBase::VFunc25() {}

// 0x801CE148
void CosEditBase::fn_801CE148(NewCampTask::Member* chara) {
    if (mUnk484.size() != 0) {
        for (unsigned int i = 0; i < mUnk484.size(); i++) {
            if (mUnk484[i].mUnk04 != 0) {
                delete mUnk484[i].mUnk04;
            }
        }
        mUnk484.clear();
        mUnkA88 = 0;
    }

    if (mUnkD4 == 0) {
        mUnkD4 = CostumeEditChara::fn_801E7FF8(this, chara->mChara, chara->mPlayerType);
        mUnkD4->SetTaskPause(1);
        mUnkD4->fn_801E917C(lbl_807C7D00);
        mUnkD4->mUnk478 = 0;
        NewCampTask::Member* next = fn_801CDD9C(1);
        NewCampTask::Member* previous = fn_801CDD9C(-1);
        if (previous != chara) {
            mUnkDC = CostumeEditChara::fn_801E7FF8(this, previous->mChara, previous->mPlayerType);
            mUnkDC->SetTaskPause(1);
            mUnkDC->fn_801E917C(lbl_807C7CF4);
            mUnkDC->mUnk478 = 0;
        }
        if (next != chara && previous != next) {
            mUnkD8 = CostumeEditChara::fn_801E7FF8(this, next->mChara, next->mPlayerType);
            mUnkD8->SetTaskPause(1);
            mUnkD8->fn_801E917C(lbl_807C7D0C);
            mUnkD8->mUnk478 = 0;
        }
    } else if (mUnkD8 != 0 && mUnkD8->GetPlayerType() == chara->mPlayerType) {
        if (mUnkDC != 0) {
            mUnkDC->fn_801E9164();
            mUnkDC->DeleteTask();
            mUnkDC = 0;
        }
        mUnkDC = mUnkD4;
        mUnkD4 = mUnkD8;
        NewCampTask::Member* next = fn_801CDD9C(1);
        if (next == 0) {
            next = &mUnk48->mUnk1268[0];
        }
        if (next->mPlayerType == mUnkDC->GetPlayerType()) {
            mUnkD8 = 0;
        } else {
            mUnkD8 = CostumeEditChara::fn_801E7FF8(this, next->mChara, next->mPlayerType);
            mUnkD8->SetTaskPause(1);
            mUnkD8->SetUnk488(lbl_807C7D0C);
            mUnkD8->fn_801E9168(lbl_807C7D0C);
        }
        VFunc25();
    } else if (mUnkDC != 0 && mUnkDC->GetPlayerType() == chara->mPlayerType) {
        if (mUnkD8 != 0) {
            mUnkD8->fn_801E9164();
            mUnkD8->DeleteTask();
            mUnkD8 = 0;
        }
        mUnkD8 = mUnkD4;
        mUnkD4 = mUnkDC;
        NewCampTask::Member* previous = fn_801CDD9C(-1);
        if (previous->mPlayerType == mUnkD8->GetPlayerType()) {
            mUnkDC = 0;
        } else {
            mUnkDC = CostumeEditChara::fn_801E7FF8(this, previous->mChara, previous->mPlayerType);
            mUnkDC->SetTaskPause(1);
            mUnkDC->SetUnk488(lbl_807C7CF4);
            mUnkDC->fn_801E9168(lbl_807C7CF4);
        }
        VFunc25();
    }
    mUnkF0 = 1;
}

// 0x801CE4CC
int CosEditBase::fn_801CE4CC() {
    if (mUnkD4 != 0 && mUnkD4->mUnk48 != 0 && mUnkD4->mUnk48->IsLoadingArms()) {
        return 1;
    }
    return 0;
}

// 0x801CE518
void CosEditBase::fn_801CE518() {
    mUnkF4 = 0;
    if (mUnkD4 != 0) {
        mUnkD4->fn_801E9164();
        mUnkD4->DeleteTask();
        mUnkD4 = 0;
    }
    if (mUnkD8 != 0) {
        mUnkD8->fn_801E9164();
        mUnkD8->DeleteTask();
        mUnkD8 = 0;
    }
    if (mUnkDC != 0) {
        mUnkDC->fn_801E9164();
        mUnkDC->DeleteTask();
        mUnkDC = 0;
    }
}

// 0x801CE5B0
void CosEditBase::fn_801CE5B0(int kind, int isMove) {
    if (kind == mUnk1E8) {
        return;
    }
    VFunc27(mUnk1E4, kind);
    if (mUnkE8 != 0) {
        mUnkE8->mUnk50 = 0.0f;
    }
    if (mUnkEC != 0) {
        mUnkEC->mUnk50 = 0.0f;
    }
    mUnk1F0 = isMove;
}

// 0x801CE634
void CosEditBase::VFunc27(int arg1, int arg2) {
    mUnk1EC = mUnk1E8;
    mUnk1E4 = arg1;
    mUnk1E8 = arg2;
}

// 0x801CE648
Protector* CosEditBase::fn_801CE648(int category) {
    if (fn_801CF334() == 0 || fn_801CF334()->mUnk48 == 0) {
        return 0;
    }
    return fn_801CF334()->mUnk48->GetUnk680(category);
}

// 0x801CE7E8
db::CostumeEditInfo* CosEditBase::fn_801CE7E8(int category) {
    return fn_801CF334()->mUnk48->GetUnk680(category)->mEditInfo.get();
}

// 0x801CE87C
CostumeEditParam* CosEditBase::fn_801CE87C(int category) {
    if (fn_801CF334() == 0 || fn_801CF334()->mUnk48 == 0) {
        return 0;
    }
    int playerType = db::GetPlayerTypeFromCharaId(fn_801CF334()->mUnk48->mCharaId);
    return Inventory::instance_->GetProtectorEditParam(category + playerType * 4);
}

// 0x801CEA50
void CosEditBase::fn_801CEA50(int playerType, CharaTask* chara, int category, int arg6, int hide, int arg8) {
    if (chara == 0) {
        return;
    }
    Protector* protector = chara->GetUnk680(category);
    fn_801CEA98(playerType, chara, category, protector->mNumber, protector->mSlot, arg6, hide, arg8);
}

// 0x801CEA98
void CosEditBase::fn_801CEA98(int playerType, CharaTask* chara, int category, int number, int slot, int arg6,
                              int hide, int arg8) {
    int index = category + playerType * 4;
    if (arg6 != 0) {
        if (mUnk210 < 0 && mUnk214 >= 0) {
            Inventory* inventory = Inventory::instance_;
            Inventory::UnkD380& colors = inventory->mUnkD380[playerType];
            if (mUnk218 != 0) {
                colors = inventory->mUnkD940[mUnk214];
            } else {
                colors = inventory->mUnkD540[mUnk214];
            }
        } else {
            Inventory::instance_->mUnkD380[playerType].mUnk00[mUnk210] = mUnk21C;
        }
    }
    Inventory::instance_->mStatus[playerType].fn_80134774(category, hide);
    if (arg6 != 0 && hide != 0) {
        return;
    }

    if (chara != 0) {
        chara->GetStatus()->fn_80134774(category, hide);
            CostumeEditParam* param = Inventory::instance_->GetProtectorEditParam(index);
            Protector* protector =
                new (MEMORY_TAG_6, "", "", 0) Protector(category, number, index, chara, param, 0, hide, 1, 0);
            Unk488 item = {0, protector, chara};
            mUnk484.push_back(item);
        mUnkA90 = 0;
    }
    mUnkA8C = arg8;

    std::string name;
    switch (playerType) {
        case 0:
            name = "pc101_\0";
            break;
        case 1:
            name = "pc107_\0";
            break;
        case 2:
            name = "pc102_\0";
            break;
        case 3:
            name = "pc103_\0";
            break;
        case 4:
            name = "pc104_\0";
            break;
        case 5:
            name = "pc106_\0";
            break;
        case 6:
            name = "pc105_\0";
            break;
    }
    for (PlayerTask* task = PlayerManager::instance_->GetHead(); task != 0; task = task->GetNext()) {
        if (playerType == 1 && db::GetPlayerTypeFromCharaId(task->mCharaId) < 0) {
            continue;
        }
        if (task->IsQueriedTask() && task != chara && strstr(task->mModel.GetName(), name.c_str()) != 0) {
            CostumeEditParam* param = Inventory::instance_->GetProtectorEditParam(index);
            Protector* protector =
                new (MEMORY_TAG_6, "", "", 0) Protector(category, number, index, task, param, 0, hide, 1, 0);
            Unk488 item = {0, protector, task};
            mUnk484.push_back(item);
        }
    }
    for (NpcTask* task = NpcManager::instance_->GetHead(); task != 0; task = task->GetNext()) {
        if (playerType == 1 && db::GetPlayerTypeFromCharaId(task->mCharaId) < 0) {
            continue;
        }
        if (task->IsQueriedTask() && task != chara && strstr(task->mModel.GetName(), name.c_str()) != 0) {
            CostumeEditParam* param = Inventory::instance_->GetProtectorEditParam(index);
            Protector* protector =
                new (MEMORY_TAG_6, "", "", 0) Protector(category, number, index, task, param, 0, hide, 1, 0);
            Unk488 item = {0, protector, task};
            mUnk484.push_back(item);
        }
    }
    for (EnemyTask* task = EnemyManager::instance_->GetHead(); task != 0; task = task->GetNext()) {
        if (task->IsQueriedTask() && task != chara && strstr(task->mModel.GetName(), name.c_str()) != 0) {
            CostumeEditParam* param = Inventory::instance_->GetProtectorEditParam(index);
            Protector* protector =
                new (MEMORY_TAG_6, "", "", 0) Protector(category, number, index, task, param, 0, hide, 1, 0);
            Unk488 item = {0, protector, task};
            mUnk484.push_back(item);
        }
    }
}

// 0x801CF334
CostumeEditChara* CosEditBase::fn_801CF334() {
    if (mUnkF4 != 0) {
        if (mUnkD4 != 0 && mUnk104->mPlayerType == mUnkD4->GetPlayerType()) {
            return mUnkD4;
        }
        if (mUnkD8 != 0 && mUnk104->mPlayerType == mUnkD8->GetPlayerType()) {
            return mUnkD8;
        }
        if (mUnkDC != 0 && mUnk104->mPlayerType == mUnkDC->GetPlayerType()) {
            return mUnkDC;
        }
    }
    return mUnkD4;
}

// 0x801CF3C0
int CosEditBase::fn_801CF3C0(int playerType, CharaTask* chara, const WeaponItem* item, int slot, int giveBack,
                             int take) {
    const ArmsParam* weapon = db::GetWeaponByItemId(item->mItemId);
    if (weapon == 0) {
        return 0;
    }
    const ArmsParam* old = fn_801CFA5C(playerType, slot);
    if (old != 0 && old == weapon) {
        return 0;
    }
    if (giveBack != 0 && old != 0) {
        int id = fn_80206BE4(old);
        if (id > 0) {
            Inventory::instance_->fn_804439FC(id, 1, 1, 0, 0, 0, 0);
        }
    }
    Inventory::instance_->fn_8044D184(slot, weapon->mNumber, -1, playerType);
    if (chara != 0) {
        if (chara->mType == 0 || chara->mType == 3) {
            int arms = chara->mUnk674;
            chara->fn_8014EEC4(1);
            chara->fn_8014F5D4(slot, weapon->mCategory, weapon->mNumber);
            if (arms >= 0) {
                chara->ChangeArms(arms, 0, 1);
            } else if (slot == 1) {
                chara->fn_8014EE48();
            }
            Unk488 item;
            item.mUnk00 = 1;
            item.mUnk04 = 0;
            item.mUnk08 = chara;
            mUnk484.push_back(item);
        } else {
            chara->GetStatus()->CalcBaseParam();
        }
    }
    if (take != 0) {
        if (item->mLostIndex < 0) {
            Inventory::instance_->fn_8044441C(item->mItemId, 1);
        } else {
            Inventory::instance_->fn_8044D490(item->mLostIndex);
        }
    }
    mUnkA8C = 14;

    std::string name;
    switch (playerType) {
        case 0:
            name = "pc101_\0";
            break;
        case 1:
            name = "pc107_\0";
            break;
        case 2:
            name = "pc102_\0";
            break;
        case 3:
            name = "pc103_\0";
            break;
        case 4:
            name = "pc104_\0";
            break;
        case 5:
            name = "pc106_\0";
            break;
        case 6:
            name = "pc105_\0";
            break;
    }
    for (PlayerTask* task = PlayerManager::instance_->GetHead(); task != 0; task = task->GetNext()) {
        if (task->IsQueriedTask() && task != chara && strstr(task->mModel.GetName(), name.c_str()) != 0) {
            int arms = task->mUnk674;
            task->fn_8014EEC4(1);
            task->fn_8014F5D4(slot, weapon->mCategory, weapon->mNumber);
            if (arms >= 0) {
                task->ChangeArms(arms, 0, 1);
            }
            Unk488 item;
            item.mUnk00 = 1;
            item.mUnk04 = 0;
            item.mUnk08 = task;
            mUnk484.push_back(item);
        }
    }
    for (EnemyTask* task = EnemyManager::instance_->GetHead(); task != 0; task = task->GetNext()) {
        if (task->IsQueriedTask() && task != chara && strstr(task->mModel.GetName(), name.c_str()) != 0) {
            int arms = task->mUnk674;
            task->fn_8014EEC4(1);
            task->fn_8014F5D4(slot, weapon->mCategory, weapon->mNumber);
            if (arms >= 0) {
                task->ChangeArms(arms, 0, 1);
            }
            Unk488 item;
            item.mUnk00 = 1;
            item.mUnk04 = 0;
            item.mUnk08 = task;
            mUnk484.push_back(item);
        }
    }
    return 1;
}

// 0x801CFA5C
const ArmsParam* CosEditBase::fn_801CFA5C(int playerType, int slot) {
    const Inventory::Equipment& equipment = Inventory::instance_->mEquipment[playerType];
    if (playerType == 0 && slot == 1) {
        return fn_80206B14(1, equipment.mWeapon[slot].mNumber);
    }
    return fn_80206B14(0, equipment.mWeapon[slot].mNumber);
}

// 0x801CFAA8
const EquipParam* CosEditBase::fn_801CFAA8(int playerType, int category) {
    return db::GetEquipParam(category, Inventory::instance_->mEquipment[playerType].mArmor[category].mNumber);
}

// 0x801CFACC
void CosEditBase::VFunc14(atn::MindowsFolder* folder) {
    atn::MindowsFolder* sub = folder->AddFolder(mUnk98.c_str());
    sub->AddVector3("OffsetPos", &mOffsetPos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    sub->AddVector3("OffsetScl", &mOffsetScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    sub->AddVector3("LocatorScl", &mLocatorScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    sub->AddVector3("BasePos", &mBasePos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    sub->AddVector3("CharaUpperOfs", &mCharaUpperOfs, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    sub->AddVector3("CharaLowerOfs", &mCharaLowerOfs, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    sub->AddVector3("CharaZoomOfs", &mCharaZoomOfs, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
}
