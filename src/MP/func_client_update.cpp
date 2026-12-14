#include "MP/func_client_update.h"

namespace MP {

int func_client_update::GetPayloadSize() const { return 52; }  // 0x805009C0
int func_client_update::GetMessageId() const { return 33; }  // 0x805009C8
int func_client_update::GetFlag() const { return 1; }  // 0x805009D0

}  // namespace MP
