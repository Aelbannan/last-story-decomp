#pragma once
#ifndef CAMPCOMMON_H
#define CAMPCOMMON_H

#include "atn/Color.h"

struct MenuTextId;

namespace db {
class Item;
}

// Helpers of the menus (src/CampCommon.cpp). The name of the header is descriptive. The other functions of the file are
// declared in GameTextList.h (0x80116FC0) and atn/SE.h (0x80117228).

extern const atn::Color lbl_807C7898;  // for a better value
extern const atn::Color lbl_807C78A8;  // for a worse one
extern const atn::Color lbl_807C78B8;  // for the same one, in the equipment page
extern const atn::Color lbl_807C78C8;  // for the same one, in the shop

const wchar_t* fn_80116EB8(const MenuTextId* text);                        // 0x80116EB8: the text of a reference
const wchar_t* fn_801170C8(int list, int index, const wchar_t* argument);  // 0x801170C8: a menu text with an argument
const char* fn_80117200(int index);                   // 0x80117200: name of a value of the status page
int fn_80117214(int index);                           // 0x80117214: index in Inventory::UnkD380 for a palette place
int fn_8011728C(int category, const db::Item* item);  // 0x8011728C: is the item in a category of the menu
int fn_801173A8(const db::Item* item);                // 0x801173A8: place of the category of an item, 100 for none
const wchar_t* fn_8011745C(int category);             // 0x8011745C: name of a category

#endif  // CAMPCOMMON_H
