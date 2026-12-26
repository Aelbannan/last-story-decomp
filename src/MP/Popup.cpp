#include "MP/Popup.h"

#include <float.h>
#include <math.h>
#include <string.h>

#include "Arms.h"
#include "CharaTask.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "db/EquipParam.h"
#include "db/SpText.h"
#include "gmk/DropItem.h"

MP::Popup* lbl_8087F840;

namespace MP {

static const char* const sUnk80887680 = "/data/d2a/ui_item_pop2.d2a";

Popup* Popup::SetTask(atn::Task* parent) {
    if (lbl_8087F840 == 0) {
        lbl_8087F840 = new (MEMORY_TAG_1, "", "", 0) Popup(parent);
    }
    return lbl_8087F840;
}

Popup::Popup(atn::Task* parent) : atn::Task(parent) {
    for (unsigned int i = 0; i < 4; i++) {
        mUnk48.push_back(atn::D2A_Task::SetTask(this, sUnk80887680, 0));
    }
    mUnk48.SetTaskPause(1);
}

Popup::~Popup() {
    lbl_8087F840 = 0;
}

bool Popup::Query() {
    if (IsChildTaskAllQueried()) {
        mUnk48.SetTaskPause(0);
        mUnk48.FreezeTask();
        mUnk48.SetLoop(0);
        return true;
    }
    return false;
}

void Popup::LoopExecute() {
    if (lbl_8087F610 == 0 || !lbl_8087F610->IsUnkA()) {
        return;
    }
    if (lbl_8087F610->fn_804EB874() == 0) {
        return;
    }
    if (lbl_8087F610->fn_804EB874()->mChara == 0) {
        return;
    }
    if (GameTask::instance_ == 0 || !GameTask::instance_->IsQueriedTask()) {
        return;
    }

    CharaTask* chara = lbl_8087F610->fn_804EB874()->mChara;
    GimmickCommon* gimmick = GimmickManager::instance_ != 0 ? GimmickManager::instance_->GetHead() : 0;
    while (gimmick != 0) {
        if (gimmick->GetKind() == 18 && gimmick->Slot22()) {
            gmk::DropItem* item = static_cast<gmk::DropItem*>(gimmick);
            if (db::GetWeaponByItemId(item->mUnk19C.fn_80450A5C()) != 0) {
                atn::Vector3 diff = gimmick->GetPosition() - chara->GetPosition();
                float sqDist = diff.GetSquareLength();
                if (!(fabsf(sqDist) < FLT_EPSILON)) {
                    diff.fn_800F7FF0();
                }

                int slot = -1;
                float maxDist = 0.0f;
                for (int i = 0; i < 4; i++) {
                    if (mUnk5C[i].mUnk00 != 0 && mUnk5C[i].mUnk00 == item) {
                        maxDist = 1e16f;
                        slot = i;
                        break;
                    }
                    if (maxDist < mUnk5C[i].mUnk04) {
                        maxDist = mUnk5C[i].mUnk04;
                        slot = i;
                    }
                }

                if (sqDist < maxDist && slot >= 0) {
                    mUnk5C[slot].mUnk00 = item;
                    mUnk5C[slot].mUnk04 = sqDist;
                    mUnk5C[slot].mUnk08 = diff.fn_801A03E8(chara->fn_8014052C());
                }
            }
        }
        gimmick = gimmick->GetNext();
    }

    mUnk48.FreezeTask();

    for (int i = 0; i < 4; i++) {
        Unk5C& entry = mUnk5C[i];
        if (entry.mUnk00 == 0 || !entry.mUnk00->Slot22()) {
            continue;
        }
        atn::D2A_Task* task = mUnk48[i];
        atn::Vector3 screenPos = atn::RenderManager::instance_->GetScreenPosition(entry.mUnk00->mUnk19C.mUnk08);
        if (0.0f <= screenPos.z && screenPos.z <= 1.0f && entry.mUnk04 < 3600.0f && entry.mUnk08 >= 0.5f) {
            float add = 30.0f;
            task->GetVars().SetVariablePos("pos0001(1)", screenPos.x, 0);
            task->GetVars().SetVariablePos("pos0001(1)", screenPos.y, 1);

            const ArmsParam* curWeapon = chara->mArms.size() != 0 ? chara->mArms[0]->mParam : 0;
            if (chara->mUnk678 != 0) {
                curWeapon = chara->mUnk678->mParam;
            }

            const ArmsParam* dropWeapon = db::GetWeaponByItemId(entry.mUnk00->mUnk19C.fn_80450A5C());
            if (curWeapon == 0 || dropWeapon == 0) {
                continue;
            }

            int atkDiff = (int)(dropWeapon->mUnk00 - curWeapon->mUnk00);
            int matkDiff = (int)(dropWeapon->mUnk04 - curWeapon->mUnk04);

            if (atkDiff > 0) {
                task->GetVars().SetVariableString("string0006(1)", L"+");
                task->fn_801F4CB4("string0001(1)", atkDiff, 0);
                task->GetVars().SetVariableString("stringUd0", fn_80116FC0(0, 121));
                task->SetVColorRGB("col0006", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("col0001", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("colorUd0", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("colorArrow00", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("colorArrow01", 20.0f + add, 100.0f + add, 200.0f + add);
                task->GetVars().SetVariableFloat("atkOn", 1.0f);
                task->GetVars().SetVariableFloat("atkUp", 0.0f);
            } else if (atkDiff < 0) {
                task->GetVars().SetVariableString("string0006(1)", L"-");
                task->fn_801F4CB4("string0001(1)", -atkDiff, 0);
                task->GetVars().SetVariableString("stringUd0", fn_80116FC0(0, 114));
                task->SetVColorRGB("col0006", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("col0001", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("colorUd0", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("colorArrow00", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("colorArrow01", 205.0f, 90.0f, 90.0f);
                task->GetVars().SetVariableFloat("atkOn", 1.0f);
                task->GetVars().SetVariableFloat("atkUp", 1.0f);
            } else {
                task->GetVars().SetVariableString("string0006(1)", L"");
                task->fn_801F4CB4("string0001(1)", 0, 0);
                task->GetVars().SetVariableString("stringUd0", L"\x2015\x2015");
                task->SetVColorRGB("col0006", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("col0001", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("colorUd0", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("colorArrow00", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("colorArrow01", 150.0f, 150.0f, 150.0f);
                task->GetVars().SetVariableFloat("atkOn", 0.0f);
                task->GetVars().SetVariableFloat("atkUp", 0.0f);
            }

            if (matkDiff > 0) {
                task->GetVars().SetVariableString("string0013(1)", L"+");
                task->fn_801F4CB4("string0007(1)", matkDiff, 0);
                task->GetVars().SetVariableString("stringUd1", fn_80116FC0(0, 121));
                task->SetVColorRGB("col0013", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("col0007", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("colorUd1", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("colorArrow10", 20.0f + add, 100.0f + add, 200.0f + add);
                task->SetVColorRGB("colorArrow11", 20.0f + add, 100.0f + add, 200.0f + add);
                task->GetVars().SetVariableFloat("matkOn", 1.0f);
                task->GetVars().SetVariableFloat("matkUp", 0.0f);
            } else if (matkDiff < 0) {
                task->GetVars().SetVariableString("string0013(1)", L"-");
                task->fn_801F4CB4("string0007(1)", -matkDiff, 0);
                task->GetVars().SetVariableString("stringUd1", fn_80116FC0(0, 114));
                task->SetVColorRGB("col0013", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("col0007", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("colorUd1", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("colorArrow10", 205.0f, 90.0f, 90.0f);
                task->SetVColorRGB("colorArrow11", 205.0f, 90.0f, 90.0f);
                task->GetVars().SetVariableFloat("matkOn", 1.0f);
                task->GetVars().SetVariableFloat("matkUp", 1.0f);
            } else {
                task->GetVars().SetVariableString("string0013(1)", L"");
                task->fn_801F4CB4("string0007(1)", 0, 0);
                task->GetVars().SetVariableString("stringUd1", L"\x2015\x2015");
                task->SetVColorRGB("col0013", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("col0007", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("colorUd1", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("colorArrow10", 150.0f, 150.0f, 150.0f);
                task->SetVColorRGB("colorArrow11", 150.0f, 150.0f, 150.0f);
                task->GetVars().SetVariableFloat("matkOn", 0.0f);
                task->GetVars().SetVariableFloat("matkUp", 0.0f);
            }

            wchar_t spText[256];
            memset(spText, 0, sizeof(spText));
            fn_8021C6A4(spText, &dropWeapon->mUnkC4[0]);
            task->GetVars().SetVariableString("string0016(1)", spText);
            task->GetVars().SetVariableFloat("type", 0.0f);
            task->MeltTask();
        } else {
            task->SetTimer(0.0f);
        }
    }
}

}  // namespace MP
