#include "MP/func_request_character.h"

namespace MP {

int func_request_character::GetPayloadSize() const { return 0; }  // 0x805008D0
int func_request_character::GetMessageId() const { return 43; }  // 0x805008D8
int func_request_character::GetFlag() const { return 0; }  // 0x805008E0

}  // namespace MP
