#include "MP/func_client_timeout.h"

namespace MP {

int func_client_timeout::GetPayloadSize() const { return 1; }  // 0x80500978
int func_client_timeout::GetMessageId() const { return 36; }  // 0x80500980
int func_client_timeout::GetFlag() const { return 1; }  // 0x80500988

}  // namespace MP
