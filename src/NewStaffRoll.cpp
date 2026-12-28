#include "NewStaffRoll.h"

#include <wchar.h>

#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "GameTask.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/FadeColor.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/StringUtil.h"

NewStaffRoll::NewStaffRoll(atn::Task* parent)
    : atn::Task(parent), mUnk48(0.0f), mSpeed(1.3812156f), mUnk50(0.0f), mUnk54(0.0f), mUnk58(0.0f), mUnk5C(0.0f),
      mUnk60(0.0f), mDrawOff(0), mUnkAC(0) {
    mUnk64.LoadRequest("database/staffroll/staffroll_type1_xx.u16");
    atn::MindowsFolder* folder = mUnk78.CreateFolder("StaffRoll");
    folder->AddBool("DrawOff", &mDrawOff, 0, 0);
    folder->AddFloat("Speed", &mSpeed, 0.0f, 10000.0f, 1.0f, 0, 0);
    mUnk7C.LoadRequest("ui_logo_nm.texture");
}

NewStaffRoll::~NewStaffRoll() {
    if (GameTask::instance_ != 0) {
        mUnkAC = atn::FadeColor::fn_8006A250(GameTask::instance_, 15, 0xFF000000, 0);
        mUnkAC->mStart = 99999;
        mUnkAC->mDepth = 10.0f;
        mUnkAC->mDeleteAtEnd = 1;
        mUnkAC->mActive = 1;
    }
}

bool NewStaffRoll::Query() {
    if (mUnk64.IsLoading() || mUnk7C.IsLoading()) {
        return false;
    }
    fn_80531398();
    return true;
}

static inline int GetKind(const wchar_t* str) {
    if (wcscmp(str, L"FONT") == 0) {
        return 1;
    }
    if (wcscmp(str, L"END") == 0) {
        return 4;
    }
    if (wcscmp(str, L"BRAKE") == 0) {
        return 3;
    }
    return wcscmp(str, L"COPYRIGHT") != 0 ? 0 : 2;
}

static inline int GetAlign(const wchar_t* str) {
    if (wcscmp(str, L"CENTER") == 0) {
        return 0;
    }
    if (wcscmp(str, L"LEFT") == 0) {
        return 1;
    }
    if (wcscmp(str, L"RIGHT") == 0) {
        return 2;
    }
    if (wcscmp(str, L"LEFT_R") == 0) {
        return 3;
    }
    return wcscmp(str, L"RIGHT_L") != 0 ? 0 : 4;
}

void NewStaffRoll::fn_80531398() {
    atn::CsvU csv((const wchar_t*)mUnk64.GetBuffer(), mUnk64.GetSize() / 2);

    unsigned int count = 0;
    while (csv.NextLine()) {
        if (GetKind(csv.GetNextCell()) != 0) {
            count++;
        }
    }

    csv.Reset();
    mUnk6C.Create(count);

    float y = 0.0f;
    unsigned int index = 0;
    while (csv.NextLine()) {
        if (index >= mUnk6C.size()) {
            break;
        }
        mUnk6C[index].mKind = GetKind(csv.GetNextCell());
        if (mUnk6C[index].mKind == 0) {
            continue;
        }
        mUnk6C[index].mPos = y + atn::atof(csv.GetNextCell()) * 3.0f;
        mUnk6C[index].mFontSize = wcscmp(csv.GetNextCell(), L"SML") == 0 ? 16.0f : 16.0f;
        mUnk6C[index].mAlign = GetAlign(csv.GetNextCell());
        mUnk6C[index].mText = csv.GetNextCell();
        y = mUnk6C[index].mPos;
        if (mUnk6C[index].mKind == 3) {
            mUnk50 = y;
        }
        index++;
    }
}

void NewStaffRoll::LoopExecute() {
    if (mUnk54 > 0.0f) {
        mUnk54 -= atn::RenderConfig::instance_->GetFrameStep();
        if (mUnk54 <= 0.0f) {
            mUnk54 = 0.0f;
        }
        return;
    }
    if (mUnk48 >= mUnk58 && mUnk5C > 0.0f) {
        mUnk5C -= atn::RenderConfig::instance_->GetFrameStep();
        if (mUnk5C <= 0.0f) {
            mUnk5C = 0.0f;
        }
        return;
    }
    if (fn_80531E84()) {
        if (Event::Manager::s_Instance != 0 && Event::Manager::s_Instance->mSequence != 0 &&
            Event::Manager::s_Instance->mSequence->mId == 5406) {
            return;
        }
        mUnk60 += atn::RenderConfig::instance_->GetFrameStep();
        if (mUnk60 > 420.0f) {
            Event::Manager::s_Instance->EndBlackMask(1);
            Event::Manager::s_Instance->DeleteSequences();
            Event::Manager::s_Instance->EndFadeColor();
            DeleteTask();
        }
    } else {
        if (mUnk50 > 0.0f && mUnk48 >= mUnk50) {
            mSpeed *= 0.95f;
        }
        mUnk48 += mSpeed * atn::RenderConfig::instance_->GetFrameStep();
    }
}

