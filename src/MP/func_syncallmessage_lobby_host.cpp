#include "MP/func_syncallmessage_lobby_host.h"

namespace MP {

int func_syncallmessage_lobby_host::GetPayloadSize() const { return 109; }  // 0x805007C8
int func_syncallmessage_lobby_host::GetMessageId() const { return 63; }  // 0x805007D0
int func_syncallmessage_lobby_host::GetFlag() const { return 0; }  // 0x805007D8

}  // namespace MP
