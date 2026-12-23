#ifndef MSL_WMEM_H
#define MSL_WMEM_H

#include <types.h>

wchar_t* wmemcpy(wchar_t* dest, const wchar_t* src, size_t n);
wchar_t* wmemmove(wchar_t* dest, const wchar_t* src, size_t n);
wchar_t* wmemchr(wchar_t* s, wchar_t c, int n);
int wmemcmp(const wchar_t* s1, const wchar_t* s2, size_t n);
void* memmove(void*, const void*, size_t);

#endif
