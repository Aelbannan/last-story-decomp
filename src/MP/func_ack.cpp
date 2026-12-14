#include "MP/func_ack.h"

namespace MP {

int func_ack::GetPayloadSize() const { return 9; }  // 0x80500900
int func_ack::GetMessageId() const { return 41; }  // 0x80500908
int func_ack::GetFlag() const { return 0; }  // 0x80500910

}  // namespace MP