void NewStaffRoll::Draw() {
    if (mDrawOff != 0) {
        return;
    }
    float screenW = (float)atn::GraphicsDevice::instance_->mWidth;
    float screenH = (float)atn::GraphicsDevice::instance_->mHeight;
    for (unsigned int i = 0; i < mUnk6C.size(); i++) {
        const Unk6C& item = mUnk6C[i];
        float y = screenH - (mUnk48 - item.mPos);
        if (y >= -item.mFontSize && y <= screenH) {
            if (item.mKind == 2) {
                float texW = (int)GXGetTexObjWidth(&mUnk7C.mTexObj) * 0.95f;
                float texH = (int)GXGetTexObjHeight(&mUnk7C.mTexObj) * 0.95f;
                float x = 0.0f;
                switch (item.mAlign) {
                    case 0:
                        x = (screenW - texW) * 0.5f - 100.0f;
                        break;
                    case 1:
                        x = (screenW - texW) * 0.5f - (screenW - 40.0f) * 0.25f;
                        break;
                    case 2:
                        x = (screenW - texW) * 0.5f + (screenW - 40.0f) * 0.25f;
                        break;
                    case 3:
                        x = screenW * 0.5f - 20.0f - texW;
                        break;
                    case 4:
                        x = screenW * 0.5f + 20.0f;
                        break;
                }
                atn::DrawHelper::instance_->mLayer = 0x13;
                atn::DrawHelper::instance_->DrawD2UVWholeMask(x, y, -1.05f, texW, texH, 0.0f, 0.0f, 1.0f, 1.0f,
                                                              0xFFFFFFFF, 0, &mUnk7C);
                atn::DrawHelper::instance_->mLayer = 0x12;
            } else {
                float textW =
                    atn::Font::instance_->GetFontSizeUnicode(item.mFontSize, item.mText.c_str(), true, 1, 0.0f);
                float x = 0.0f;
                switch (item.mAlign) {
                    case 0:
                        x = (screenW - textW) * 0.5f;
                        break;
                    case 1:
                        x = (screenW - textW) * 0.5f - (screenW - 40.0f) * 0.25f;
                        break;
                    case 2:
                        x = (screenW - textW) * 0.5f + (screenW - 40.0f) * 0.25f;
                        break;
                    case 3:
                        x = screenW * 0.5f - 20.0f - textW;
                        break;
                    case 4:
                        x = screenW * 0.5f + 20.0f;
                        break;
                }
                atn::DrawHelper::instance_->mLayer = 0x13;
                atn::DrawHelper::instance_->DrawFontU(x + 1.0f, y + 1.0f, -1.05f, item.mFontSize, item.mFontSize,
                                                      item.mText.c_str(), 0xFF000000, true, 1, 0.0f, false, 0, 0.0f,
                                                      0.0f, 0xFF000000);
                atn::DrawHelper::instance_->DrawFontU(x, y, -1.05f, item.mFontSize, item.mFontSize, item.mText.c_str(),
                                                      0xFFFFFFFF, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
                atn::DrawHelper::instance_->mLayer = 0x12;
            }
        }
    }
    if (mUnk60 > 300.0f) {
        float rate = MIN(MAX((mUnk60 - 300.0f) / 90.0f, 0.0f), 1.0f);
        unsigned int alpha = (unsigned int)(rate * 255.0f) << 24;
        atn::DrawHelper::instance_->mLayer = 0x13;
        atn::DrawHelper::instance_->DrawD2Rect(0.0f, 0.0f, -3.0f, (float)atn::GraphicsDevice::instance_->mWidth,
                                               (float)atn::GraphicsDevice::instance_->mHeight, alpha);
        atn::DrawHelper::instance_->mLayer = 0x12;
    }
}

bool NewStaffRoll::fn_80531E84() const {
    if (mUnk6C.size() == 0) {
        return true;
    }
    const Unk6C& last = mUnk6C[mUnk6C.size() - 1];
    if (last.mKind == 4 && mUnk48 >= last.mPos) {
        return true;
    }
    return false;
}
