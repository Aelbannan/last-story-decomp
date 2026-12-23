#pragma once
#ifndef ATN_LINEBREAK_H
#define ATN_LINEBREAK_H

// Where a line of a text may end. The name of the file is descriptive.

// Can a line that begins at start end in front of the character at text?
bool fn_800DF22C(const wchar_t* text, const wchar_t* start);
// Start of the next line, null at the end of the text.
const wchar_t* fn_800DFADC(const wchar_t* text);

#endif  // ATN_LINEBREAK_H
