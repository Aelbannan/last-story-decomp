#pragma once
#ifndef DB_SPTEXT_H
#define DB_SPTEXT_H

#include "CharaStatus.h"

extern "C" {
void fn_8021B060();  // reads /boot/sp_types_text_xx.u16
void fn_8021B2F8();  // reads /boot/sp_conds_text_xx.u16
void fn_8021C3F4();  // reads /boot/sp_text_xx.u16

// These write the text and return 1, or return 0 if there is none.
int fn_8021BE98(wchar_t* text, const db::wp::SP* sp);       // effect of a skill of a weapon
int fn_8021BFA0(wchar_t* text, int condition, int argument);  // condition of the effect
int fn_8021C6A4(wchar_t* text, const db::wp::SP* sp);       // the whole skill
}

#endif  // DB_SPTEXT_H
