#include "LogMessageTask.h"

#include <math.h>
#include "Config.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/SE.h"
#include "atn/ptr_string.h"
#include "std/basic_string.h"

extern "C" void fn_803B3D2C(std::wstring&);

LogMessageTask* LogMessageTask::instance_ = 0;

static const atn::Color sUnk807C8A68(0xFFCCCCCC);
static const atn::Color sUnk807C8A78(0xFFFFCC33);
static const atn::Color sUnk807C8A88(0xFFFF0000);

static const char* const sUnk80886F10 = "SE_UICOM_012";

LogMessageTask* LogMessageTask::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_3, "", "", 0) LogMessageTask(parent);
    }
    return instance_;
}

LogMessageTask::LogMessageTask(atn::Task* parent) : atn::Task(parent), mUnk94C(0.0f), mUnk950(300) {}

LogMessageTask::~LogMessageTask() {
    instance_ = 0;
}

bool LogMessageTask::Query() {
    return true;
}

void LogMessageTask::LoopExecute() {
    for (LogMessage* it = mUnk48.begin(); it != mUnk48.end();) {
        it->mUnk00++;
        if (Config::instance_->mUnk06C == 2 && it->mUnk00 > 150) {
            mUnk48.erase(it);
        } else {
            it++;
        }
    }

    mUnk950++;
    if (mUnk950 > 300) {
        if (mUnk94C > 0.0f) {
            mUnk94C = (mUnk94C - 0.1f > 0.0f) ? (mUnk94C - 0.1f) : 0.0f;
            if (mUnk94C <= 0.0f) {
                mUnk48.clear();
            }
        }
    } else {
        if (mUnk94C < 1.0f) {
            mUnk94C = (mUnk94C + 0.1f < 1.0f) ? (mUnk94C + 0.1f) : 1.0f;
        }
    }
}

void LogMessageTask::Draw() {
    if (GameTask::instance_ == 0 || GameTask::instance_->mUnk54E4 != 0) {
        return;
    }
    if (mUnk94C <= 0.0f) {
        return;
    }

    if (Config::instance_->mUnk06C == 1) {
        unsigned int maxLine = 8;
        for (unsigned int i = 0; i < maxLine; i++) {
            if (i >= mUnk48.size()) {
                break;
            }
            const LogMessage& msg = mUnk48[mUnk48.size() - 1 - i];
            float x = 380.0f;
            if (msg.mUnk00 < 10) {
                x += 640.0f * ((float)(10 - msg.mUnk00) / 10.0f);
            }
            float rate = (float)(6 - mUnk950) / 6.0f > 0.0f ? (float)(6 - mUnk950) / 6.0f : 0.0f;
            float y = 30.0f + 14.0f * (float)(maxLine - i) + 14.0f * rate;
            atn::Color color(0xFFCCCCCC);

            if ((msg.mUnk88 & 1) != 1) {
                if (10 <= msg.mUnk00 && msg.mUnk00 < 40) {
                    int frame = msg.mUnk00 - 10;
                    if (frame < 5) {
                        color = atn::Lerp(sUnk807C8A68, sUnk807C8A78, (float)frame / 5.0f);
                    } else if (5 <= frame && frame < 30) {
                        color = atn::Lerp(sUnk807C8A78, sUnk807C8A68, (float)(frame - 5) / 25.0f);
                    }
                }
            } else {
                if (10 <= msg.mUnk00 && msg.mUnk00 < 41) {
                    int frame = msg.mUnk00 - 10;
                    if (frame < 2) {
                        color = atn::Lerp(sUnk807C8A68, sUnk807C8A88, (float)frame / 2.0f);
                    } else if (2 <= frame && frame < 4) {
                        color = atn::Lerp(sUnk807C8A88, sUnk807C8A68, (float)(frame - 2) / 2.0f);
                    } else if (4 <= frame && frame < 6) {
                        color = atn::Lerp(sUnk807C8A68, sUnk807C8A88, (float)(frame - 4) / 2.0f);
                    } else if (6 <= frame && frame < 31) {
                        color = atn::Lerp(sUnk807C8A88, sUnk807C8A68, (float)(frame - 6) / 25.0f);
                    }
                    if (frame == 2) {
                        atn::SE::Play(sUnk80886F10, 0.7f, 0, -1);
                    }
                }
            }

            color.a = mUnk94C * sinf(0.5f * ((float)M_PI * ((float)(maxLine - i) / (float)maxLine)));
            atn::DrawHelper::instance_->DrawFontU(
                x + 1.0f, y + 1.0f, 200.0f, 12.0f, 14.0f, msg.mUnk04.c_str(),
                color.ToArgb() & 0xFF000000, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFontU(
                x, y, 200.0f, 12.0f, 14.0f, msg.mUnk04.c_str(),
                color.ToArgb(), true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        }
    } else if (Config::instance_->mUnk06C == 2) {
        for (unsigned int i = 0; i < mUnk48.size(); i++) {
            const LogMessage& msg = mUnk48[i];
            float x = 400.0f;
            float y = 85.0f + 14.0f * (float)i;
            atn::DrawHelper::instance_->DrawFontU(
                x, y, 200.0f, 12.0f, 14.0f, msg.mUnk04.c_str(),
                (msg.mUnk84 & 0xFF000000) | 0x00CCCCCC, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        }
    }
}

void LogMessageTask::fn_8047961C(const wchar_t* text, int color, int b, int c) {
    if (Config::instance_->mUnk06C <= 0) {
        return;
    }
    if (c < Config::instance_->mLogMessageLimitLevel) {
        return;
    }
    if (text == 0) {
        return;
    }

    if ((b & 2U) == 2U && mUnk94C > 0.25f) {
        if (!mUnk48.empty() &&
            atn::ptr_string_base<wchar_t, 0>::Equals(atn::static_string<64, wchar_t>(text).c_str(),
                                                     mUnk48.back().mUnk04.c_str())) {
            return;
        }
    }

    if (mUnk48.full()) {
        mUnk48.erase(mUnk48.begin());
    }

    std::wstring str(text);
    fn_803B3D2C(str);
    LogMessage msg;
    msg.mUnk04 = str.c_str();
    msg.mUnk84 = color;
    msg.mUnk88 = b;
    mUnk48.push_back(msg);
    mUnk950 = 0;
}
