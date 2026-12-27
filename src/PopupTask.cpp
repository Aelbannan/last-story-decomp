#include "PopupTask.h"

#include <stdlib.h>
#include <wchar.h>

#include "CharaTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "SetConfig.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"

extern const atn::Vector3 lbl_807C7030;  // zero vector

PopupTask* lbl_8087F8A8;

// 0x8054A6EC
PopupTask* PopupTask::SetTask(atn::Task* parent) {
    if (lbl_8087F8A8 == 0) {
        lbl_8087F8A8 = new (MEMORY_TAG_3, "", "", 0) PopupTask(parent);
    }
    return lbl_8087F8A8;
}

// 0x8054A754
PopupTask::PopupTask(atn::Task* parent) : atn::Task(parent), mUnk48(0) {
    mCombo.mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_combo.d2a", 0);
    mCombo.mTask->SetTaskPause(1);
    mCombo.mTask->SetVisible(0);
    mCritical.mTask = 0;
    for (int i = 0; i < 3; i++) {
        mSkill[i].mTask = 0;
    }
    for (int i = 0; i < 11; i++) {
        mDamage[i].mTask = 0;
    }
    for (int i = 0; i < 3; i++) {
        mExp[i].mTask = 0;
    }
    mBoost.mTask = 0;
    mPowered.mTask = 0;
    mElement.mTask = 0;
}

// 0x8054A924
PopupTask::~PopupTask() { lbl_8087F8A8 = 0; }

// 0x8054A9AC
void PopupTask::fn_8054A9AC() {
    if (mUnk48 == 0) {
        mUnk48 = 1;
        mCritical.mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_critical.d2a", 0);
        mCritical.mTask->SetTaskPause(1);
        mCritical.mTask->SetVisible(0);
        mCritical.mTask->SetLoop(0);
        mSkill[0].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_weapon_skill.d2a", 0);
        mSkill[0].mTask->SetTaskPause(1);
        mSkill[0].mTask->SetVisible(0);
        mSkill[0].mTask->SetLoop(0);
        mSkill[0].mTask->GetVars().SetVariablePos("basePoint", 3.0f, 2);
        mSkill[1].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_headshot.d2a", 0);
        mSkill[1].mTask->SetTaskPause(1);
        mSkill[1].mTask->SetVisible(0);
        mSkill[2].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_steal.d2a", 0);
        mSkill[2].mTask->SetLoop(0);
        mSkill[2].mTask->SetTaskPause(1);
        mSkill[2].mTask->SetVisible(0);
        mSkill[2].mTask->SetLoop(0);
        mDamage[0].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage.d2a", 0);
        mDamage[0].mTask->SetTaskPause(1);
        mDamage[0].mTask->SetVisible(0);
        mDamage[0].mTask->SetLoop(0);
        mDamage[1].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_guard.d2a", 0);
        mDamage[1].mTask->SetTaskPause(1);
        mDamage[1].mTask->SetVisible(0);
        mDamage[1].mTask->SetLoop(0);
        mDamage[2].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_fire.d2a", 0);
        mDamage[2].mTask->SetTaskPause(1);
        mDamage[2].mTask->SetVisible(0);
        mDamage[2].mTask->SetLoop(0);
        mDamage[3].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_ice.d2a", 0);
        mDamage[3].mTask->SetTaskPause(1);
        mDamage[3].mTask->SetVisible(0);
        mDamage[3].mTask->SetLoop(0);
        mDamage[4].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_holy.d2a", 0);
        mDamage[4].mTask->SetTaskPause(1);
        mDamage[4].mTask->SetVisible(0);
        mDamage[4].mTask->SetLoop(0);
        mDamage[5].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_forest.d2a", 0);
        mDamage[5].mTask->SetTaskPause(1);
        mDamage[5].mTask->SetVisible(0);
        mDamage[5].mTask->SetLoop(0);
        mDamage[6].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_star.d2a", 0);
        mDamage[6].mTask->SetTaskPause(1);
        mDamage[6].mTask->SetVisible(0);
        mDamage[6].mTask->SetLoop(0);
        mDamage[7].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_dark.d2a", 0);
        mDamage[7].mTask->SetTaskPause(1);
        mDamage[7].mTask->SetVisible(0);
        mDamage[7].mTask->SetLoop(0);
        mDamage[8].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_mydamage.d2a", 0);
        mDamage[8].mTask->SetTaskPause(1);
        mDamage[8].mTask->SetVisible(0);
        mDamage[8].mTask->SetLoop(0);
        mDamage[9].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_mydamage_guard.d2a", 0);
        mDamage[9].mTask->SetTaskPause(1);
        mDamage[9].mTask->SetVisible(0);
        mDamage[9].mTask->SetLoop(0);
        mDamage[10].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_damage_heal.d2a", 0);
        mDamage[10].mTask->SetTaskPause(1);
        mDamage[10].mTask->SetVisible(0);
        mDamage[10].mTask->SetLoop(0);
        mExp[0].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_exp.d2a", 0);
        mExp[0].mTask->SetTaskPause(1);
        mExp[0].mTask->SetVisible(0);
        mExp[0].mTask->SetLoop(0);
        mExp[1].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_exp_summon.d2a", 0);
        mExp[1].mTask->SetTaskPause(1);
        mExp[1].mTask->SetVisible(0);
        mExp[1].mTask->SetLoop(0);
        mExp[2].mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_exp_bonus.d2a", 0);
        mExp[2].mTask->SetTaskPause(1);
        mExp[2].mTask->SetVisible(0);
        mExp[2].mTask->SetLoop(0);
        mBoost.mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_boost.d2a", 0);
        mBoost.mTask->SetTaskPause(1);
        mBoost.mTask->SetVisible(0);
        mBoost.mTask->SetLoop(0);
        mPowered.mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_point_powered.d2a", 0);
        mPowered.mTask->SetTaskPause(1);
        mPowered.mTask->SetVisible(0);
        mPowered.mTask->SetLoop(0);
        mElement.mTask = atn::D2A_Task::SetTask(this, "data/d2anime/ui_element_hit.d2a", 0);
        mElement.mTask->SetTaskPause(1);
        mElement.mTask->SetVisible(0);
        mElement.mTask->SetLoop(0);
    }
}

