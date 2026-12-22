#ifndef MP_TEXT_H
#define MP_TEXT_H

#include "atn/Task.h"
#include "Event/PoseData.h"

// Shared empty wide string (.sdata2 0x808813D0), returned for a missing text.
extern const wchar_t lbl_808813D0[1];

namespace MP {

struct TextSlot {
    const wchar_t* GetText() const { return mText; }

    unsigned int mField00;
    const wchar_t* mText;
};

struct TextPose {
    unsigned int mField00;
    unsigned int mField04;
};

class Text : public atn::Task {
public:
    virtual ~Text();
    virtual bool Query();

    const wchar_t* GetText(int index) const {
        const wchar_t* text = mSlots[index].GetText();
        if (text != 0) {
            return text;
        }
        return lbl_808813D0;
    }

private:
    TextSlot mSlots[313];  // +0x48
    TextPose mPose;        // +0xA10
};

}  // namespace MP

extern MP::Text* lbl_8087F86C;

#endif  // MP_TEXT_H
