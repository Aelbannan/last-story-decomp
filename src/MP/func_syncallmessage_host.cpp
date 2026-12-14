#include "MP/func_syncallmessage_host.h"

namespace MP {

int func_syncallmessage_host::GetPayloadSize() const { return 109; }  // 0x805007E0
int func_syncallmessage_host::GetMessageId() const { return 54; }  // 0x805007E8
int func_syncallmessage_host::GetFlag() const { return 0; }  // 0x805007F0

}  // namespace MP
