#include "Event/Action.h"
#include "Event/FullName.h"
#include "MemoryTag.h"

namespace Event {

// Attributes of a channel in the file of the sequence.
static const ActionType::Param s_ChannelParams[] = {
    {"name", fn_800DC880("name", 0), 28, ToParamDefault("")},
    {"type", fn_800DC880("type", 0), 32, ToParamDefault(0)},
    {"action_num", fn_800DC880("action_num", 0), 0, ToParamDefault(0)},
};

Channel::Channel(Section* section) : mSection(section), mUnk0C(0), mUnk10(1) {}

Action* Channel::fn_8053A514(int index) {
    mActions.push_back(boost::shared_ptr<Action>(new (MEMORY_TAG_4, "", "", 0) Action(this, index)));
    return mActions.back().get();
}

// Removed by the linker. Reconstructed from the "." and the two errors of basic_string at 0x8075DA3D, behind the texts of
// the function above and in front of __sinit; Label, Section, Action and Cut have the same; the name and body are not proven.
std::string GetFullName(const Channel* channel) {
    std::string name = GetFullName(channel->mSection);
    name += ".";
    name += channel->GetName();
    return name;
}

}  // namespace Event
