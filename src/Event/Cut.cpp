#include "Event/Sequence.h"
#include "Event/FullName.h"
#include "MemoryTag.h"

namespace Event {

static const ActionType::Selection s_SkipSelection[] = {
    {"none", "none"},
    {"next", "next"},
    {"all", "all"},
    {"fast", "fast"},
};
static const ActionType::Selection s_FadeSelection[] = {
    {"none", "none"},
    {"fade to black", "fade to black"},
    {"fade to white", "fade to white"},
    {"capture fade", "capture fade"},
};

// Attributes of a cut in the file of the sequence.
static const ActionType::Param s_CutParams[] = {
    {"name", CalcCrc32("name", 0), 28, ToParamDefault("")},
    {"id", CalcCrc32("id", 0), 0, ToParamDefault(0)},
    {"skip", CalcCrc32("skip", 0), 31, ToParamDefault(3), 4, s_SkipSelection},
    {"cinematic", CalcCrc32("cinematic", 0), 2, ToParamDefault(1)},
    {"next_cut", CalcCrc32("next_cut", 0), 26, ToParamDefault(-1)},
    {"in_effect", CalcCrc32("in_effect", 0), 31, ToParamDefault(0), 4, s_FadeSelection},
    {"in_duration", CalcCrc32("in_duration", 0), 0, ToParamDefault(0)},
    {"out_effect", CalcCrc32("out_effect", 0), 31, ToParamDefault(0), 4, s_FadeSelection},
    {"out_duration", CalcCrc32("out_duration", 0), 0, ToParamDefault(0)},
    {"label_num", CalcCrc32("label_num", 0), 0, ToParamDefault(0)},
    {"section_num", CalcCrc32("section_num", 0), 0, ToParamDefault(0)},
    {"length", CalcCrc32("length", 0), 0, ToParamDefault(0)},
};

Cut::Cut(Sequence* sequence, int id)
    : mSequence(sequence), mUnk10(0), mUnk14(1), mUnk18(0), mUnk1C(0), mUnk20(0), mUnk24(0), mUnk28(-1), mUnk2C(0),
      mAutoLightFixOff(0, 0, 0, 0) {
    mUnk0C = id;
}

int Cut::GetNextCutId() const {
    return mUnk28;
}

Label* Cut::fn_8053B034(int id) {
    Sequence* sequence = mSequence;
    if (id == -1) {
        id = ++sequence->mUnk1A8;
    } else if (id > sequence->mUnk1A8) {
        sequence->mUnk1A8 = id;
    }
    mLabels.push_back(boost::shared_ptr<Label>(new (MEMORY_TAG_4, "", "", 0) Label(this, id)));
    return mLabels.back().get();
}

Section* Cut::fn_8053B82C(int type) {
    mSections.push_back(boost::shared_ptr<Section>(new (MEMORY_TAG_4, "", "", 0) Section(this, type)));
    return mSections.back().get();
}

const char* Cut::fn_8053C128(int type) const {
    switch (type) {
    case 0:
        return "none";
    case 1:
        return "next";
    case 2:
        return "all";
    case 3:
        return "fast";
    case 4:
        return "unknow";
    default:
        return "<error>";
    }
}

// Removed by the linker. Reconstructed from the three errors of basic_string at 0x8075DC3B, behind the texts of the
// function above and in front of __sinit; Channel, Section, Label and Action have the same with a "."; the name and body are not proven.
std::string GetFullName(const Cut* cut) {
    return cut->GetName();
}

}  // namespace Event
