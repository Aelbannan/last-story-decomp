#include "Event/Action.h"
#include "MemoryTag.h"

namespace Event {

// Attributes of a channel in the file of the sequence.
static ActionType::Param s_ChannelParams[] = {
    {"name", fn_800DC880("name", 0), 28, ""},
    {"type", fn_800DC880("type", 0), 32, 0},
    {"action_num", fn_800DC880("action_num", 0), 0, 0},
};

Channel::Channel(Section* section) : mSection(section), mUnk0C(0), mUnk10(1) {}

Action* Channel::fn_8053A514(int index) {
    mActions.push_back(boost::shared_ptr<Action>(new (MEMORY_TAG_4, "", "", 0) Action(this, index)));
    return mActions.back().get();
}

}  // namespace Event
