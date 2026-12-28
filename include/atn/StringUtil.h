#pragma once
#ifndef ATN_STRINGUTIL_H
#define ATN_STRINGUTIL_H

#include <stddef.h>
#include <string.h>

#include "std/basic_string.h"

// String, file and number helpers of namespace atn. The function names are in LastWorld_tools.rso; the name of the
// original header is unknown.
namespace atn {

int atoi(const char* str);                                      // 0x800DC12C
int atoi(const wchar_t* str);                                   // 0x800DC1DC
float atof(const char* str);                                    // 0x800DC288
float atof(const wchar_t* str);                                 // 0x800DC3CC
int swprintf(wchar_t* buffer, const wchar_t* format, ...);      // 0x800DD3FC, no size argument, returns the length
// The same for strings only, which the format selects by their number: %s0 to %s9.
int FormatStrings(wchar_t* buffer, const wchar_t* format, int count, ...);  // 0x800DD8A8, name descriptive
std::string Format(const char* format, ...);                    // 0x800DC980

// Inlined in 0x8004AE84 and 0x8037D4C0. The name is descriptive.
inline bool IsNotEmpty(const char* str) { return str != 0 && strlen(str) != 0; }

}  // namespace atn

// First token of text: skips the characters in delimiters, returns the start and stores the length, null at the end
// of the text. The name is descriptive.
extern "C" const char* FindToken(const char* text, const char* delimiters, int* length);  // 0x8007A994

// Wrappers of functions of the C library, their names are unknown.
extern "C" {
wchar_t* fn_800DC3C8(wchar_t* str, const wchar_t* separators, wchar_t** next);  // 0x800DC3C8: wcstok
char* fn_800DC978(char* str);                                                  // 0x800DC978: changes the text to upper case
char* fn_800DC97C(int value, char* text, int base);                            // 0x800DC97C: itoa
}

#endif  // ATN_STRINGUTIL_H
