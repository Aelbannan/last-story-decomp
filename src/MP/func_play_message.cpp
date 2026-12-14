#include "MP/func_play_message.h"

namespace MP {

int func_play_message::GetPayloadSize() const { return 8; }  // 0x80500F50
int func_play_message::GetMessageId() const { return 9; }  // 0x80500F58
int func_play_message::GetFlag() const { return 1; }  // 0x80500F60

}  // namespace MP
