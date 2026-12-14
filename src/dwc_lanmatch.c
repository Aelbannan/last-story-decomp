#include "dwc_lanmatch.h"

char s_dwcLanmatchFileName[] = "dwc_lanmatch.c";
char s_cnSockErrorMsg[] = "cn_sockerror\n";

void cn_sockerror() {
    OSPanic(s_dwcLanmatchFileName, 471, s_cnSockErrorMsg);
}
