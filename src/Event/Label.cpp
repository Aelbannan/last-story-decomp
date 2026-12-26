#include "Event/Sequence.h"

namespace Event {

// Attributes of a label in the file of the sequence.
static ActionType::Param s_LabelParams[] = {
    {"name", fn_800DC880("name", 0), 28, ""},
    {"id", fn_800DC880("id", 0), 0, 0},
    {"frame", fn_800DC880("frame", 0), 0, 0},
};

Label::Label(Cut* cut, int id) : mCut(cut), mUnk10(0) {
    mUnk0C = id;
}

}  // namespace Event
