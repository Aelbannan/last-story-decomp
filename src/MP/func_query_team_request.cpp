#include "MP/func_query_team_request.h"

namespace MP {

int func_query_team_request::GetPayloadSize() const { return 2; }  // 0x805008E8
int func_query_team_request::GetMessageId() const { return 42; }  // 0x805008F0
int func_query_team_request::GetFlag() const { return 1; }  // 0x805008F8

}  // namespace MP