// 0x8054AF0C
void PopupTask::fn_8054AF0C() {
    mUnk48 = 0;
    mUnk4C.clear();
    if (mCritical.mTask != 0) {
        mCritical.mTask->DeleteTask();
        mCritical.mTask = 0;
    }
    for (int i = 0; i < 3; i++) {
        if (mSkill[i].mTask != 0) {
            mSkill[i].mTask->DeleteTask();
            mSkill[i].mTask = 0;
        }
    }
    for (int i = 0; i < 11; i++) {
        if (mDamage[i].mTask != 0) {
            mDamage[i].mTask->DeleteTask();
            mDamage[i].mTask = 0;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (mExp[i].mTask != 0) {
            mExp[i].mTask->DeleteTask();
            mExp[i].mTask = 0;
        }
    }
    if (mBoost.mTask != 0) {
        mBoost.mTask->DeleteTask();
        mBoost.mTask = 0;
    }
    if (mPowered.mTask != 0) {
        mPowered.mTask->DeleteTask();
        mPowered.mTask = 0;
    }
    if (mElement.mTask != 0) {
        mElement.mTask->DeleteTask();
        mElement.mTask = 0;
    }
}

// 0x8054B048
bool PopupTask::Query() {
    bool ready = true;
    if (!IsChildTaskAllQueried()) {
        ready = false;
    }
    if (ready) {
        mUnk4C.clear();
    }
    return ready;
}

// 0x8054B0A0
void PopupTask::LoopExecute() {
    for (Unk50* text = mUnk4C.begin(); text != mUnk4C.end();) {
        text->mUnk00++;
        if (text->mUnk00 >= text->mUnk04) {
            if (text->mUnk94 != 0) {
                text->mUnk94 = 0;
            }
            if (text->mUnk90 != 0) {
                text->mUnk90 = 0;
            }
            if (text->mUnk98 != 0) {
                text->mUnk98 = 0;
            }
            if (text->mUnk9C != 0) {
                text->mUnk9C = 0;
            }
            if (text->mUnkA0 != 0) {
                text->mUnkA0 = 0;
            }
            if (text->mUnkA4 != 0) {
                text->mUnkA4 = 0;
            }
            if (text->mUnkA8 != 0) {
                text->mUnkA8 = 0;
            }
            if (text->mUnkAC != 0) {
                text->mUnkAC = 0;
            }
            mUnk4C.erase(text);
        } else {
            text++;
        }
    }
}

// 0x8054B328
void PopupTask::Draw() {
    float z = 150.0f;
    PlayerTask* player = PlayerManager::GetInstance()->GetHead();
    if (player != 0 && (player->GetUnk12A7_40() || (player->GetUnk12A4_80() && player->IsUnkM()))) {
        z = -5.0f;
    }
    for (Unk50* text = mUnk4C.begin(); text != mUnk4C.end(); text++) {
        atn::Vector3 position = text->mUnk60;
        if (text->mUnkB0 != 0) {
            position += text->mUnkB0->GetTranslation();
        }
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
        screen += text->mUnk6C;
        if (screen.z < 0.0f || screen.z > 1.0f) {
            continue;
        }
        float size = 16.0f;
        if (text->mUnk1C == 0) {
            size *= 1.5f;
        } else if (text->mUnk1C == 2) {
            size *= 0.75f;
        }
        float scale = 1.0f;
        if (GameTask::instance_->mUnkD18.mUnk000 != 0 && (text->mUnk10 == 0 || text->mUnk10 == 4)) {
            scale *= 2.0f;
        }
        size *= scale;
        unsigned int color;
        int value;
        unsigned int alpha = 0xFF000000;
        if ((text->mUnk14 & 0x40000) == 0x40000) {
            // The text stays inside a circle around the middle of the screen.
            atn::Vector3 center(atn::GraphicsDevice::instance_->GetWidth() * 0.5f,
                                atn::GraphicsDevice::instance_->GetHeight() * 0.5f, 0.0f);
            float radius = atn::GraphicsDevice::instance_->GetWidth() * 0.9f * 0.5f;
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text->mUnk20.c_str(), true, 1, 0.0f);
            atn::Vector3 direction = screen - center;
            if (direction.fn_8000D3A4() > radius) {
                direction.fn_800F7FF0();
                screen = direction * radius + center;
            }
            if (screen.x < 30.0f + width) {
                screen.x = 30.0f + width;
            } else if (screen.x > atn::GraphicsDevice::instance_->GetWidth() - (30.0f + width)) {
                screen.x = atn::GraphicsDevice::instance_->GetWidth() - (30.0f + width);
            }
            if (screen.y < 60.0f) {
                screen.y = 60.0f;
            } else if (screen.y > atn::GraphicsDevice::instance_->GetHeight() - (30.0f + size)) {
                screen.y = atn::GraphicsDevice::instance_->GetHeight() - (30.0f + size);
            }
        }
        float x;
        float y = screen.y;
        switch (text->mUnk10) {
        case 0:
        case 1:
            if ((text->mUnk14 & 8) != 8) {
                float fade = 1.0f;
                if (text->mUnk00 < 10.0f) {
                    fade = text->mUnk00 / 10.0f;
                } else if (text->mUnk04 - text->mUnk00 < 10.0f) {
                    fade = (text->mUnk04 - text->mUnk00) / 10.0f;
                }
                alpha = (unsigned int)(255.0f * fade) << 24;
            } else {
                float fade = 1.0f;
                if (text->mUnk00 < 10.0f) {
                    fade = text->mUnk00 / 10.0f;
                } else if (text->mUnk04 - text->mUnk00 < 10.0f) {
                    fade = (text->mUnk04 - text->mUnk00) / 10.0f;
                }
                alpha = (unsigned int)(255.0f * fade) << 24;
            }
            break;
        case 3: {
            float fade = 1.0f;
            float rate = 1.0f;
            float rise = 20.0f;
            if (text->mUnk00 < 10.0f) {
                fade = text->mUnk00 / 10.0f;
            } else if (text->mUnk04 - text->mUnk00 < 10.0f) {
                fade = (text->mUnk04 - text->mUnk00) / 10.0f;
            }
            if (text->mUnk04 > 0.0f) {
                rate = text->mUnk00 / text->mUnk04;
            }
            rise *= rate;
            alpha = (unsigned int)(160.0f * fade) << 24;
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text->mUnk20.c_str(), true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= rise;
            color = 0x33CC00;
            if (text->mUnk10 == 3) {
                color = text->mUnk78 & 0xFFFFFF;
            }
            atn::DrawHelper::instance_->DrawFontU(x + 2.0f, y + 2.0f, z, size, size, text->mUnk20.c_str(),
                                                  0xA0000000, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, size, size, text->mUnk20.c_str(), color | alpha, true,
                                                  1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            break;
        }
        case 4: {
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text->mUnk20.c_str(), true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= size * 1.2f;
            atn::DrawHelper::instance_->DrawFontU(x + 1.5f, y, z + 0.0001f, size, size, text->mUnk20.c_str(),
                                                  alpha, true, 4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y + 1.5f, z + 0.0001f, size, size, text->mUnk20.c_str(),
                                                  alpha, true, 4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x - 1.5f, y, z + 0.0001f, size, size, text->mUnk20.c_str(),
                                                  alpha, true, 4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y - 1.5f, z + 0.0001f, size, size, text->mUnk20.c_str(),
                                                  alpha, true, 4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, size, size, text->mUnk20.c_str(), alpha | 0xFFC040,
                                                  true, 4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            break;
        }
        case 5: {
            float fade = 1.0f;
            float rise = 15.0f;
            if (text->mUnk00 < 6.0f) {
                fade = text->mUnk00 / 6.0f;
            } else if (text->mUnk04 - text->mUnk00 < 6.0f) {
                fade = (text->mUnk04 - text->mUnk00) / 6.0f;
            }
            rise *= MIN(1.0f, text->mUnk00 / 6.0f);
            alpha = (unsigned int)(160.0f * fade) << 24;
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text->mUnk20.c_str(), true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= rise;
            color = text->mUnk78 & 0xFFFFFF;
            atn::DrawHelper::instance_->DrawFontU(x + 2.0f, y + 2.0f, z, size, size, text->mUnk20.c_str(),
                                                  0xA0000000, true, 4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, size, size, text->mUnk20.c_str(), color | alpha, true,
                                                  4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            break;
        }
        case 8: {
            value = text->mUnk78;
            float fade = 1.0f;
            float rate = 1.0f;
            float rise = 30.0f;
            if (text->mUnk00 < 10.0f) {
                fade = text->mUnk00 / 10.0f;
            } else if (text->mUnk04 - text->mUnk00 < 10.0f) {
                fade = (text->mUnk04 - text->mUnk00) / 10.0f;
            }
            if (text->mUnk04 > 0.0f) {
                rate = text->mUnk00 / text->mUnk04;
            }
            rise *= rate;
            alpha = (unsigned int)(240.0f * fade) << 24;
            size *= 3.0f;
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text->mUnk20.c_str(), true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            if (value > 0) {
                y -= rise;
            } else {
                y += rise;
            }
            color = 0xFFFFFF;
            if (value <= 0) {
                color = 0x888888;
            }
            atn::DrawHelper::instance_->DrawFontU(x + 2.0f, y + 2.0f, z, size, size, text->mUnk20.c_str(),
                                                  0xA0000000, true, 4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, size, size, text->mUnk20.c_str(), color | alpha, true,
                                                  4, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            break;
        }
        }

        if (text->mUnkA4 != 0) {
            text->mUnkA4->mTask->SetTimer(text->mUnk00);
            text->mUnkA4->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnkA4->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            text->mUnkA4->mTask->GetVars().SetVariablePos("basePoint", scale, 2);
            text->mUnkA4->mTask->GetVars().SetVariablePos("basePoint", scale, 3);
            text->mUnkA4->mTask->GetVars().SetVariablePos("basePoint", z, 4);
            text->mUnkA4->mTask->GetVars().SetVariableFloat("data", (unsigned int)text->mUnk78);
            text->mUnkA4->mTask->AdvanceTimer();
            text->mUnkA4->mTask->fn_801F465C(1);
            y -= 20.0f * scale;
        }

        if (text->mUnk9C != 0) {
            if (text->mUnk0C != 0 && 10.0f <= text->mUnk00 - text->mUnk08) {
                text->mUnk00 = (int)text->mUnk04 - 10;
                text->mUnk0C = 0;
            }
            text->mUnk9C->mTask->SetTimer(MAX(0.0f, text->mUnk00 - text->mUnk08));
            text->mUnk9C->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnk9C->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            text->mUnk9C->mTask->GetVars().SetVariablePos("basePoint", scale, 2);
            text->mUnk9C->mTask->GetVars().SetVariablePos("basePoint", scale, 3);
            text->mUnk9C->mTask->GetVars().SetVariablePos("basePoint", z, 4);
            text->mUnk9C->mTask->GetVars().SetVariableString("damage", text->mUnk20.c_str());
            text->mUnk9C->mTask->GetVars().SetVariableString("damageSub", text->mUnk20.c_str());
            text->mUnk9C->mTask->AdvanceTimer();
            text->mUnk9C->mTask->fn_801F465C(1);
            y -= 20.0f * scale;
        }

        if (text->mUnkA0 != 0) {
            text->mUnkA0->mTask->SetTimer(text->mUnk00);
            text->mUnkA0->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnkA0->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            text->mUnkA0->mTask->GetVars().SetVariablePos("basePoint", scale, 2);
            text->mUnkA0->mTask->GetVars().SetVariablePos("basePoint", scale, 3);
            text->mUnkA0->mTask->GetVars().SetVariablePos("basePoint", z, 4);
            text->mUnkA0->mTask->GetVars().SetVariableString("damage", text->mUnk20.c_str());
            float width = atn::Font::instance_->GetFontSizeUnicode(20.0f, text->mUnk20.c_str(), true, 4, 0.0f);
            text->mUnkA0->mTask->GetVars().SetVariableFloat("ofs", width);
            text->mUnkA0->mTask->AdvanceTimer();
            text->mUnkA0->mTask->fn_801F465C(1);
            y -= 20.0f * scale;
        }

        wchar_t buffer[32];
        if (text->mUnk18 != 0) {
            color = text->mUnk18 > 0 ? 0x7FFF7F : 0xFF0000;
            color |= alpha;
            atn::swprintf(buffer, lbl_8087F1E4->GetText(52));
            float width = atn::Font::instance_->GetFontSizeUnicode(size, buffer, true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= size * 1.2f;
            atn::DrawHelper::instance_->DrawFontU(x + 2.0f, y + 2.0f, z, size, size, buffer, alpha, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, size, size, buffer, color, true, 4, 0.0f, false, 0, 0.0f,
                                                  0.0f, 0xFF000000);
        }

        if (text->mUnk94 != 0) {
            y -= 3.0f;
            text->mUnk94->mTask->SetTimer(text->mUnk00);
            text->mUnk94->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnk94->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            if (text->mUnk88 != 0 && text->mUnk88->mType == 0) {
                text->mUnk94->mTask->GetVars().SetVariablePos("basePoint", 1.9f, 2);
                text->mUnk94->mTask->GetVars().SetVariablePos("basePoint", 1.9f, 3);
            } else {
                text->mUnk94->mTask->GetVars().SetVariablePos("basePoint", 1.0f, 2);
                text->mUnk94->mTask->GetVars().SetVariablePos("basePoint", 1.0f, 3);
            }
            wchar_t number[4];
            if (text->mUnk84 < 100) {
                atn::swprintf(number, L"%d\0", text->mUnk84);
                text->mUnk94->mTask->GetVars().SetVariableFloat("showMul", 1.0f);
            } else {
                atn::swprintf(number, L"MAX\0");
                text->mUnk94->mTask->GetVars().SetVariableFloat("showMul", 0.0f);
            }
            text->mUnk94->mTask->GetVars().SetVariableString("comboNum", number);
            text->mUnk94->mTask->GetVars().SetVariableString("comboNum2", number);
            if (text->mUnk84 < 10) {
                text->mUnk94->mTask->GetVars().SetVariableFloat("ofsX", 18.0f);
            } else {
                text->mUnk94->mTask->GetVars().SetVariableFloat("ofsX", 0.0f);
            }
            text->mUnk94->mTask->AdvanceTimer();
            text->mUnk94->mTask->fn_801F465C(1);
            y -= 20.0f;
        }

        if (text->mUnkA8 != 0) {
            y -= 3.0f;
            text->mUnkA8->mTask->SetTimer(text->mUnk00);
            text->mUnkA8->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnkA8->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            text->mUnkA8->mTask->GetVars().SetVariablePos("basePoint", 1.5f * scale, 2);
            text->mUnkA8->mTask->GetVars().SetVariablePos("basePoint", 1.5f * scale, 3);
            text->mUnkA8->mTask->GetVars().SetVariablePos("basePoint", z, 4);
            switch (text->mUnk80) {
            case 0:
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colR", 255.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colG", 155.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colB", 55.0f);
                break;
            case 1:
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colR", 100.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colG", 150.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colB", 200.0f);
                break;
            case 3:
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colR", 50.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colG", 200.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colB", 50.0f);
                break;
            case 4:
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colR", 255.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colG", 255.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colB", 200.0f);
                break;
            case 6:
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colR", 0.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colG", 100.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colB", 200.0f);
                break;
            case 5:
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colR", 150.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colG", 50.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colB", 150.0f);
                break;
            default:
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colR", 255.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colG", 255.0f);
                text->mUnkA8->mTask->GetVars().SetVariableFloat("colB", 255.0f);
                break;
            }
            text->mUnkA8->mTask->AdvanceTimer();
            text->mUnkA8->mTask->fn_801F465C(1);
            y -= 20.0f * scale;
        }

        if (text->mUnk90 != 0) {
            y -= 3.0f;
            text->mUnk90->mTask->SetTimer(text->mUnk00);
            text->mUnk90->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnk90->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            text->mUnk90->mTask->GetVars().SetVariablePos("basePoint", 1.5f * scale, 2);
            text->mUnk90->mTask->GetVars().SetVariablePos("basePoint", 1.5f * scale, 3);
            text->mUnk90->mTask->GetVars().SetVariablePos("basePoint", z, 4);
            text->mUnk90->mTask->AdvanceTimer();
            text->mUnk90->mTask->fn_801F465C(1);
            y -= 20.0f * scale;
        }

        if (text->mUnk98 != 0) {
            y -= 3.0f;
            text->mUnk98->mTask->SetTimer(text->mUnk00);
            text->mUnk98->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnk98->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            text->mUnk98->mTask->GetVars().SetVariablePos("basePoint", z, 4);
            float width = atn::Font::GetInstance()->GetFontSizeUnicode(
                16.0f, text->mUnk98->mTask->GetVars().GetVariableString("string0007")->GetValue(0, 0).c_str(), true, 1,
                0.0f);
            width /= 72.0f;
            text->mUnk98->mTask->GetVars().SetVariablePos("basePoint", 1.5f * width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0007", 11.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0001", 96.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0002", 63.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0003", 41.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0004", 84.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0004", -35.0f / width, 0);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0005", 72.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0006", -21.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos0008", -15.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos00010", 20.0f / width, 2);
            text->mUnk98->mTask->GetVars().SetVariablePos("pos00011", 40.0f / width, 2);
            text->mUnk98->mTask->AdvanceTimer();
            text->mUnk98->mTask->fn_801F465C(1);
            y -= 20.0f;
        }

        if (text->mUnkAC != 0) {
            y -= 3.0f;
            text->mUnkAC->mTask->SetTimer(text->mUnk00);
            text->mUnkAC->mTask->GetVars().SetVariablePos("basePoint", screen.x, 0);
            text->mUnkAC->mTask->GetVars().SetVariablePos("basePoint", y, 1);
            text->mUnkAC->mTask->GetVars().SetVariablePos("basePoint", z, 4);
            text->mUnkAC->mTask->AdvanceTimer();
            text->mUnkAC->mTask->fn_801F465C(1);
            y -= 20.0f;
        }

        if ((text->mUnk14 & 0x400) == 0x400) {
            wcscpy(buffer, lbl_8087F1E4->GetText(53));
            float height = 0.6f * size;
            float width = atn::Font::instance_->GetFontSizeUnicode(height, buffer, true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= height * 1.2f;
            atn::DrawHelper::instance_->DrawFontU(x + 2.0f, y + 2.0f, z, height, height, buffer, alpha, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, height, height, buffer, alpha | 0xFFC040, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
        }

        if ((text->mUnk14 & 1) != 1 && ((text->mUnk14 & 8) == 8 || (text->mUnk14 & 0x8000) == 0x8000 ||
                                        (text->mUnk14 & 0x40000000) == 0x40000000 || (text->mUnk14 & 0x100) == 0x100)) {
            if ((text->mUnk14 & 0x8000) == 0x8000) {
                wcscpy(buffer, lbl_8087F1E4->GetText(57));
            } else if ((text->mUnk14 & 0x40000000) == 0x40000000) {
                wcscpy(buffer, lbl_8087F1E4->GetText(65));
            } else if ((text->mUnk14 & 0x100) == 0x100) {
                wcscpy(buffer, lbl_8087F1E4->GetText(66));
            } else {
                wcscpy(buffer, lbl_8087F1E4->GetText(55));
            }
            float height = 0.8f * size;
            float width = atn::Font::instance_->GetFontSizeUnicode(height, buffer, true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= height * 1.2f;
            atn::DrawHelper::instance_->DrawFontU(x + 1.5f, y, z + 0.0001f, height, height, buffer, alpha, true, 4,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y + 1.5f, z + 0.0001f, height, height, buffer, alpha, true, 4,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x - 1.5f, y, z + 0.0001f, height, height, buffer, alpha, true, 4,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y - 1.5f, z + 0.0001f, height, height, buffer, alpha, true, 4,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, height, height, buffer, alpha | 0xFFC040, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
        }

        if ((text->mUnk14 & 0x4000) == 0x4000) {
            wcscpy(buffer, lbl_8087F1E4->GetText(58));
            float height = 0.6f * size;
            float width = atn::Font::instance_->GetFontSizeUnicode(height, buffer, true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= height * 1.2f;
            atn::DrawHelper::instance_->DrawFontU(x + 2.0f, y + 2.0f, z, height, height, buffer, 0, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, height, height, buffer, alpha | 0xFFC040, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
        }

        if ((text->mUnk14 & 0x200000) == 0x200000) {
            wcscpy(buffer, lbl_8087F1E4->GetText(59));
            float width = atn::Font::instance_->GetFontSizeUnicode(size, buffer, true, 1, 0.0f);
            x = screen.x - width * 0.5f;
            y -= size * 1.2f;
            atn::DrawHelper::instance_->DrawFontU(x + 1.5f, y, z + 0.0001f, size, size, buffer, alpha, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y + 1.5f, z + 0.0001f, size, size, buffer, alpha, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x - 1.5f, y, z + 0.0001f, size, size, buffer, alpha, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y - 1.5f, z + 0.0001f, size, size, buffer, alpha, true, 4, 0.0f,
                                                  false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(x, y, z, size, size, buffer, alpha | 0xFFC040, true, 4, 0.0f, false,
                                                  0, 0.0f, 0.0f, 0xFF000000);
        }
    }
}

// The sound of a combo gets higher by two semitones with every hit, up to one octave. Inlined in 0x8054D798, the name is
// descriptive.
static inline float GetComboPitch(int combo) {
    float pitch = 1.0f;
    for (int i = combo - 1; i > 0; i--) {
        pitch *= 1.122462f;
    }
    return MIN(pitch, 2.0f);
}

// 0x8054D798
void PopupTask::fn_8054D798(int type, const wchar_t* text, const atn::Vector3& position, int value, unsigned int flags,
                            int combo, bool arg6, const CharaTask* attacker, const CharaTask* target, int arg9,
                            int element, int arg11) {
    if (mUnk4C.full()) {
        return;
    }
    if (target != 0 && (target->mType == 0 || target->mType == 3) && SetConfig::instance_->mUnk58.mUnk0C == 0) {
        return;
    }
    if (target != 0 && target->mType == 2 && SetConfig::instance_->mUnk58.mUnk08 == 0) {
        return;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 8) {
        return;
    }
    bool isHeal = false;
    if (target != 0 && target->mType == 2 && type == 1) {
        GameUI::GetInstance()->fn_803E6BF0(const_cast<CharaTask*>(target), atn::atoi(text));
        isHeal = true;
    }

    Unk50 param;
    param.mUnk10 = type;
    param.mUnk20 = text;
    param.mUnk60 = position;
    param.mUnk6C = lbl_807C7030;
    param.mUnk78 = value;
    param.mUnk14 = flags;
    param.mUnk1C = arg9;
    param.mUnk88 = attacker;
    param.mUnk8C = target;
    param.mUnk7C = element;
    param.mUnk80 = arg11;
    param.mUnk04 = 30.0f;
    param.mUnk08 = 0.0f;
    param.mUnk0C = 0;
    if (!isHeal) {
        switch (type) {
        case 0:
            param.mUnk04 = 30.0f;
            if (target != 0 && (target->mType == 0 || target->mType == 3)) {
                if ((flags & 8) == 8 || (flags & 0x40000000) == 0x40000000) {
                    param.mUnk9C = GetLayout(mDamage[9]);
                } else {
                    param.mUnk9C = GetLayout(mDamage[8]);
                }
            } else if (element >= 0) {
                switch (element) {
                case 0:
                    param.mUnk9C = GetLayout(mDamage[2]);
                    break;
                case 1:
                    param.mUnk9C = GetLayout(mDamage[3]);
                    break;
                case 3:
                    param.mUnk9C = GetLayout(mDamage[5]);
                    break;
                case 4:
                    param.mUnk9C = GetLayout(mDamage[4]);
                    break;
                case 6:
                    param.mUnk9C = GetLayout(mDamage[6]);
                    break;
                case 5:
                    param.mUnk9C = GetLayout(mDamage[7]);
                    break;
                }
            } else {
                if ((flags & 8) == 8 || (flags & 0x40000000) == 0x40000000) {
                    param.mUnk9C = GetLayout(mDamage[1]);
                } else {
                    param.mUnk9C = GetLayout(mDamage[0]);
                }
            }
            break;
        case 1:
            param.mUnk04 = 30.0f;
            param.mUnk9C = GetLayout(mDamage[10]);
            break;
        case 2:
            param.mUnkA0 = GetLayout(mExp[value]);
            if (param.mUnkA0 != 0) {
                param.mUnk04 = param.mUnkA0->mTask->GetLastFrame();
            }
            break;
        case 3:
        case 4:
            param.mUnk04 = 30.0f;
            break;
        case 6:
            param.mUnkA4 = GetBoostLayout();
            if (param.mUnkA4 != 0) {
                param.mUnk04 = param.mUnkA4->mTask->GetLastFrame();
            }
            break;
        case 7:
            param.mUnkA4 = GetLayout(mPowered);
            if (param.mUnkA4 != 0) {
                param.mUnk04 = param.mUnkA4->mTask->GetLastFrame();
            }
            break;
        case 8: {
            param.mUnk04 = 45.0f;
            wchar_t buffer[256];
            atn::swprintf(buffer, L"%+d", value);
            param.mUnk20 = buffer;
            break;
        }
        }
        if (attacker != 0 && combo > 1 && !const_cast<CharaTask*>(attacker)->fn_8017A450()) {
            param.mUnk94 = fn_8054E52C(target, combo);
            if (param.mUnk94 != 0) {
                param.mUnk84 = combo;
                param.mUnk04 = param.mUnk94->mTask->GetLastFrame();
                atn::SoundHandle sound = atn::SE::Play("SE_UICOM_023", 1.3f, 0, -1);
                float pitch = GetComboPitch(combo);
                sound.SetPitch(pitch, 0);
            }
        }
        if ((flags & 0x200) == 0x200) {
            param.mUnk98 = GetSkillLayout(2, attacker, target);
        } else if ((flags & 0x2000000) == 0x2000000) {
            param.mUnk98 = GetSkillLayout(0, attacker, target);
        }
        if ((flags & 0x80000000) == 0x80000000) {
            param.mUnkAC = GetSkillLayout(1, attacker, target);
        }
        if ((flags & 0x80) == 0x80) {
            param.mUnk90 = GetCriticalLayout(attacker, target);
        }
        if (target != 0 && target->mType == 2 && Config::instance_->mUnk194 == 0 && arg11 >= 0) {
            param.mUnkA8 = GetLayout(mElement);
        }
    }
    fn_8054E100(param);
}

PopupTask::Layout* PopupTask::GetSkillLayout(int no, const CharaTask* attacker, const CharaTask* target) {
    if (mSkill[no].mTask == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < mUnk4C.size(); i++) {
        if (mUnk4C[i].mUnk98 == &mSkill[no] && mUnk4C[i].mUnk88 == attacker && mUnk4C[i].mUnk8C == target) {
            mUnk4C[i].mUnk98 = 0;
        }
        if (mUnk4C[i].mUnkAC == &mSkill[no] && mUnk4C[i].mUnk88 == attacker && mUnk4C[i].mUnk8C == target) {
            mUnk4C[i].mUnkAC = 0;
        }
    }
    return &mSkill[no];
}

PopupTask::Layout* PopupTask::GetCriticalLayout(const CharaTask* attacker, const CharaTask* target) {
    if (mCritical.mTask == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < mUnk4C.size(); i++) {
        if (mUnk4C[i].mUnk90 == &mCritical && mUnk4C[i].mUnk88 == attacker && mUnk4C[i].mUnk8C == target) {
            mUnk4C[i].mUnk90 = 0;
        }
    }
    return &mCritical;
}

PopupTask::Layout* PopupTask::GetBoostLayout() {
    if (mBoost.mTask == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < mUnk4C.size(); i++) {
        if (mUnk4C[i].mUnkA4 == &mBoost) {
            mUnk4C[i].mUnkA4 = 0;
        }
    }
    return &mBoost;
}

// 0x8054E100
void PopupTask::fn_8054E100(Unk50& param) {
    if (mUnk4C.full()) {
        return;
    }
    if (param.mUnk8C != 0 && (param.mUnk8C->mType == 0 || param.mUnk8C->mType == 3) &&
        SetConfig::GetInstance()->mUnk58.mUnk0C == 0) {
        return;
    }
    if (param.mUnk8C != 0 && param.mUnk8C->mType == 2 && SetConfig::GetInstance()->mUnk58.mUnk08 == 0) {
        return;
    }
    float angle = 0.0f;
    for (unsigned int i = 0; i < mUnk4C.size(); i++) {
        if (mUnk4C[i].mUnk00 == 0 && (mUnk4C[i].mUnk60 - param.mUnk60).fn_8000D3A4() < 1.0f) {
            if (mUnk4C[i].mUnk8C != 0 && (mUnk4C[i].mUnk8C->mType == 0 || mUnk4C[i].mUnk8C->mType == 3)) {
                float frames = 1.0f;
                param.mUnk08 += frames;
                param.mUnk04 += frames;
                mUnk4C[i].mUnk0C = 1;
                mUnk4C[i].mUnk9C = GetLayout(mDamage[9]);
            } else {
                float frames = 8.0f;
                param.mUnk08 += frames;
                param.mUnk04 += frames;
            }
            float step = 0.5f * (float)M_PI;
            atn::Vector3 offset(-20.0f, 0.0f, 0.0f);
            offset.fn_80011410(atn::RotMatrixZ(angle + step * (rand() % 1001 / 1000.0f)));
            angle += step;
            param.mUnk6C = offset;
        }
    }
    mUnk4C.push_back(param);
}

// 0x8054E520
void PopupTask::fn_8054E520() { mUnk4C.clear(); }

// 0x8054E52C
PopupTask::Layout* PopupTask::fn_8054E52C(const CharaTask* target, int combo) {
    for (unsigned int i = 0; i < mUnk4C.size(); i++) {
        if (mUnk4C[i].mUnk94 == &mCombo && mUnk4C[i].mUnk8C == target) {
            mUnk4C[i].mUnk94 = 0;
        }
    }
    return &mCombo;
}
