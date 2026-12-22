#pragma once
#ifndef ATN_STRINGUTIL_H
#define ATN_STRINGUTIL_H

#include <stddef.h>

// String and file helpers of namespace atn. The function names are in LastWorld_tools.rso; the name of the
// original header is unknown.
namespace atn {

int atoi(const char* str);                                      // 0x800DC12C
int atoi(const wchar_t* str);                                   // 0x800DC1DC
float atof(const char* str);                                    // 0x800DC288
void swprintf(wchar_t* buffer, const wchar_t* format, ...);     // 0x800DD3FC, no size argument
char* FileReadBuffer(const char* name, unsigned int& size, bool arg2);  // 0x8006BA8C

}  // namespace atn

#endif  // ATN_STRINGUTIL_H
