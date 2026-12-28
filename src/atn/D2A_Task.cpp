#include "atn/D2A_Task.h"

#include "MemoryTag.h"
#include "atn/D2A_Manager.h"
#include "atn/D2A_Message.h"
#include "atn/D2A_Texture.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/StringUtil.h"

namespace atn {

D2A_Task* D2A_Task::SetTask(Task* parent, const char* name, int noWait) {
    if (parent != 0) {
        return new (MEMORY_TAG_8, "", "", 0) D2A_Task(parent, name, noWait);
    }
    return 0;
}

D2A_Task::D2A_Task(Task* parent, const char* name, int noWait)
    : Task(parent),
      mState(1),
      mNoWait(noWait),
      mVisible(1),
      mPlaying(1),
      mLoop(1),
      mLoaded(0),
      mRequested(0),
      mTimer(0.0f),
      mTimerStep(1.0f),
      mField108(18) {
    std::string path = name;
    FileChangeExtension(path, "d2b");
    mRequested = 1;
    mHandle.LoadRequest(path.c_str());
}

D2A_Task::~D2A_Task() {
}

bool D2A_Task::Query() {
    switch (mState) {
    case 0:
        mState = 1;
        break;
    case 1:
        if (mHandle.IsLoading() != 0) {
            break;
        }
        if (D2A_Manager::instance_->mTexts.IsLoading() != 0) {
            break;
        }
        if (mHandle.GetBuffer() != 0) {
            mLoaded = 1;
            ReadLayout(mHandle.GetBuffer(), mHandle.GetSize(), &mData, &D2A_Manager::instance_->mTexts, 1);
            mData.fn_801EFB00();
            mHandle.Release();
            if (mNoWait != 0) {
                mState = 3;
            } else {
                mState = 2;
            }
        } else {
            mState = 4;
            return true;
        }
        break;
    case 2:
        if (mData.fn_801EF9B4() != 0) {
            break;
        }
        mState = 3;
        return true;
    case 3:
        return true;
    default:
        break;
    }
    return false;
}

void D2A_Task::LoopExecute() {
    if (mVisible == 0) {
        return;
    }
    if (mLoaded == 0) {
        return;
    }
    if (mPlaying == 0) {
        return;
    }
    float maxValue = mData.mLastFrame;
    mTimer = mTimer + mTimerStep;
    if (mTimer >= maxValue) {
        if (mLoop != 0) {
            mTimer = mTimer - maxValue;
        } else {
            mTimer = maxValue;
        }
    }
    if (mTimer < 0.0f) {
        if (mLoop != 0) {
            mTimer = mTimer + mData.mLastFrame;
        } else {
            mTimer = 0.0f;
        }
    }
}

void D2A_Task::AdvanceTimer() {
    if (mLoaded == 0) {
        return;
    }
    if (mPlaying == 0) {
        return;
    }
    float maxValue = mData.mLastFrame;
    mTimer = mTimer + mTimerStep;
    if (mTimer >= maxValue) {
        if (mLoop != 0) {
            mTimer = mTimer - maxValue;
        } else {
            mTimer = maxValue;
        }
    }
    if (mTimer < 0.0f) {
        if (mLoop != 0) {
            mTimer = mTimer + mData.mLastFrame;
        } else {
            mTimer = 0.0f;
        }
    }
}

void D2A_Task::Draw() {
    if (mVisible == 0) {
        return;
    }
    int saved = DrawHelper::instance_->mUnkA0;
    DrawHelper::instance_->mUnkA0 = mField108;
    if (mLoaded != 0) {
        if (D2A_Manager::instance_ != 0) {
            D2A_Manager::instance_->mDrawTask = this;
        }
        if (mLoaded != 0) {
            mData.mFrame = mTimer;
            mData.mVars.fn_801FEF40(mTimer);
            mData.Update();
        }
        mData.Draw();
        if (D2A_Manager::instance_ != 0) {
            D2A_Manager::instance_->mDrawTask = 0;
        }
    }
    DrawHelper::instance_->mUnkA0 = saved;
}

void D2A_Task::UpdateParts() {
    if (mLoaded != 0) {
        mData.mFrame = mTimer;
        mData.mVars.fn_801FEF40(mTimer);
        mData.Update();
    }
}

void D2A_Task::DrawLayout(int isInstance) {
    if (mLoaded == 0) {
        return;
    }
    if (D2A_Manager::instance_ != 0 && isInstance != 0) {
        D2A_Manager::instance_->mDrawTask = this;
    }
    UpdateParts();
    mData.Draw();
    if (D2A_Manager::instance_ != 0 && isInstance != 0) {
        D2A_Manager::instance_->mDrawTask = 0;
    }
}

void D2A_Task::SetVRect(const char* name, D2ARect& rect) {
    mData.mVars.SetVariablePos(name, rect.mField00, 0);
    mData.mVars.SetVariablePos(name, rect.mField04, 1);
    mData.mVars.SetVariablePos(name, rect.mField08, 2);
    mData.mVars.SetVariablePos(name, rect.mField0C, 3);
    mData.mVars.SetVariablePos(name, rect.mField10, 4);
}

void D2A_Task::SetVariablePosRect(const char* name, D2ARect& rect) {
    mData.mVars.SetVariablePos(name, rect.mField00, 0);
    mData.mVars.SetVariablePos(name, rect.mField04, 1);
    mData.mVars.SetVariablePos(name, rect.mField10, 4);
}

void D2A_Task::SetVariableUv(const char* name, Vector4 uv) {
    mData.mVars.SetVariableUv(name, uv.x, 0);
    mData.mVars.SetVariableUv(name, uv.y, 1);
    mData.mVars.SetVariableUv(name, uv.z, 2);
    mData.mVars.SetVariableUv(name, uv.w, 3);
}

void D2A_Task::SetVColor(const char* name, unsigned int argb) {
    mData.mVars.SetVariableColor(name, argb >> 24, 0);
    mData.mVars.SetVariableColor(name, (argb >> 16) & 0xFF, 1);
    mData.mVars.SetVariableColor(name, (argb >> 8) & 0xFF, 2);
    mData.mVars.SetVariableColor(name, argb & 0xFF, 3);
}

void D2A_Task::SetVColorRGB(const char* name, float r, float g, float b) {
    mData.mVars.SetVariableColor(name, r, 1);
    mData.mVars.SetVariableColor(name, g, 2);
    mData.mVars.SetVariableColor(name, b, 3);
}

void D2A_Task::SetVColorRGB(const char* name, Color color) {
    mData.mVars.SetVariableColor(name, 255.0f * color.r, 1);
    mData.mVars.SetVariableColor(name, 255.0f * color.g, 2);
    mData.mVars.SetVariableColor(name, 255.0f * color.b, 3);
}

void D2A_Task::SetVString(const char* name, const char* text) {
    std::wstring wide;
    Font::instance_->ConvertUnicode(wide, text);
    mData.mVars.SetVariableString(name, wide.c_str());
}

void D2A_Task::SetVInt(const char* name, int value, int width) {
    wchar_t format[32];
    wchar_t text[256];
    if (width > 0) {
        swprintf(format, L"%%%dd\0", width);
    } else if (width < 0) {
        swprintf(format, L"%%0%dd\0", -width);
    } else {
        swprintf(format, L"%%d\0");
    }
    swprintf(text, format, value);
    mData.mVars.SetVariableString(name, text);
}

// Removed by the linker. Reconstructed from the format at the end of the wide texts (0x80782C68); the name and body are not proven.
void D2A_Task::SetVariableNumber(const char* name, float value) {
    wchar_t text[256];
    swprintf(text, L"%f\0", value);
    mData.mVars.SetVariableString(name, text);
}

void D2A_Task::SetTexture(const char* name, const char* texture) {
    D2A_Texture* part = static_cast<D2A_Texture*>(mData.GetPart(crc32(name)));
    if (part != 0) {
        part->LoadTexture(texture, 1);
    }
}

void D2A_Task::SetLineSpace(const char* name, float value) {
    D2A_Message* part = static_cast<D2A_Message*>(mData.GetPart(crc32(name)));
    if (part != 0) {
        part->mField130 = value;
    }
}

void D2A_Task::SetMaskTexture(const char* name, const char* texture) {
    D2A_Texture* part = static_cast<D2A_Texture*>(mData.GetPart(crc32(name)));
    if (part != 0) {
        part->LoadMask(texture, 1);
    }
}

D2ARect D2A_Task::GetRect(unsigned int crc) {
    D2ARect rect;
    D2A_Common* part = mData.GetPart(crc);
    if (part != 0) {
        Color color;
        D2AParam param;
        D2AOutTransform transform;
        part->CalcPlacement(&rect, &color, &param, &transform);
    }
    return rect;
}

Color D2A_Task::GetColor(unsigned int crc) {
    D2ARect rect;
    Color color;
    D2A_Common* part = mData.GetPart(crc);
    if (part != 0) {
        D2AParam param;
        D2AOutTransform transform;
        part->CalcPlacement(&rect, &color, &param, &transform);
    }
    return color;
}

void D2A_Task::GetPlacement(unsigned int crc, D2ARect* rect, Color* color, D2AParam* param,
                            D2AOutTransform* transform) {
    D2A_Common* part = mData.GetPart(crc);
    if (part != 0) {
        part->CalcPlacement(rect, color, param, transform);
    }
}

}  // namespace atn
