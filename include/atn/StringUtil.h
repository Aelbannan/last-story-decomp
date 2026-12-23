#pragma once
#ifndef ATN_STRINGUTIL_H
#define ATN_STRINGUTIL_H

#include <stddef.h>

// String, file and number helpers of namespace atn. The function names are in LastWorld_tools.rso; the name of the
// original header is unknown.
namespace atn {

int atoi(const char* str);                                      // 0x800DC12C
int atoi(const wchar_t* str);                                   // 0x800DC1DC
float atof(const char* str);                                    // 0x800DC288
void swprintf(wchar_t* buffer, const wchar_t* format, ...);     // 0x800DD3FC, no size argument
char* FileReadBuffer(const char* name, unsigned int& size, bool arg2);  // 0x8006BA8C

namespace math {

float DegreeToRadian(float degree);  // 0x801125F8

}  // namespace math

}  // namespace atn

// First token of text: skips the characters in delimiters, returns the start and stores the length, null at the end
// of the text. The name is unknown.
extern "C" const char* fn_8007A994(const char* text, const char* delimiters, int* length);

#endif  // ATN_STRINGUTIL_H
