#ifndef _MSL_EXTRAS_H
#define _MSL_EXTRAS_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Functions of MSL_Common/extras.c that are not in the C standard.
char* strupr(char* str);                             // changes the text to upper case
char* itoa(int value, char* str, int radix);         // the number as text, returns str
wchar_t* fn_8068B2A0(int value, wchar_t* str, int radix);  // the same for wide strings, probably _itow

#ifdef __cplusplus
}
#endif

#endif
