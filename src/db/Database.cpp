#include "db/Database.h"

#include "GameTextList.h"
#include "db/ArrowSet.h"
#include "db/BattleEffSe.h"
#include "db/BgmIdTable.h"
#include "db/CharaParam.h"
#include "db/ColliAttrTable.h"
#include "db/ColorPalette.h"
#include "db/CostumeEdit.h"
#include "db/EquipParam.h"
#include "db/EventTable.h"
#include "db/Growth.h"
#include "db/InitSetting.h"
#include "db/Item.h"
#include "db/ItemRare.h"
#include "db/LevelEquip.h"
#include "db/MapEnvSe.h"
#include "db/MapLink.h"
#include "db/MapTable.h"
#include "db/MarketPrice.h"
#include "db/MemberTable.h"
#include "db/MotionTable.h"
#include "db/PlayerPriority.h"
#include "db/RandomItemTable.h"
#include "db/ReverbPresetParam.h"
#include "db/Skill.h"
#include "db/SpText.h"
#include "db/StrategyAiTable.h"
#include "db/TreasureBoxParam.h"
#include "db/TreasureTable.h"
#include "db/TutorialInfo.h"
#include "db/VoiceLength.h"
#include "db/VoiceTable.h"

// Reads all tables of the database. The file name is descriptive.

extern "C" void fn_80207F80() {
    fn_80208BE0();
    fn_80209960();
    fn_80204E54();
    fn_80206F44();
    fn_8020DF88();
    fn_80204958();
    fn_8020FDEC();
    fn_80217E18();
    fn_8021996C();
    fn_80210ACC();
    fn_8020AFF4();
    fn_80216CD0();
    db::Event::Table::Instance()->Load();
    fn_80209300();
    fn_802196D0();
    fn_80207CC0();
    fn_80210244();
    db::LoadGrowthCurve();
    fn_802078C4();
    fn_8021F47C();
    fn_8020A90C();
    fn_8021CCC4();
    fn_80208144();
    fn_8021E0B0();
    fn_8021EB04();
    fn_8020C028();
    fn_8021F100();
    fn_80218BD4();
    fn_8021414C();
    fn_8020B2BC();
    fn_8020BB0C();
    fn_80207310();
    fn_8021CF8C();
    fn_8021DBEC();
    fn_802179FC();
    fn_8021AAB8();
    fn_8021ED08();
    fn_8020D688();
    fn_8020DB58();
    fn_8021B060();
    fn_8021B2F8();
    fn_8021C3F4();
    fn_802150F0();
    fn_802189EC();
    fn_80217778();
    fn_802144A8();
    fn_802130BC();
}
