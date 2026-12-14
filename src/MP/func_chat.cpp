#include "MP/func_chat.h"

namespace MP {

int func_chat::GetPayloadSize() const { return 4; }  // 0x80500840
int func_chat::GetMessageId() const { return 50; }  // 0x80500848
int func_chat::GetFlag() const { return 0; }  // 0x80500850

}  // namespace MP
