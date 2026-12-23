#ifndef MP_TEXT_H
#define MP_TEXT_H

#include "atn/Task.h"
#include "atn/ptr_string.h"

namespace MP {

struct TextPose {
    unsigned int mField00;
    unsigned int mField04;
};

class Text : public atn::Task {
public:
    typedef atn::ptr_string_base<wchar_t, 0> TextString;

    virtual ~Text();
    virtual bool Query();

    const wchar_t* GetText(int index) const { return mTexts[index].c_str(); }

private:
    TextString mTexts[313];  // +0x48
    TextPose mPose;        // +0xA10
};

}  // namespace MP

extern MP::Text* lbl_8087F86C;

#endif  // MP_TEXT_H
