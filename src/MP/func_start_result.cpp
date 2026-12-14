#include "MP/func_start_result.h"

namespace MP {

int func_start_result::GetPayloadSize() const { return 20; }  // 0x80500780
int func_start_result::GetMessageId() const { return 57; }  // 0x80500788
int func_start_result::GetFlag() const { return 0; }  // 0x80500790

}  // namespace MP
