#include "MP/func_bot_on_team.h"

namespace MP {

int func_bot_on_team::GetPayloadSize() const { return 16; }  // 0x80500918
int func_bot_on_team::GetMessageId() const { return 40; }  // 0x80500920
int func_bot_on_team::GetFlag() const { return 1; }  // 0x80500928

}  // namespace MP
