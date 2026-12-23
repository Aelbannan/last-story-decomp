#pragma once
#ifndef DB_DATABASE_H
#define DB_DATABASE_H

// All records and lookups of the parameter tables. The function and type names are in
// LastWorld_tools.rso; the names of the original headers are unknown.
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/EventTable.h"
#include "db/Growth.h"
#include "db/Item.h"
#include "db/MapTable.h"
#include "db/Skill.h"
#include "db/TreasureTable.h"
#include "db/VoiceTable.h"

// Loaders whose files are not written yet.
extern "C" {
void fn_80217E18();
void fn_802196D0();  // reads /boot/reverb_preset_param.csv
void fn_80210244();  // reads /boot/init_setting.csv
void fn_8021F47C();  // reads the table of the voices
void fn_8020A90C();  // reads the parameters of the chases
void fn_8021CCC4();  // reads /boot/strategy_ai_table.csv
void fn_8021EB04();  // reads /boot/treasure_list.csv
void fn_8020C028();  // creates the GameTextList
void fn_8021F100();  // reads /boot/voice_length_table_xx.csv
void fn_8021414C();  // reads /boot/level_equip_table.csv
void fn_8021CF8C();  // reads /boot/random_item_table.csv
void fn_8021DBEC();  // reads /boot/marchant_item_table.csv
void fn_802179FC();  // reads /boot/member_list.csv and member_camp_list.csv
void fn_8021ED08();  // reads /boot/tutorial_table_xx.u16
void fn_8020D688();  // reads database/cosedit/option/option_parts.csv
void fn_8020DB58();  // reads database/cosedit/option/pc_set_%c_level.csv
void fn_8021B060();  // reads /boot/sp_types_text_xx.u16
void fn_8021B2F8();  // reads /boot/sp_conds_text_xx.u16
void fn_8021C3F4();  // reads /boot/sp_text_xx.u16
void fn_802150F0();  // reads /boot/maplink_jump.csv, maplink_disp.csv and maplink_name_xx.u16
void fn_802189EC();  // reads /boot/player_protector_priority.csv and player_weapon_priority.csv
void fn_80217778();  // reads /boot/market_price.csv
void fn_802144A8();  // reads /boot/map_envse_table.csv and loading_envse_table.csv
void fn_802130BC();  // reads /boot/item_rare.csv

void fn_80207F80();  // reads all tables, probably db::Create
}

#endif  // DB_DATABASE_H
