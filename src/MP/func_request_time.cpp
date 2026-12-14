#include "MP/func_request_time.h"

namespace MP {

int func_request_time::GetPayloadSize() const { return 1; }  // 0x80500738
int func_request_time::GetMessageId() const { return 61; }  // 0x80500740
int func_request_time::GetFlag() const { return 0; }  // 0x80500748

}  // namespace MP
