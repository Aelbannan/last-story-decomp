#include "MP/func_resolve_team_balance.h"

namespace MP {

int func_resolve_team_balance::GetPayloadSize() const { return 1; }  // 0x805009D8
int func_resolve_team_balance::GetMessageId() const { return 32; }  // 0x805009E0
int func_resolve_team_balance::GetFlag() const { return 1; }  // 0x805009E8

}  // namespace MP
