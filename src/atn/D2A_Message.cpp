#include "atn/D2A_Message.h"

#include "atn/D2A_Data.h"
#include "atn/D2A_Manager.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/WordWrap.h"
#include "std/vector.h"

#include <stdio.h>

namespace atn {

static std::vector<std::wstring> sUnk807C7F74;

D2A_Message::D2A_Message(D2A_Data* data, int index)
    : D2A_Common(data, index), mField12C(1), mField12E(0), mField130(2.0f) {
    char name[32];
    mField08 = 1;

    sprintf(name, "string%04d\0", index);
    mText.mCrc = crc32(name);
    mText.fn_801F25E0(0, L"MESSAGE", 0, 1);
    mText.Update(0);
}

D2A_Message::~D2A_Message() {
    if (mData != 0) {
        mData->mVars.fn_801FEA9C(&mText);
    }
}

void D2A_Message::Slot1() {
    fn_801EC784();
    if (mData == 0) {
        return;
    }
    mData->mVars.AddVariable(&mText);
}

void D2A_Message::Slot3() {
}

void D2A_Message::Draw() {
    D2ARect rect;
    D2AOutTransform transform;
    Color color;
    D2AParam param;

    fn_801ED928(&rect, &color, &param, &transform);
    if (rect.mField04 >= 460.0f) {
        return;
    }
    if (!CheckRange()) {
        return;
    }

    Color shadowColor = transform.mColor;
    if (mData->mCallback9C != 0) {
        if (mMode0E == 0) {
            mData->mCallback9C(this, &color, 0);
        } else {
            mData->mCallback9C(this, &color, &shadowColor);
        }
    }
    if (color.a <= 0.0f) {
        return;
    }
    shadowColor.a = shadowColor.a * color.a;

    static bool sUnk8087F140 = false;
    if (!sUnk8087F140) {
        sUnk807C7F74.reserve(30);
        sUnk8087F140 = true;
    } else {
        sUnk807C7F74.clear();
    }

    fn_800E0000(sUnk807C7F74, mText.mValues[0].c_str(), 100000.0f, rect.mField08, true, mField12C, 0.0f,
                D2A_Manager::fn_801F1418);

    for (unsigned int i = 0; i < sUnk807C7F74.size(); i++) {
        std::wstring::size_type pos = sUnk807C7F74[i].rfind(L'\r');
        if (pos != std::wstring::npos) {
            sUnk807C7F74[i] = sUnk807C7F74[i].substr(0, pos);
        }
    }

    if (!sUnk807C7F74.empty()) {
        for (unsigned int i = 0; i < sUnk807C7F74.size(); i++) {
            float x = 0.0f;
            float width = D2A_Manager::fn_801F14FC(sUnk807C7F74[i].c_str(), rect.mField08, true, mField12C, 0.0f);
            if (mField12E == 1) {
                x = 0.5f * -width;
            }
            if (mField12E == 2) {
                x = -width;
            }
            x = rect.mField00 + x;

            std::vector<D2A_Manager::TextPart> parts;
            parts.clear();
            D2A_Manager::fn_801F1658(parts, sUnk807C7F74[i]);

            for (unsigned int j = 0; j < parts.size(); j++) {
                const D2A_Manager::TextPart& part = parts[j];
                if (part.mIconId < 0) {
                    const wchar_t* text = part.mText.c_str();
                    unsigned int shadowArgb = shadowColor.ToArgb();
                    bool flag = (mField10 & 4) != 0;
                    unsigned int argb = color.ToArgb();
                    DrawHelper::instance_->DrawFontU(x, rect.mField04, rect.mField10, rect.mField08, rect.mField0C, text,
                                                     argb, true, mField12C, 0.0f, flag, mMode0E,
                                                     transform.mField00, transform.mField04, shadowArgb);
                    x += Font::instance_->GetFontSizeUnicode(rect.mField08, text, true, mField12C, 0.0f);
                } else {
                    D2ARect iconRect = rect;
                    iconRect.mField00 = x;
                    D2A_Manager::instance_->fn_801F10E0(part.mIconId, &iconRect, 255.0f * color.a);
                    x += D2A_Manager::fn_801F1E7C(part.mIconId, rect.mField08);
                }
            }
            rect.mField04 += rect.mField0C + mField130;
        }
    }
}

} // namespace atn
