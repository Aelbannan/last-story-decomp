#include "GameTask.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "AIManager.h"
#include "ArenaTask.h"
#include "Arms.h"
#include "AttackInfo.h"
#include "BattleResult.h"
#include "BattleTask.h"
#include "ChaseManager.h"
#include "ColliAttrManager.h"
#include "Config.h"
#include "CrossbowMenuTask.h"
#include "EnemyManager.h"
#include "EnvSeManager.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "FriendManager.h"
#include "GameBgm.h"
#include "GameEventScript.h"
#include "GameOverTask.h"
#include "GameMessageWindow.h"
#include "GamePauseTask.h"
#include "GameSaveBackground.h"
#include "GameSoundControl.h"
#include "GameTextMessageWindow.h"
#include "GameTimer.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "HomeButtonMenu.h"
#include "Inventory.h"
#include "LibraryTask.h"
#include "LogMessageTask.h"
#include "MP/Manager2.h"
#include "MapManager.h"
#include "MapTask.h"
#include "MarketTask.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "MenuSaveTask.h"
#include "MiniMapTask.h"
#include "NewCampTask.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "PopupTask.h"
#include "SelectMember.h"
#include "SequenceRegister.h"
#include "SetConfig.h"
#include "ShopBuySell.h"
#include "ShopColor.h"
#include "ShopIdentify.h"
#include "ShopUpGrade.h"
#include "SkillEffectManager.h"
#include "SongManager.h"
#include "TacView.h"
#include "TownTask.h"
#include "TutorialPopup.h"
#include "TutorialTask.h"
#include "atn/AudioDevice.h"
#include "atn/EffectManager.h"
#include "atn/ErrorMessage.h"
#include "atn/File.h"
#include "atn/FadeCapture.h"
#include "atn/FadeColor.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/IRenderLayer.h"
#include "atn/Keyboard.h"
#include "atn/Loader.h"
#include "atn/MatrixUtil.h"
#include "atn/NandManager.h"
#include "atn/Pad.h"
#include "atn/PostFxManager.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/MemoryManager.h"
#include "atn/SE.h"
#include "atn/Scene.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "atn/WiiPad.h"
#include "atn/ColliBase.h"
#include "chr/ControlBase.h"
#include "chr/ControlWall.h"
#include "db/CharaParam.h"
#include "db/Growth.h"
#include "db/MotionCommandCommon.h"
#include "db/MapTable.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"
#include "std/algorithm_more.h"
#include "std/vector.h"

#include <revolution/os/OSTime.h>
#include <revolution/vi/vi.h>

// Data of an entry of the table at 0x8087F030 with the two camera files of a special attack. The type name is unknown.
struct Unk800EFB78 {
    unsigned char mUnk00[0x34];  // +0x00, unknown
    atn::LH_Xsca mUnk34;         // +0x34
    atn::LH_Xsca mUnk3C;         // +0x3C
};

// Record of the table at 0x8087F340, sizeof 0xEC (0x8021F09C). The type name is unknown.
struct TutorialParam {
    int mUnk00;                 // +0x00, number, a global flag
    int mUnk04;                 // +0x04, not 0: shown in a TutorialPopup, else by a TutorialTask
    unsigned char mUnk08[0xE4];  // +0x08, unknown
};

// Result of 0x80216544: a start point. The type name is unknown.
struct Unk80216544 {
    unsigned char mMapType;   // +0x00
    unsigned char mMapId;     // +0x01
    unsigned char mMapSubId;  // +0x02
    int mPointId;             // +0x04
};

// Times of the start of the game (0x80366E54). The type name is unknown.
struct Unk8087F534 {
    void Start() { mUnk60 = OSGetTime(); }
    void End() {
        mUnk68 = OSGetTime();
        s64 time = mUnk68 - mUnk60;
        mUnk70 = time;
    }
    unsigned char mUnk00[0x60];  // +0x00, unknown
    s64 mUnk60;               // +0x60, start
    s64 mUnk68;               // +0x68, end
    s64 mUnk70;               // +0x70, difference
};

// Object of 0x80363CE4. The type name is unknown.
struct Unk8087F420 {
    void SetUnk18(int a) {
        mUnk18 = a;
        mUnk1C = a;
    }
    unsigned char mUnk00[0xC];  // +0x00, unknown
    int mUnk0C;                 // +0x0C
    int mUnk10[2];              // +0x10, unknown
    int mUnk18;                 // +0x18
    int mUnk1C;                 // +0x1C
};

extern const atn::Vector3 lbl_807C6B90;

// Functions of other files that are not decompiled yet.
extern "C" {
void fn_80017060(AIManager* manager);
int fn_80116E7C(Event::Camera* camera);
int fn_80123C7C(ConfigKeyInput* input, int button);
void fn_80239C14(atn::EffectManager* manager);
void fn_8023A5A8(atn::EffectManager* manager, int a);
void fn_8023AE34(atn::EffectManager* manager, int a, int b, int c);
void fn_8035E858(EnvSeManager* manager);
void fn_803606CC(EnvSeManager* manager, int a, int b, int frame);
void fn_80360780(EnvSeManager* manager, int enable, int flags, int frame);
void fn_803D11B4(GameUI* ui);
void fn_803E32EC(GameUI* ui);
void fn_803E454C(GameUI* ui);
void fn_8046F8B8(atn::Loader* loader, const unsigned int* files, int num);
void fn_8046F96C(atn::Loader* loader, const unsigned int* files, int num);
void fn_80470364(atn::MotionSetRefHolder* holder, const char* path, int a, int b, int c);
void fn_8047F91C(Event::Manager* manager);
void fn_8047F994(Event::Manager* manager, int a, int b);
void fn_804805B4(Event::Manager* manager);
void fn_80483714(Event::Manager* manager, int a, int b);
void fn_8049D52C(char* name, int mapType, int mapId, int mapSubId);
void fn_804A5E40(MenuCommonTask* menu, int a, const atn::Vector3& position, int b);
Event::Cut* fn_80541214(Event::Sequence* sequence);
void fn_80547A24(NpcManager* manager);
void fn_80547A88(NpcManager* manager);
void fn_8054A0A0(PlayerManager* manager, PlayerTask* player, int a);
void fn_8054A39C(PlayerManager* manager);
void fn_8054AF0C(PopupTask* popup);
void fn_8056C3DC(Unk5590* a);
void fn_805BA358(TutorialTask* tutorial, const atn::Camera* camera);
void fn_800C7F08(atn::SoundManager::Listener* listener, const atn::Vector3& position, const atn::Vector3& rotation);
void fn_800CF45C(atn::SoundManager* manager, int a, int b);
void fn_800D0240(atn::SoundManager* manager, int category, float volume, int frame);
void fn_800D2494(atn::Task* task);
void fn_800D8448(atn::CompositeIntensityTintMulti::Result* result);
void fn_800D8458(atn::CompositeIntensityTintMulti::Result* result);
void fn_800EBD00(PlayerTask* player, int mapType, int oldMapType);
int fn_800EBE84(PlayerTask* player);
void fn_800EFA18(int mapType, int mapId);
void fn_800F13B0(BattleResult* result);
void fn_800F3170(BattleTask* battle);
void fn_800F3D28(BattleTask* battle);
OSCalendarTime fn_8004B20C();
void fn_8004829C(atn::AudioDevice* device, const char* const* keys, int num);
void fn_8006D0C8(atn::Font* font, int town);
void fn_800AFEBC(atn::PostFxManager::Unk118* a, int b);
void fn_800CDF84(atn::SoundManager* manager);
void fn_800EF588(int mapType, int mapId);
BattleResult* fn_800EFF68(atn::Task* parent);
void fn_800F2C9C(BattleTask* battle);
void fn_80212790();
int fn_80214394(int level, int kind);                // number of a weapon
int fn_802143EC(int level, int kind, int no);        // number of an armor
int fn_8021446C(int level, int kind);                // number of a second weapon
void fn_80218268(int mapType, int mapId, int mapSubId);
void fn_80239798(atn::Task* parent, int a, int b, int c, int d);
void fn_8023A678(atn::EffectManager* manager, int num);
EnemyManager* fn_80334B38(atn::Task* parent);
void fn_8036097C(EnvSeManager* manager, int mapType, int mapId, int mapSubId, int pointId, GameSaveData* data);
int fn_80360A2C(EnvSeManager* manager);
void fn_803B3C10(GameMessageTable* table, const char* path);
int fn_803B3CA8(GameMessageTable* table);
void fn_803BAD6C(GameTask::Unk5628* a);
void fn_803BE590(GameSaveData* data);
void fn_803BE670(GameSaveData* data);
void fn_803BE6B8(GameSaveData* data);
unsigned int fn_803CE148();
unsigned int fn_803CE154();
int fn_803CE160(int mapType, int mapId, int mapSubId);
GameUI* fn_803CE910(atn::Task* parent);
void fn_803D022C(GameUI* ui);
void fn_803D0B20(GameUI* ui);
void fn_803D164C(GameUI* ui);
void fn_803D2194(GameUI* ui);
GameVoice* fn_803E836C(atn::Task* parent);
void fn_8047043C(atn::MotionSetRefHolder* holder, const char* path, int a, int b);
void fn_804A1DDC(atn::Task* parent);
MenuCommonTask* fn_804A29C4(atn::Task* parent);
NewCampTask* fn_8052A88C(atn::Task* parent);
NpcManager* fn_805477CC(atn::Task* parent);
void fn_80547984(NpcManager* manager);
int fn_80547B58(NpcManager* manager);
void fn_80549F18(PlayerManager* manager, int mapType);
void fn_8054A9AC(PopupTask* popup);
void fn_8057EF44(SetConfig* config);
TacView* fn_805A70F4(atn::Task* parent);
void fn_80016FB4(AIManager* manager);
void fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target, int a,
                 const atn::Vector3& b, int c, int d);  // applies the damage of a skill
void fn_80043D58(ArenaTask* arena, int a);
void fn_80097E80(atn::Model* model, int a);
void fn_800CFA28(atn::SoundManager* manager, int category, int pause, int a, int frame);
const char* fn_800EFE3C(int id);
void fn_800F0D14(BattleResult* result, int a);
const PlayerSkillParam* fn_80219074(const CharaTask* chara);  // for the level of the character
void fn_802328DC(int a);
void fn_8023A60C(atn::EffectManager* manager, int group);
void fn_8023A614(atn::EffectManager* manager, int group);
void fn_803786F0(GameTask::UnkD18* camera);
void fn_8037865C(GameTask::UnkD18* camera, CharaTask* chara, const atn::Vector3& position,
                 const atn::Vector3& rotation, int skillNum);
void fn_80378CAC(GameTask::UnkD18* camera);
void fn_803792F0(GameTask::UnkD18* camera);
void fn_803CDAE4(GameSoundControl* control);
void fn_803CDB68(GameSoundControl* control);
void fn_803CDC48(GameSoundControl* control);
void fn_803E0D84(GameUI* ui);
void fn_803E4950(GameUI* ui);
void fn_800EF8DC();
void fn_8004895C(atn::AudioDevice* device);
void fn_80049654(atn::AudioDevice* device);
void fn_800498D4(atn::AudioDevice* device);
void fn_800CE368(atn::SoundManager* manager);
void fn_800E426C(PlayerTask* player);
void fn_801E9EA4(CrossbowMenuTask* menu);
void fn_803D2A6C(GameUI* ui);
void fn_803D83A8(GameUI* ui);
void fn_803DAB4C(GameUI* ui, int showIcon, int hide);
void fn_8056F2FC(Unk5590* a, int frame);
void fn_8037C69C(GameTask::UnkD18* camera);
void fn_803EE514(GimmickManager* manager);
void fn_803EE560(GimmickManager* manager);
void fn_804DA3F8(MP::Manager2* manager);
void fn_8056D8CC(Unk5590* a, int frame, int b, int c);
void fn_8056F5B8(Unk5590* a, int b);
void fn_80570258(Unk5590* a, int frame);
void fn_805704B0(Unk5590* a);
int fn_80570A50(Unk5590* a);
void fn_8059C330(SkillEffectManager* manager, int a);
void fn_8059D17C(SkillEffectManager* manager);
void fn_8059D26C(SkillEffectManager* manager, int a);
void fn_805AA4E8(TacView* view);
void fn_805ADC04(TacView* view);
void fn_805ADC14(TacView* view);
int fn_8006D3F8(atn::Font* font);
void fn_800A5B30(atn::Pad* pad, int frame);
void fn_800CFD18(atn::SoundManager* manager, atn::Task* task, int frame);
void fn_800F1378(BattleResult* result);
int fn_800F3490(BattleTask* battle);
void fn_801546F4(PlayerTask* player, int no, atn::Vector3 position, float length);
void fn_801E97DC(CrossbowMenuTask* menu);
const Unk80216544* fn_80216544(int id, int no);
const TutorialParam* fn_8021F09C(int no);  // 0 if there is none
void fn_80376B68(atn::Task* parent, int a);
void fn_803B6C88(GameTextMessageWindow* window, int now);
void fn_803BAAE0(GameTask::Unk5628* a);
void fn_803BDEE4(GameSaveData* data);
void fn_803BE8C0(GameSaveWriteBuffer* buffer, const GameSaveData* data, const OSCalendarTime& time);
void fn_803CDB64(GameSoundControl* control);
int fn_803D1574(GameUI* ui);
void fn_803E43B8(GameUI* ui, int a, int no);
void fn_803E4434(GameUI* ui, int a, int b);
void fn_803E4510(GameUI* ui);
void fn_803E63D0(GameUI* ui);
void fn_803EAC3C(GameVoice* voice, int a);
void fn_803EB4A8(GameVoice* voice, int a, int b);
void fn_803EBAC8(GameVoice* voice, int frame, int a);
void fn_80450B28();
void fn_80450B44();
void fn_8046ECDC(atn::Loader* loader, int a);
void fn_8047E528(Event::Manager* manager);
void fn_8054E520(PopupTask* popup);
void fn_80570A68(Unk5590* a);
void fn_805A2FD8(SongManager* manager, int a);
void fn_805AA738(TacView* view);
TutorialTask* fn_805B9F54(atn::Task* parent, int no, PlayerTask* player);
TutorialPopup* fn_805BC6CC(atn::Task* parent, int no, PlayerTask* player);
int fn_8004A1D4(atn::AudioDevice* device, int a);
int fn_8006A204(atn::FadeColor* fade);
int fn_800CFBA0(atn::SoundManager* manager, int category, int pause, int a, int frame);
int fn_800D089C(atn::SoundManager* manager, int category, int a);
void fn_800D0518(atn::SoundManager* manager, int a, float volume, int frame);
void fn_800E4278(PlayerTask* player, GameTask* game);
Unk800EFB78* fn_800EFB78(int id);
const AiNumbers* fn_8021CF08(int id, int no);
void fn_8035E7CC(EnvSeManager* manager);
void fn_80360B00(EnvSeManager* manager);
void fn_80378610(GameTask::UnkD18* camera, int type, CharaTask* chara, const atn::Vector3& position);
void fn_803786FC(GameTask::UnkD18* camera, int a);
void fn_80378CCC(GameTask::UnkD18* camera);
void fn_8037C690(GameTask::UnkD18* camera, atn::XscaData* a, atn::XscaData* b);
void fn_8037EF30(GameCamera* camera, int a, int b, float c);
void fn_8037F744(GameCamera* camera);
void fn_803CE070(GameSoundControl* control);
void fn_803E4100(GameUI* ui);
void fn_803E4478(GameUI* ui);
void fn_803E598C(GameUI* ui, int a, int b, int c);
void fn_80468F54(atn::Task* parent);
int fn_80481654(Event::Manager* manager);
int fn_80481668(Event::Manager* manager);
void fn_8048169C(Event::Manager* manager, int a);
void fn_804A2F98(MenuCommonTask* menu);
void fn_804A2FBC(MenuCommonTask* menu);
void fn_804A313C(MenuCommonTask* menu);
void fn_8052C10C(NewCampTask* camp, const NewCampTask::OpenOption* option);
void fn_8056B3D8(GameTask::Unk558C* a);
void fn_8056BD38(GameTask::Unk558C* a);
void fn_80570A18(Unk5590* a, int pause);
void fn_80570A44(Unk5590* a, int hide);
SelectMember* fn_80571630(atn::Task* parent, int a, int b);
void fn_80584FE8(atn::Task* parent, int shopType, int a, int b);
void fn_80586DB4(atn::Task* parent, int a, int b);
void fn_80588688(atn::Task* parent, int a, int b);
void fn_8058ABF8(atn::Task* parent, int a, int b, int c);
}

// Instances of other classes. The original names are unknown.
extern int lbl_8087DD64;
extern atn::PostFxManager* lbl_8087EF8C;
extern Unk8087F420* lbl_8087F420;
extern int lbl_8087F438;  // the time of the start is stored
extern GameSaveData* lbl_8087F460;  // save data for the next GameTask
extern int lbl_8087F470;
extern Unk8087F534* lbl_8087F534;
extern BattleResult* lbl_8087F040;
extern MenuSaveTask* lbl_8087F068;
extern GameOverTask* lbl_8087F440;
extern GameSoundControl* lbl_8087F480;
extern HomeButtonMenu* lbl_8087F4E8;
extern LibraryTask* lbl_8087F508;
extern MarketTask* lbl_8087F578;
extern PopupTask* lbl_8087F8A8;
extern ShopBuySell* lbl_8087F9C8;
extern ShopColor* lbl_8087F9D0;
extern ShopIdentify* lbl_8087F9D8;
extern ShopUpGrade* lbl_8087F9E0;
extern TacView* lbl_8087F9F8;

GameTask::StageSelectData GameTask::stageSelectData_;
GameTask* GameTask::instance_;

// Sounds of the debug menu.
static const char* const s_soundNames[] = {
    "SE_UI001_002", "SE_UI001_007", "SE_UI001_016", "SE_UICOM_003", "SE_UICOM_001", "SE_UI001_012", "SE_UI001_013",
};

// Flag that tells how far a dungeon is finished. The type name is unknown.
struct DungeonFlag {
    int mNo;     // +0x00, number from GetDungeonNo
    int mFlag;   // +0x04, global flag
    int mValue;  // +0x08, the dungeon is finished from this value on
};

// Global flag with the level of the enemies of a dungeon. The type name is unknown.
struct DungeonLevelFlag {
    int mNo;    // +0x00, number from GetDungeonNo
    int mFlag;  // +0x04, global flag
};

// The functions below are inlined everywhere; their names are descriptive.

// Number of a dungeon: "dg04_00" is 400. Dungeon 9 has different numbers for its parts.
static int GetDungeonNo(const char* name) {
    int no = -1;
    if (strncmp(name, "dg", 2) == 0) {
        int mapNo = atoi(name + 2);
        no = mapNo * 100;
        if (mapNo == 9 && strlen(name) >= 8) {
            no += atoi(name + 6);
        }
    }
    return no;
}

inline const DungeonFlag* FindDungeonFlag(const char* name) {
    static const DungeonFlag s_flags[] = {
        {902, 15, 100},  {912, 15, 100},  {1000, 16, 100}, {7100, 16, 100}, {1700, 17, 100}, {1800, 18, 100},
        {1100, 19, 100}, {700, 20, 100},  {300, 21, 100},  {2300, 22, 100}, {905, 23, 100},  {915, 23, 100},
        {906, 24, 100},  {916, 24, 100},  {4200, 25, 100}, {100, 26, 100},  {-1, -1, -1},
    };
    int no = GetDungeonNo(name);
    for (int i = 0; s_flags[i].mNo > 0; i++) {
        if (no == s_flags[i].mNo) {
            return &s_flags[i];
        }
    }
    return 0;
}

// Dungeons that can be entered again.
inline bool IsOpenDungeon(const char* name) {
    static const int s_dungeons[] = {
        400,  800, 902,  912,  1000, 7100, 4800, 600, 1700, 1800, 1900, 1100, 700,  300, 2000,
        2200, 2300, 905, 915,  3200, 6300, 2500, 2600, 906, 916,  4200, 6700, 100,  -1,
    };
    int no = GetDungeonNo(name);
    for (int i = 0; s_dungeons[i] > 0; i++) {
        if (no == s_dungeons[i]) {
            return true;
        }
    }
    return false;
}

// Dungeons that cannot be entered again when they are finished.
inline bool IsClosedDungeon(const char* name) {
    static const int s_dungeons[] = {800, 4800, 600, 300, 3200, -1};
    int no = GetDungeonNo(name);
    for (int i = 0; s_dungeons[i] > 0; i++) {
        if (no == s_dungeons[i]) {
            return true;
        }
    }
    return false;
}

inline int FindDungeonLevelFlag(const char* name) {
    static const DungeonLevelFlag s_flags[] = {
        {902, 203}, {912, 203}, {905, 204}, {915, 204}, {906, 205}, {916, 205}, {-1, -1},
    };
    int no = GetDungeonNo(name);
    for (int i = 0; s_flags[i].mNo > 0; i++) {
        if (no == s_flags[i].mNo) {
            return s_flags[i].mFlag;
        }
    }
    return -1;
}

// 0x8036555C. Areas without the user interface of the battles: the towns and some parts of the dungeons.
static bool fn_8036555C(int mapType, int mapId, int mapSubId) {
    if (mapType == 1) {
        return true;
    }
    if (mapType == 2) {
        switch (mapId) {
        case 16:
            return mapSubId != 3;
        case 27:
            return mapSubId == 1 || mapSubId == 2;
        case 15:
        case 55:
            if (mapSubId == 1) {
                return true;
            }
            return false;
        case 14:
        case 31:
        case 33:
        case 34:
        case 41:
        case 51:
            return mapSubId != 5 && mapSubId != 3;
        case 68:
            if (mapSubId == 1) {
                return true;
            }
            return false;
        case 43:
            if (mapSubId == 1) {
                return true;
            }
            return false;
        case 48:
        case 53:
        case 54:
        case 69:
            if (mapSubId == 1) {
                return true;
            }
            return false;
        }
    }
    return false;
}

// 0x8036562C. Areas where the NpcManager loads its characters.
static bool fn_8036562C(int mapType, int mapId, int mapSubId, int sceneNo) {
    if (mapType == 1) {
        return true;
    }
    if (mapType == 2) {
        switch (mapId) {
        case 15:
        case 55:
            if (mapSubId == 1) {
                return true;
            }
            return false;
        case 68:
            if (mapSubId == 1) {
                return true;
            }
            return false;
        case 48:
            if (mapSubId == 1) {
                return true;
            }
            return false;
        case 14:
        case 31:
        case 33:
        case 34:
        case 41:
        case 51:
            return mapSubId == 2 || mapSubId == 4 || mapSubId == 11;
        default:
            if (sceneNo >= 104000 && mapId == 8) {
                if (mapSubId == 1) {
                return true;
            }
            return false;
            }
            if (mapId == 71) {
                if (mapSubId == 1) {
                return true;
            }
            return false;
            }
            break;
        }
    }
    return false;
}

// Inlined in the constructor; the name is descriptive. The same test as 0x8036823C.
static bool IsTown(int mapType, int mapId, int mapSubId) {
    if (mapType == 1) {
        return true;
    }
    if (mapType == 2 && mapId == 68) {
        return mapSubId == 1;
    }
    return false;
}

// 0x80365708
GameTask* GameTask::SetTask(atn::Task* parent, const Option& option) {
    if (parent != 0 && instance_ == 0) {
        if (stageSelectData_.mEnable != 0) {
            instance_ = new (MEMORY_TAG_1, "", "", 0) GameTask(parent, stageSelectData_.mOption);
        } else if (lbl_8087F460 != 0) {
            Option saveOption(lbl_8087F460->mMapType, lbl_8087F460->mMapId, lbl_8087F460->mMapSubId);
            saveOption.mSaveData = lbl_8087F460;
            instance_ = new (MEMORY_TAG_1, "", "", 0) GameTask(parent, saveOption);
            if (lbl_8087F460 != 0) {
                delete lbl_8087F460;
                lbl_8087F460 = 0;
            }
        } else {
            instance_ = new (MEMORY_TAG_1, "", "", 0) GameTask(parent, option);
        }
    }
    return instance_;
}

// 0x803658B8
GameTask::GameTask(atn::Task* parent, const Option& option)
    : atn::Task(parent), mOption(option), mSceneNo(0), mChapter(0), mUnk10D8(0), mUnk10DC(0), mGamePauseTask(0),
      mUnk54E4(0), mUnk54E8(15), mUnk54EC(0), mFadeState(0), mUnk555C(0), mUnk5560(0), mUnk5564(0), mUnk5568(0),
      mUnk558C(new (MEMORY_TAG_1, "", "", 0) Unk558C), mUnk5590(0), mUnk5594(0), mUnk5598(0), mUnk55B0(0), mUnk55B4(0),
      mUnk55B8(0), mUnk55BC(0), mUnk5618(2), mUnk561C(2), mFadeColor(0), mFadeCapture(0),
      mUnk5628(new (MEMORY_TAG_1, "", "", 0) Unk5628), mUnk5638(1), mUnk563C(-1), mUnk5640(0), mUnk5644(0),
      mUnk5648(0), mUnk564C(0), mUnk5650(0), mUnk5654(0), mUnk5658(0.0f), mUnk565C(0), mUnk5660(0), mUnk5664(1),
      mUnk5668(0), mUnk566C(0), mUnk5670(0), mUnk5674(1), mCampTask(0), mUnk5680(0), mUnk5684(0), mUnk5688(-1),
      mUnk568C(-1), mUnk5694(0), mUnk5698(0), mUnk569C(0), mUnk56A0(0), mUnk56A4(0), mUnk56D0(0), mUnk56D4(0),
      mUnk56D8(0), mUnk56E4(0), mUnk56E8(-1), mTutorialTask(0), mTutorialPopup(0), mUnk5744(0), mUnk5748(0),
      mUnk574C(0), mSelectMember(0), mUnk5754(0), mUnk5758(0), mUnk575C(0), mUnk5760(0), mUnk5764(0) {
    if (lbl_8087F420 != 0) {
        lbl_8087F420->SetUnk18(1);
    }
    fn_8047043C(&mUnk5690, "preload/game_start_dg.pk", 0, 0);
    if (lbl_8087F420 != 0) {
        lbl_8087F420->SetUnk18(0);
    }
    if (lbl_8087EE98 != 0) {
        lbl_8087EE98->SetUnk9034(lbl_8087F610 == 0);
    }
    mSaveBuffer.reset(new (MEMORY_TAG_1, "", "", 0) GameSaveWriteBuffer);
    if (mOption.mSaveData != 0) {
        memcpy(mSaveBuffer->mData, mOption.mSaveData, sizeof(GameSaveData));
        mOption.mSaveData = mSaveBuffer->GetData();
        mOption.mSceneNo = mOption.mSaveData->mMap.mSceneNo;
        mOption.mMapType = mOption.mSaveData->mMapType;
        mOption.mMapId = mOption.mSaveData->mMapId;
        mOption.mMapSubId = mOption.mSaveData->mMapSubId;
        mOption.mUnk14 = 1;
        mUnk5630 = 0;
        mUnk5748 = 5;
    } else {
        mUnk5630 = 1;
    }
    mGameSaveBackground = GameSaveBackground::SetTask(this);
    if (lbl_8087F610 == 0) {
        if (mOption.mMapType == 2 && mOption.mMapId == 9) {
            mChapter = db::GetChapterTableInSubId(mOption.mMapType, mOption.mMapId, mOption.mMapSubId);
        } else {
            mChapter = db::GetChapterTable(mOption.mMapType, mOption.mMapId);
        }
    }
    if (lbl_8087F610 == 0) {
        fn_8057EF44(SetConfig::instance_);
    }
    fn_80212790();
    fn_80239798(parent, 0x240, 0x480, 8, 0x180);
    fn_8023A678(atn::EffectManager::instance_, option.mMapType == 1 ? 0x80 : 0x120);
    atn::EffectManager::instance_->mUnkF0 = 1;
    if (option.mMapType != 3 && option.mMapType != 4) {
        mGamePauseTask = GamePauseTask::SetTask(parent, this, mCamera);
    }
    MapManager::SetTask(this);
    PlayerManager::SetTask(this);
    fn_80334B38(this);
    fn_805477CC(this);
    FriendManager::SetTask(this);
    BattleTask::SetTask(this);
    AIManager::SetTask(this);
    ChaseManager::SetTask(this);
    Event::Manager::SetTask(this);
    fn_803CE910(this);
    fn_800EFF68(this);
    CrossbowMenuTask::SetTask(this);
    GimmickManager::SetTask(this);
    ColliAttrManager::SetTask(this);
    Inventory::fn_80442F10();
    EnvSeManager::SetTask(this);
    GameBgm::SetTask(this);
    fn_803E836C(this);
    GameTimer::SetTask(this);
    GameSoundControl::SetTask(this);
    fn_805A70F4(this);
    fn_804A1DDC(this);
    db::MotionCommandCommon::SetTask(this);
    fn_800CDF84(atn::SoundManager::instance_);
    atn::SoundManager::instance_->mUnk34D4 = 1;
    memset(mGlobalFlag, 0, sizeof(mGlobalFlag));
    memset(mLocalFlag, 0, sizeof(mLocalFlag));
    fn_803B3C10(&mUnk54F4, "/game_message/system_xx.u16");
    fn_804A29C4(this);
    if (lbl_8087F610 == 0) {
        mCampTask = fn_8052A88C(this);
    }
    if (atn::AudioDevice::GetInstance() != 0) {
        if (fn_803CE160(option.mMapType, option.mMapId, option.mMapSubId)) {
            atn::AudioDevice::GetInstance()->SetSoundHeap(fn_803CE154());
        } else {
            atn::AudioDevice::GetInstance()->SetSoundHeap(fn_803CE148());
        }
    }
    if (!fn_8036555C(option.mMapType, option.mMapId, option.mMapSubId)) {
        fn_800F2C9C(BattleTask::instance_);
        fn_8054A9AC(lbl_8087F8A8);
    }
    fn_800AFEBC(lbl_8087EF8C->GetUnk118(), IsTown(option.mMapType, option.mMapId, option.mMapSubId) ? 4 : 2);
    fn_800EF588(option.mMapType, option.mMapId);
    if (atn::AudioDevice::GetInstance() != 0 && lbl_8087F610 == 0) {
        const char* names[] = {"GROUP_SYSTEM", "GROUP_PC001"};
        fn_8004829C(atn::AudioDevice::GetInstance(), names, 2);
    }
    fn_803D022C(GameUI::instance_);
    if (!fn_8036555C(option.mMapType, option.mMapId, option.mMapSubId)) {
        fn_803D0B20(GameUI::instance_);
    }
    mFadeColor = atn::FadeColor::fn_8006A250(this, 10, 0xFF000000, 0);
    mFadeCapture = atn::FadeCapture::SetTask(this, 30, 0xFFFFFFFF, 0xFF000000, 0);
    mUnkD18.mUnk368 = &mCamera;
    mFadeColor->mTime = 0;
    mFadeColor->mStart = 0;
    mFadeColor->mDuration = 1;
    mFadeColor->mHold = 999999999;
    mFadeColor->mColorStart = 0xFF000000;
    mFadeColor->mColorEnd = 0xFF000000;
    mFadeColor->mDepth = 0.0f;
    mFadeColor->mActive = 1;
    fn_80370094(mOption.mSceneNo);
    mGlobalFlag[0] = 1;
    mGlobalFlag[44] = 1;
    Config::instance_->mCurrentLevel = 1;
    SetConfig::instance_->mUnk7C = 1;
    if (Config::instance_->mUnk194 != 0) {
        mGlobalFlag[290] = 1;
    }
    mGlobalFlag[30] = 1;
    if (mOption.mCallBack != 0) {
        mOption.mCallBack(this);
    }
    PlayerManager::instance_->SetTaskPause(1);
    EnemyManager::instance_->SetTaskPause(1);
    NpcManager::instance_->SetTaskPause(1);
    FriendManager::instance_->SetTaskPause(1);
    lbl_8087F580->SetTaskPause(1);
    if (mCampTask != 0) {
        mCampTask->SetTaskPause(1);
    }
    lbl_8087F120->SetTaskPause(1);
    mBattleCameraFile.VFunc01("/camera/battle/cm000_lv000_00.xsca");
    lbl_8087F4E8->mField04.mField84 = 0;
    if (lbl_8087F610 == 0) {
        lbl_8087F420->mUnk0C = 1;
        if (atn::WiiPad::instance_ != 0) {
            atn::WiiPad::instance_->mUnk40E0 = 1;
        }
    }
    fn_8037177C();
}

// 0x80366454
GameTask::~GameTask() {
    instance_ = 0;
    if (mGamePauseTask != 0) {
        mGamePauseTask->DeleteTask();
    }
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->mUnkF0 = 0;
        atn::EffectManager::instance_->mUnkCC = 0;
    }
    if (lbl_8087EE98 != 0) {
        lbl_8087EE98->SetUnk9034(1);
    }
    if (mUnk5590 != 0) {
        delete mUnk5590;
    }
    if (mUnk5628 != 0) {
        delete mUnk5628;
    }
    const unsigned int* files = (const unsigned int*)mNextSceneInfo.mFile.GetBuffer();
    unsigned int num = mNextSceneInfo.mFile.GetSize() / 4;
    if (files != 0) {
        fn_8046F96C(atn::Loader::sInstance, files, num);
        mNextSceneInfo.mFile.Release();
    }
    fn_800EF8DC();
    Inventory::fn_80442F68();
    if (atn::AudioDevice::GetInstance() != 0 && lbl_8087F610 == 0) {
        fn_8004895C(atn::AudioDevice::GetInstance());
    }
    if (atn::AudioDevice::GetInstance() != 0) {
        fn_80049654(atn::AudioDevice::GetInstance());
        fn_800498D4(atn::AudioDevice::GetInstance());
    }
    fn_800CE368(atn::SoundManager::instance_);
    atn::SoundManager::instance_->mUnk34D4 = 0;
    atn::SoundManager::instance_->mUnk2A10 = 0;
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->DeleteTask();
    }
    if (stageSelectData_.mEnable != 0) {
        stageSelectData_.mEnable = 0;
    }
    lbl_8087F460 = 0;
    atn::RenderManager::instance_->fn_800C16B4()->SetUnk074(0);
    atn::RenderManager::instance_->fn_800C16B4()->fn_800C289C(0);
    atn::RenderManager::instance_->mUnk54964 = 0;

    atn::RenderConfig::GetInstance()->ResetEffects();
    atn::RenderConfig::GetInstance()->ResetShadow();
    atn::RenderConfig::Unk374 param = atn::RenderConfig::instance_->fn_80366DA4();
    param.mUnk00 = 0;
    atn::RenderConfig::instance_->fn_80366DAC(param);
    atn::RenderConfig::instance_->fn_80366DF8(0);
    atn::RenderConfig::instance_->fn_80366E00(1.0f);

    if (lbl_8087F610 == 0 && lbl_8087F4E8 != 0) {
        lbl_8087F4E8->mField04.mField84 = 1;
    }
    if (atn::Pad::instance_ != 0) {
        fn_800A5B30(atn::Pad::instance_, 5);
    }
    VIEnableDimming(1);
    VISetTimeToDimming(0);
    if (lbl_8087F610 == 0) {
        fn_8057EF44(SetConfig::instance_);
        lbl_8087F420->mUnk0C = 0;
        if (atn::WiiPad::instance_ != 0) {
            atn::WiiPad::instance_->mUnk40E0 = 0;
        }
    }
    fn_800AFEBC(lbl_8087EF8C->GetUnk118(), 2);
}

// Inlined in 0x80366E54; the name is descriptive. Parameters of a member of the party, 0 if there is none.
static const CharaParam* GetPlayerParam(int playerType) {
    const CharaIdTable* table = db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(playerType));
    if (table != 0) {
        return db::GetCharaParam(table->mParamName);
    }
    return 0;
}

// 0x80366E54
bool GameTask::Query() {
    if (lbl_8087F438 == 0) {
        lbl_8087F438 = 1;
        lbl_8087F534->Start();
    }
    fn_8046ECDC(atn::Loader::sInstance, 1);
    if (mUnk10DC == 0) {
        if (IsChildTaskAllQueried() && !Inventory::instance_->fn_8044386C() && lbl_8087F470 == 0) {
            mUnk10DC++;
            if (mOption.mSaveData != 0) {
                fn_803BE590(mOption.mSaveData);
            } else if (mOption.mUnk18 == 0) {
                int level = 4;
                if (mChapter != 0) {
                    level = mChapter->mUnk54;
                }
                if (stageSelectData_.mEnable != 0) {
                    level += stageSelectData_.mUnk28;
                }
                for (int i = 0; i < 7; i++) {
                    const CharaParam* param = GetPlayerParam(i);
                    if (param != 0) {

                        int kind;
                        int armsType = param->mUnk11C;
                        kind = 0;
                        if (armsType == 3 || armsType == 4) {
                            kind = 1;
                        }
                        int arms = fn_80214394(level + param->mUnk78 - 4, kind);
                        Inventory::instance_->fn_8044D184(0, arms, 0, i);
                        if (armsType == 2) {
                            Inventory::instance_->fn_8044D184(1, arms, 0, i);
                        }
                        if (armsType == 1) {
                            Inventory::instance_->fn_8044D184(1, fn_8021446C(level + param->mUnk78 - 4, kind), 0, i);
                        }
                        int armor = fn_802143EC(level + param->mUnk78 - 4, kind, mOption.mMapId + i);
                        for (int j = 0; j < 4; j++) {
                            Inventory::instance_->fn_8044D0DC(j, armor, -1, i);
                        }
                    }
                }
            }
            if (stageSelectData_.mEnable != 0) {
                mUnk5698 = mUnk5694 = stageSelectData_.mUnk30;
                for (int i = 0; i < 8; i++) {
                    const StageSelectData::Unk38& flag = stageSelectData_.mUnk38[i];
                    if (flag.mUnk00 != -1) {
                        if (flag.mUnk00 == 1) {
                            SetGlobalFlag(flag.mUnk04, flag.mUnk08, 1);
                        } else {
                            SetLocalFlag(flag.mUnk04, flag.mUnk08);
                        }
                    }
                }
            } else if (mUnk5694 != 0) {
                mUnk5698 = mUnk5694;
            } else {
                UpdateDungeonFinished();
            }
            fn_80218268(mOption.mMapType, mOption.mMapId, mOption.mMapSubId);
            fn_80549F18(PlayerManager::instance_, mOption.mMapType);
            if (fn_8036562C(mOption.mMapType, mOption.mMapId, mOption.mMapSubId, mSceneNo)) {
                fn_80547984(NpcManager::instance_);
            }
            fn_8006D0C8(atn::Font::instance_, mOption.mMapType == 1);
            if (EnvSeManager::instance_ != 0) {
                fn_8036097C(EnvSeManager::instance_, mOption.mMapType, mOption.mMapId, mOption.mMapSubId,
                            mOption.mPointId, mOption.mSaveData);
            }
        }
    } else if (mUnk10DC == 1) {
        if (EnvSeManager::instance_ == 0 || !fn_80360A2C(EnvSeManager::instance_)) {
            mUnk10DC++;
        }
    } else if (mUnk10DC == 2) {
        if (PlayerManager::instance_->GetHead()->IsQueriedTask() && !fn_80547B58(NpcManager::instance_)) {
            fn_80470528(&mUnk5690);
            mUnk10DC++;
            mUnk10D8 = GameScene::SetTask(this, mOption.mMapType, mOption.mMapId, mOption.mMapSubId);
            if (mOption.mSaveData != 0) {
                mUnk10D8->mSaveData = mOption.mSaveData;
            }
            mUnk10D8->SetTaskPause(1);
        }
    } else {
        bool ready = true;
        if (mBattleCameraFile.IsLoading()) {
            ready = false;
        }
        if (fn_803B3CA8(&mUnk54F4)) {
            ready = false;
        }
        if (!IsChildTaskAllQueried()) {
            ready = false;
        }
        if (!PlayerManager::instance_->IsChildTaskAllQueried()) {
            ready = false;
        }
        if (!EnemyManager::instance_->IsChildTaskAllQueried()) {
            ready = false;
        }
        if (!NpcManager::instance_->IsChildTaskAllQueried()) {
            ready = false;
        }
        if (fn_803D1574(GameUI::instance_)) {
            ready = false;
        }
        if (fn_8006D3F8(atn::Font::instance_)) {
            ready = false;
        }
        if (ready) {
            PlayerManager::instance_->SetTaskPause(0);
            EnemyManager::instance_->SetTaskPause(0);
            NpcManager::instance_->SetTaskPause(0);
            FriendManager::instance_->SetTaskPause(0);
            lbl_8087F580->SetTaskPause(0);
            lbl_8087F580->FreezeTask();
            if (mCampTask != 0) {
                mCampTask->SetTaskPause(0);
                mCampTask->FreezeTask();
            }
            lbl_8087F120->SetTaskPause(0);
            if (mOption.mSaveData != 0) {
                fn_803BE670(mOption.mSaveData);
            }
            fn_8036CA60(mOption.mPointId);
            if (mOption.mSaveData != 0) {
                fn_803BE6B8(mOption.mSaveData);
                fn_8037EF30(&mCamera, 1, 1, -1.0f);
            }
            fn_80367A40(1);
            if (Config::instance_->mUnk07C != 0 && PlayerManager::instance_->FindByField50(1) != 0) {
                PlayerManager::instance_->SetMindows(1);
            }
            if (mOption.mSaveData == 0 && 100000 <= mSceneNo && mSceneNo < 403000) {
                SetGlobalFlag(287, 1, 0);
            }
            fn_803D164C(GameUI::instance_);
            fn_803D2194(GameUI::instance_);
            mFadeColor->mTime = 0;
            mFadeColor->mStart = 3;
            mFadeColor->mDuration = 10;
            mFadeColor->mHold = 0;
            mFadeColor->mColorStart = 0xFF000000;
            mFadeColor->mColorEnd = 0;
            mFadeColor->mDepth = 0.0f;
            mFadeColor->mActive = 1;
            mFadeState = 2;
            mUnk5760 = 4;
            lbl_8087F534->End();
            lbl_8087F438 = 0;
            if (stageSelectData_.mEnable != 0) {
                stageSelectData_.mEnable = 0;
            }
            if (lbl_8087F610 == 0) {
                lbl_8087F4E8->mField04.mField84 = 1;
            }
            if (IsFinishedDungeon(mOption.mMapType, mOption.mMapId, mOption.mMapSubId)) {
                PlayerTask* player = PlayerManager::instance_->GetHead();
                if (player != 0) {
                    const MapIdTable* table =
                        db::GetMapIdTableFromId(mOption.mMapType, mOption.mMapId, mOption.mMapSubId);
                    int level = player->mStatus.mUnkE8.mUnk78;
                    const ChapterTable* chapter = db::GetChapterTable(mOption.mMapType, mOption.mMapId);
                    if (chapter != 0 && table != 0) {
                        mGlobalFlag[281] = table->mUnkC0 + (int)(level * table->mUnkC4) - chapter->mUnk54;
                    }
                }
                for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                    if ((enemy->mUnk137C & 0x40) != 0x40) {
                        enemy->mStatus.CalcNakedParam();
                        enemy->mStatus.CalcBaseParam();
                    }
                }
            }
            lbl_8087DD64 = 15;
            return true;
        }
    }
    return false;
}

// 0x80367A40
void GameTask::fn_80367A40(int arg1) {
    bool changed = false;
    if (arg1 != 0) {
        if (Config::instance_->mPlayer.mUnk40 != 0 && mOption.mSaveData == 0 && mChapter != 0) {
            for (int i = 0; i < 7; i++) {
                db::GetCharaParam(db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(i))->mParamName);
                Inventory::instance_->mStatus[i].mUnk1A8.mUnk08 = mChapter->mUnk54 - 4;
            }
            if (stageSelectData_.mEnable != 0) {
                for (int i = 0; i < 7; i++) {
                    db::GetCharaParam(db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(i))->mParamName);
                    Inventory::instance_->mStatus[i].mUnk1A8.mUnk08 += stageSelectData_.mUnk28;
                }
                for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                    if (db::GetGrowthCurve(enemy->mParam->mUnkC8) != 0) {
                        enemy->mStatus.mUnk1A8.mUnk08 += stageSelectData_.mUnk2C;
                        enemy->mStatus.CalcNakedParam();
                        enemy->mStatus.CalcBaseParam();
                        enemy->mStatus.ResetHpMp();
                    }
                }
            }
            changed = true;
        }
    } else if (mNextSceneInfo.mUnk34 != 0) {
        fn_803BAD6C(mNextSceneInfo.mUnk34);
        if (mChapter != 0) {
            changed = true;
        }
    }
    if (changed) {
        if (arg1 != 0) {
            for (int i = 0; i < 7; i++) {
                const CharaParam* param =
                    db::GetCharaParam(db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(i))->mParamName);
                CharaStatusBase::Unk1A8& growth = Inventory::instance_->mStatus[i].mUnk1A8;
                int level = (int)growth.mUnk08 + param->mUnk78;
                db::GrowthCurve* curve = db::GetGrowthCurve(100);
                if (curve != 0) {
                    growth.mUnk0C = curve->mUnk40.Calculate(level) / 2.0f;
                    growth.mUnk10 = curve->mUnk04.Calculate(level) / 2.0f;
                    growth.mUnk14 = curve->mUnk10.Calculate(level) / 2.0f;
                    growth.mUnk18 = curve->mUnk1C.Calculate(level) / 2.0f;
                    growth.mUnk1C = curve->mUnk28.Calculate(level) / 2.0f;
                }
            }
        }
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            int type = db::GetPlayerTypeFromCharaId(player->mCharaId);
            if (0 <= type && type < 7) {
                player->mStatus.mUnk1A8 = Inventory::instance_->mStatus[type].mUnk1A8;
                player->mStatus.CalcNakedParam();
                player->mStatus.CalcBaseParam();
                player->mStatus.ResetHpMp();
                Inventory::instance_->mStatus[type] = player->mStatus;
                Inventory::instance_->mStatus[type].mOwner = 0;
                Inventory::instance_->mStatus[type].mUnk380.clear();
            }
        }
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        int type = db::GetPlayerTypeFromCharaId(player->mCharaId);
        if ((type < 0 || 7 <= type) && type != 9 && type != 10 && type != 12) {
            if (mChapter != 0 && player->mParam->mUnkC8 >= 0) {
                if (mGlobalFlag[283] > 0) {
                    const Config::DifficultyInfo& difficulty =
                        Config::instance_->mDifficulty[Config::instance_->mCurrentLevel];
                    int level = (int)(mChapter->mUnk58 * difficulty.mLevelMul + 0.2f);
                    level += difficulty.mLevelAdd;
                    player->mStatus.mUnk1A8.mUnk08 += (level + 4 < 60 ? 60 : level + 4) - 4;
                } else {
                    player->mStatus.mUnk1A8.mUnk08 += mChapter->mUnk54 - 4;
                }
            }
            player->mStatus.CalcNakedParam();
            player->mStatus.CalcBaseParam();
            player->mStatus.ResetHpMp();
        }
    }
}

// 0x8036823C
bool GameTask::fn_8036823C() const {
    if (mOption.mMapType == 1) {
        return true;
    }
    if (mOption.mMapType == 2 && mOption.mMapId == 0x44 && mOption.mMapSubId == 1) {
        return true;
    }
    return false;
}

// The functions below are inlined in LoopExecute; their names are descriptive.

// Can the characters of the next map be loaded before the scene ends.
static bool CanPreload(int oldMapType, int mapType, int mapId, int mapSubId) {
    if (mapId == 68 && mapSubId == 1) {
        return true;
    }
    if (mapId == 7 && mapSubId == 1) {
        return true;
    }
    if (mapType != oldMapType) {
        return false;
    }
    if (mapId == 15 || mapId == 55) {
        return false;
    }
    return true;
}

static bool IsFadeEnd(const atn::FadeCommon* fade) {
    return fade->mTime >= fade->mStart + fade->mDuration;
}

// 0x80368280
void GameTask::LoopExecute() {
    mUnk5744++;
    mUnk5744 = mUnk5744 < 107999970 ? mUnk5744 : 107999970;  // 999:59:59
    if (mUnk5748 != 0) {
        mUnk5748--;
    }
    mGlobalFlag[3280] = mUnk5744 / 30 / 60;

    if (mNextSceneInfo.mUnk2C != 0) {
        switch (mNextSceneInfo.mUnk2C) {
        case 1: {
            if (mFadeCapture->mActive == 0) {
                mFadeCapture->mActive = 1;
            }
            lbl_8087F534->Start();
            char name[0x100];
            fn_8049D52C(name, mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId);
            char path[0x100];
            sprintf(path, "flist/%s.flist", name);
            if (CanPreload(mNextSceneInfo.mUnk18, mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                           mNextSceneInfo.mMapSubId) &&
                mNextSceneInfo.mSaveData == 0 && mUnk5764 < 20 && Config::instance_->mFileListCache != 0 &&
                atn::FileExist(path)) {
                mUnk5764++;
                mNextSceneInfo.mFile.VFunc01(path);
                mNextSceneInfo.mUnk2C = 2;
                const MapIdTable* table = db::GetMapIdTableFromId(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                                                                  mNextSceneInfo.mMapSubId);
                if (table != 0 && table->mUnkB8 != 0) {
                    int charaId;
                    for (int i = 0; (charaId = table->mUnkB8[i]) >= 0; i++) {
                        if (charaId >= 199900 && charaId <= 199999) {
                            charaId = db::GetCharaIdFromPlayerType(Inventory::instance_->mUnk64A0[charaId % 100]);
                        }
                        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0;
                             player = player->GetNext()) {
                            if (charaId == player->mCharaId) {
                                player->fn_8017AD44(mNextSceneInfo.mUnk38, mNextSceneInfo.mUnk44);
                            }
                        }
                        for (NpcTask* npc = NpcManager::instance_->GetHead(); npc != 0; npc = npc->GetNext()) {
                            if (charaId == npc->mCharaId) {
                                npc->fn_8017AD44(mNextSceneInfo.mUnk38, mNextSceneInfo.mUnk44);
                            }
                        }
                        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0;
                             enemy = enemy->GetNext()) {
                            if (charaId == enemy->mCharaId) {
                                enemy->fn_8017AD44(mNextSceneInfo.mUnk38, mNextSceneInfo.mUnk44);
                            }
                        }
                    }
                    std::sort(mNextSceneInfo.mUnk38.begin(), mNextSceneInfo.mUnk38.end());
                    mNextSceneInfo.mUnk38.erase(
                        std::unique(mNextSceneInfo.mUnk38.begin(), mNextSceneInfo.mUnk38.end()),
                        mNextSceneInfo.mUnk38.end());
                    std::sort(mNextSceneInfo.mUnk44.begin(), mNextSceneInfo.mUnk44.end());
                    mNextSceneInfo.mUnk44.erase(
                        std::unique(mNextSceneInfo.mUnk44.begin(), mNextSceneInfo.mUnk44.end()),
                        mNextSceneInfo.mUnk44.end());
                    if (!mNextSceneInfo.mUnk38.empty()) {
                        fn_8046F8B8(atn::Loader::sInstance, &mNextSceneInfo.mUnk38[0], mNextSceneInfo.mUnk38.size());
                    }
                    for (unsigned int i = 0; i < mNextSceneInfo.mUnk44.size(); i++) {
                        fn_800D8448(mNextSceneInfo.mUnk44[i]);
                    }
                }
            } else {
                mUnk5764 = 0;
                mNextSceneInfo.mUnk2C = 3;
            }
            if (GameBgm::instance_ != 0 && mUnk10D8->GetMap() != 0) {
                GameBgm::instance_->fn_8037D684(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                                                mNextSceneInfo.mMapSubId);
            }
            if (EnvSeManager::instance_ != 0) {
                fn_8035E858(EnvSeManager::instance_);
            }
            break;
        }
        case 2:
            if (!mNextSceneInfo.mFile.IsLoading()) {
                {
                    const unsigned int* files = (const unsigned int*)mNextSceneInfo.mFile.GetBuffer();
                    unsigned int num = mNextSceneInfo.mFile.GetSize() / 4;
                    if (files != 0) {
                        fn_8046F8B8(atn::Loader::sInstance, files, num);
                    }
                }
                mNextSceneInfo.mUnk2C = 3;
            }
            break;
        case 3: {
            if (GameBgm::instance_ != 0 && GameBgm::instance_->IsChanging() && !GameBgm::instance_->fn_8037D34C()) {
                break;
            }
            if (mUnk54E4 == 14) {
                fn_805AA738(lbl_8087F9F8);
                instance_->fn_803743AC();
                mCamera.mUnk8E4 = 0;
                mCamera.SetMode(0);
            }
            BattleTask::instance_->SetTaskPause(1);
            lbl_8087EE68->FreezeTask();
            fn_80017060(lbl_8087EE68);
            MapManager::instance_->FreezeTask();
            fn_8054A0A0(PlayerManager::instance_, PlayerManager::instance_->GetUnk54(), 0);
            PlayerManager::instance_->GetHead()->fn_800EBA5C();
            fn_80218268(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId);
            if (mNextSceneInfo.mMapType != mNextSceneInfo.mUnk18) {
                fn_8006D0C8(atn::Font::instance_, mNextSceneInfo.mMapType == 1);
            }
            fn_8023A5A8(atn::EffectManager::instance_, 1);
            atn::EffectManager::instance_->SetTaskPause(1);
            PlayerManager::instance_->SetTaskPause(1);
            EnemyManager::instance_->SetTaskPause(1);
            NpcManager::instance_->SetTaskPause(1);
            fn_8059C330(SkillEffectManager::instance_, 1);
            SkillEffectManager::instance_->FreezeTask();
            fn_800F3D28(BattleTask::instance_);
            fn_800F13B0(lbl_8087F040);
            fn_8054E520(lbl_8087F8A8);
            LogMessageTask::instance_->mUnk48.clear();
            if (mNextSceneInfo.mSaveData != 0) {
                PlayerManager::instance_->DeleteAll();
                fn_80547A24(NpcManager::instance_);
            } else {
                fn_8054A39C(PlayerManager::instance_);
                if (!fn_8036562C(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId, mSceneNo)) {
                    fn_80547A24(NpcManager::instance_);
                }
            }
            EnemyManager::instance_->DeleteAll();
            fn_80547A88(NpcManager::instance_);
            mUnk10D8->fn_803CCD98();
            if (Event::Manager::s_Instance != 0) {
                fn_8047E528(Event::Manager::s_Instance);
                fn_80483714(Event::Manager::s_Instance, 0, 0);
                fn_804805B4(Event::Manager::s_Instance);
            }
            fn_800F1378(lbl_8087F040);
            mCamera.fn_803933A4();
            if (ChaseManager::sInstance != 0) {
                ChaseManager::sInstance->SetDirectionDraw(0);
                ChaseManager::sInstance->End();
            }
            mUnk5660 = 0;
            mUnk10D8->DeleteTask();
            mUnk10D8 = 0;
            mUnk5594 = 0;
            mUnk55A4 = 0;
            if (mUnk5590 != 0) {
                delete mUnk5590;
                mUnk5590 = 0;
                atn::EffectManager::instance_->mUnkCC = 0;
            }
            mUnk56D0 = 0;
            mUnk56D4 = 0;
            mUnk56D8 = 0;
            if (fn_8036555C(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId)) {
                fn_800F3170(BattleTask::instance_);
                fn_8054AF0C(lbl_8087F8A8);
                fn_803D11B4(GameUI::instance_);
            }
            fn_803E454C(GameUI::instance_);
            GameUI::instance_->SetTaskPause(1);
            if (lbl_8087F120 != 0) {
                fn_801E97DC(lbl_8087F120);
            }
            atn::RenderConfig::GetInstance()->fn_80366E00(1.0f);
            atn::RenderConfig::GetInstance()->fn_80366DF8(0);
            if (mNextSceneInfo.mMapType == 2 && mNextSceneInfo.mMapId == 9) {
                mChapter = db::GetChapterTableInSubId(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                                                      mNextSceneInfo.mMapSubId);
            } else {
                mChapter = db::GetChapterTable(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId);
            }
            mNextSceneInfo.mUnk2C = 4;
            if (mUnk54E4 == 6) {
                mUnk54E4 = 0;
            }
            break;
        }
        case 4: {
            if (atn::AudioDevice::GetInstance() != 0) {
                int oldHeap = fn_803CE160(mNextSceneInfo.mUnk18, mNextSceneInfo.mUnk1C, mNextSceneInfo.mUnk20);
                int newHeap = fn_803CE160(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId);
                if (oldHeap != newHeap) {
                    if (newHeap != 0) {
                        atn::AudioDevice::GetInstance()->SetSoundHeap(fn_803CE154());
                    } else {
                        atn::AudioDevice::GetInstance()->SetSoundHeap(fn_803CE148());
                    }
                }
            }
            if (mNextSceneInfo.mSaveData != 0) {
                fn_803BE590(mNextSceneInfo.mSaveData);
            }
            fn_8023A678(atn::EffectManager::instance_, mNextSceneInfo.mMapType == 1 ? 0x80 : 0x120);
            if (fn_8036562C(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId, mSceneNo) &&
                (mNextSceneInfo.mSaveData != 0 ||
                 !fn_8036562C(mNextSceneInfo.mUnk18, mNextSceneInfo.mUnk1C, mNextSceneInfo.mUnk20, mSceneNo))) {
                fn_80470364(&mUnk5690, "preload/change_dg_cache.pk", 0, 0, 1);
            } else if (mNextSceneInfo.mMapType != 1 && mNextSceneInfo.mUnk18 == 1) {
                fn_80470364(&mUnk5690, "preload/change_dg.pk", 0, 0, 1);
            } else if (!fn_8036555C(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId) &&
                       fn_8036555C(mNextSceneInfo.mUnk18, mNextSceneInfo.mUnk1C, mNextSceneInfo.mUnk20)) {
                fn_80470364(&mUnk5690, "preload/change_dg.pk", 0, 0, 1);
            }
            PlayerTask* player = PlayerManager::instance_->GetHead();
            if (player != 0) {
                int mapType = mNextSceneInfo.mMapType;
                if (mNextSceneInfo.mMapId == 68 && mNextSceneInfo.mMapSubId == 1) {
                    mapType = 1;
                }
                fn_800EBD00(player, mapType, mNextSceneInfo.mUnk18);
            } else {
                fn_80549F18(PlayerManager::instance_, mNextSceneInfo.mMapType);
            }
            if (fn_8036562C(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId, mSceneNo)) {
                fn_80547984(NpcManager::instance_);
            }
            if (EnvSeManager::instance_ != 0) {
                fn_8036097C(EnvSeManager::instance_, mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                            mNextSceneInfo.mMapSubId, mNextSceneInfo.mPointId, mNextSceneInfo.mSaveData);
            }
            mNextSceneInfo.mUnk2C = 5;
            break;
        }
        case 5:
            if (IsFadeEnd(mFadeCapture) || (mFadeState == 1 && IsFadeEnd(mFadeColor))) {
                if ((EnvSeManager::instance_ == 0 || !fn_80360A2C(EnvSeManager::instance_)) &&
                    PlayerManager::instance_->GetHead()->IsQueriedTask() &&
                    !fn_800EBE84(PlayerManager::instance_->GetHead()) && !fn_80547B58(NpcManager::instance_)) {
                    if (IsFinishedDungeon(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId)) {
                        PlayerTask* player = PlayerManager::instance_->GetHead();
                        if (player != 0) {
                            const MapIdTable* table =
                                db::GetMapIdTableFromId(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                                                        mNextSceneInfo.mMapSubId);
                            int level = player->mStatus.mUnkE8.mUnk78;
                            const ChapterTable* chapter =
                                db::GetChapterTable(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId);
                            if (chapter != 0 && table != 0) {
                                mGlobalFlag[281] = table->mUnkC0 + (int)(level * table->mUnkC4) - chapter->mUnk54;
                            }
                        }
                    }
                    mNextSceneInfo.mUnk2C = 6;
                }
                fn_8046ECDC(atn::Loader::sInstance, 1);
            }
            break;
        case 6:
            fn_800AFEBC(lbl_8087EF8C->GetUnk118(),
                        IsTown(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId) ? 4 : 2);
            fn_800EFA18(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId);
            if (!fn_8036555C(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId)) {
                fn_800F2C9C(BattleTask::instance_);
                fn_8054A9AC(lbl_8087F8A8);
                fn_803D0B20(GameUI::instance_);
            }
            mNextSceneInfo.mUnk2C = 7;
            fn_8046ECDC(atn::Loader::sInstance, 1);
            break;
        case 7:
            fn_8046ECDC(atn::Loader::sInstance, 1);
            if (!fn_800F3490(BattleTask::instance_) && !fn_803D1574(GameUI::instance_) &&
                lbl_8087F8A8->IsChildTaskAllQueried()) {
                fn_80470528(&mUnk5690);
                mNextSceneInfo.mUnk2C = 8;
            }
            break;
        case 8:
            fn_8046ECDC(atn::Loader::sInstance, 1);
            if (mNextSceneInfo.mSaveData != 0) {
                UpdateDungeonFinished();
            }
            mNextSceneInfo.mUnk28 = GameScene::SetTask(this, mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                                                       mNextSceneInfo.mMapSubId);
            if (mNextSceneInfo.mSaveData != 0) {
                mNextSceneInfo.mUnk28->mSaveData = mNextSceneInfo.mSaveData;
            }
            mNextSceneInfo.mUnk28->SetTaskPause(1);
            mNextSceneInfo.mUnk2C = 9;
            mUnk10D8 = mNextSceneInfo.mUnk28;
            break;
        case 9: {
            if (fn_8036FD4C() || fn_800EBE84(PlayerManager::instance_->GetHead())) {
                break;
            }
            BattleTask::instance_->SetTaskPause(0);
            lbl_8087EE68->MeltTask();
            MapManager::instance_->MeltTask();
            SkillEffectManager::instance_->MeltTask();
            atn::EffectManager::instance_->SetTaskPause(0);
            PlayerManager::instance_->SetTaskPause(0);
            EnemyManager::instance_->SetTaskPause(0);
            NpcManager::instance_->SetTaskPause(0);
            mUnk10D8 = mNextSceneInfo.mUnk28;
            if (mNextSceneInfo.mSaveData != 0) {
                fn_803BE670(mNextSceneInfo.mSaveData);
            } else {
                memset(mLocalFlag, 0, sizeof(mLocalFlag));
                memset(&mGlobalFlag[2200], 0, 0x400);
                memset(&mGlobalFlag[2500], 0, 0x400);
            }
            fn_8036CA60(mNextSceneInfo.mPointId);
            if (mNextSceneInfo.mSaveData != 0) {
                fn_803BE6B8(mNextSceneInfo.mSaveData);
                fn_8037EF30(&mCamera, 1, 1, -1.0f);
                mUnk5748 = 5;
            }
            fn_80367A40(0);
            fn_803D164C(GameUI::instance_);
            fn_803D2194(GameUI::instance_);
            fn_803E32EC(GameUI::instance_);
            GameUI::instance_->SetTaskPause(0);
            if (mUnk574C > 0) {
                mGlobalFlag[212] = 1;
                mGlobalFlag[282] = mUnk574C;
            }
            mUnk574C = 0;
            Inventory::instance_->fn_8044D028();
            if (mNextSceneInfo.mSaveData == 0 && TownTask::instance_ != 0 && mSceneNo >= 600000) {
                PlayerTask* friendTask = PlayerManager::instance_->fn_8054A340(1);
                atn::Vector3 rotation = PlayerManager::instance_->GetHead()->mRotation;
                atn::Vector3 position = PlayerManager::instance_->GetHead()->mPosition;
                if (friendTask != 0 && (friendTask->mPosition - position).fn_8000D3A4() > 20.0f) {
                    atn::Vector3 offset(-5.0f, 0.0f, -5.0f);
                    offset.fn_80011410(atn::RotMatrixY(rotation.y));
                    int point = mUnk10D8->fn_803C1560(position + offset, 0x80000000, 0, 0, -1.0f, 1);
                    if (point != 0) {
                        friendTask->SetPosition(mUnk10D8->fn_8030C190(point)->mPosition);
                        friendTask->SetRotation(atn::Vector3(0.0f, rotation.y, 0.0f));
                        friendTask->fn_8016EB48(0, 0, 0);
                    }
                }
            }
            if (IsFinishedDungeon(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId, mNextSceneInfo.mMapSubId)) {
                PlayerTask* player = PlayerManager::instance_->GetHead();
                if (player != 0) {
                    const MapIdTable* table =
                        db::GetMapIdTableFromId(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId,
                                                mNextSceneInfo.mMapSubId);
                    int level = player->mStatus.mUnkE8.mUnk78;
                    const ChapterTable* chapter = db::GetChapterTable(mNextSceneInfo.mMapType, mNextSceneInfo.mMapId);
                    if (chapter != 0 && table != 0) {
                        mGlobalFlag[281] = table->mUnkC0 + (int)(level * table->mUnkC4) - chapter->mUnk54;
                    }
                }
            }
            mCamera.SetMode(mCamera.mUnk804);
            mCamera.mUnk8E8 = 0;
            PlayerManager::instance_->GetHead()->mUnk54C &= ~0x10;
            BattleTask::instance_->mUnk367B0 = mUnk5618;
            mNextSceneInfo.mUnk28 = 0;
            mNextSceneInfo.mUnk2C = 0;
            mNextSceneInfo.mSaveData = 0;
            mNextSceneInfo.mPointId = 0;
            mNextSceneInfo.mUnk34 = 0;
            if (lbl_8087F460 != 0) {
                delete lbl_8087F460;
                lbl_8087F460 = 0;
            }
            mFadeCapture->mTime = 0;
            mFadeCapture->mHold = 0;
            mFadeCapture->mStart = 2;
            mFadeCapture->mColorStart = 0xFF000000;
            mFadeCapture->mColorEnd = 0;
            if (mFadeState == 1) {
                fn_80370BD0(30, 2, 0.00001f);
            }
            mUnk5760 = 4;
            mUnk5638 = 1;
            SetGlobalFlag(12, mUnk5670, 0);
            mUnk5630 = 1;
            if (mUnk5668 != 0 && TownTask::instance_ != 0 && mUnk10D8 != 0 && mSceneNo >= 600000) {
                PlayerTask* friendTask = PlayerManager::instance_->fn_8054A340(1);
                if (friendTask != 0) {
                    const gs::WarpPoint* point = mUnk10D8->FindPoint(9020);
                    if (point != 0) {
                        friendTask->SetPosition(point->mPosition);
                        friendTask->SetRotation(atn::Vector3(0.0f, point->mRotationY, 0.0f));
                        friendTask->fn_8016EB48(0, 0, 0);
                    }
                }
            }
            mUnk5668 = 0;
            if (fn_803754F0() && mGlobalFlag[448] == 0) {
                SetGlobalFlag(448, 1, 0);
            }
            mUnk54EC = 0;
            if (!mNextSceneInfo.mUnk38.empty()) {
                fn_8046F96C(atn::Loader::sInstance, &mNextSceneInfo.mUnk38[0], mNextSceneInfo.mUnk38.size());
            }
            for (unsigned int i = 0; i < mNextSceneInfo.mUnk44.size(); i++) {
                fn_800D8458(mNextSceneInfo.mUnk44[i]);
            }
            mNextSceneInfo.mUnk38.clear();
            mNextSceneInfo.mUnk44.clear();
            {
                const unsigned int* files = (const unsigned int*)mNextSceneInfo.mFile.GetBuffer();
                unsigned int num = mNextSceneInfo.mFile.GetSize() / 4;
                if (files != 0) {
                    fn_8046F96C(atn::Loader::sInstance, files, num);
                    mNextSceneInfo.mFile.Release();
                }
            }
            if (GameBgm::instance_ != 0 && GameBgm::instance_->GetNumber() > 0 &&
                GameBgm::instance_->fn_8037D34C()) {
                GameBgm::instance_->fn_8037D3E8(0, 16, 45);
            }
            lbl_8087F4E8->mField04.mField84 = 1;
            lbl_8087F534->End();
            break;
        }
        }
        return;
    }

    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (mUnk54E4 == 0 && (player->IsUnkM() || player->mUnk12A4_40)) {
        atn::RenderManager::instance_->mUnk54964 = 1;
    } else {
        atn::RenderManager::instance_->mUnk54964 = 0;
    }
    if (mUnk5674 == 0 && !Config::instance_->mUnk48C.fn_801240B4(9)) {
        mUnk5674 = 1;
    }
    if (mUnk566C != 0) {
        mUnk566C = 0;
        fn_80370CD0();
        return;
    }
    if (Config::instance_->mUnk194 != 0) {
        if (mUnk54E4 == 8) {
            mUnk5744--;
        }
        if (mUnk5744 >= 21600) {
            if (mUnk54E4 == 6) {
                if (mUnk575C != 0) {
                    mUnk575C->DeleteTask();
                    mUnk575C = 0;
                }
            } else if (mUnk575C == 0) {
                if (mUnk54E4 != 8 || Event::Manager::s_Instance->mSequence == 0) {
                    mUnk575C = atn::FadeColor::fn_8006A250(this, 60, 0, 0xFF000000);
                    mUnk575C->mDepth = -10000000.0f;
                    mUnk575C->mHold = 100000;
                    mUnk575C->mActive = 1;
                    if (atn::SoundManager::instance_ != 0) {
                        fn_800D0240(atn::SoundManager::instance_, 0, 0.0f, 60);
                        fn_800D0240(atn::SoundManager::instance_, 1, 0.0f, 60);
                        fn_800D0240(atn::SoundManager::instance_, 2, 0.0f, 60);
                    }
                }
            } else if (mUnk575C->mTime >= mUnk575C->mDuration) {
                if (mUnk10D8->GetMap()->mType != 3 && mUnk10D8->GetMap()->mType != 4) {
                    mFadeCapture->mUnk78 = 18;
                    mFadeCapture->fn_8006A900();
                    mUnk566C = 1;
                }
                if (mTutorialTask != 0) {
                    mTutorialTask->FreezeTask();
                }
                if (mTutorialPopup != 0) {
                    mTutorialPopup->FreezeTask();
                }
                if (lbl_8087F580 != 0) {
                    fn_804A2FBC(lbl_8087F580);
                }
                atn::EffectManager::instance_->SetTaskPause(0);
                Event::Manager::s_Instance->FreezeTask();
                if (mCampTask != 0) {
                    mCampTask->FreezeTask();
                }
                if (atn::SoundManager::instance_ != 0) {
                    fn_800CF45C(atn::SoundManager::instance_, 0, 0);
                    fn_800D0240(atn::SoundManager::instance_, 0, 1.0f, 0);
                    fn_800D0240(atn::SoundManager::instance_, 1, 1.0f, 0);
                    fn_800D0240(atn::SoundManager::instance_, 2, 1.0f, 0);
                }
                if (EnvSeManager::instance_ != 0) {
                    fn_803606CC(EnvSeManager::instance_, 0, 1, 0);
                    fn_80360780(EnvSeManager::instance_, 0, 1, 0);
                }
            }
        }
    }
    mUnk5760--;
    if (mUnk5684 != 0) {
        if (fn_8036E170()) {
            fn_8036E494();
        }
        mUnk5684 = 0;
    }

    switch (mUnk54E4) {
    case 1:
        if (mFadeColor->mActive == 0) {
            mFadeState = 0;
        }
        break;
    case 5:
        if (mSelectMember->mUnkBC == 1) {
            int member = mSelectMember->mUnkB0;
            fn_8036EE0C();
            if (mUnk5754 == 1) {
                SetGlobalFlag(mUnk5758, member, 0);
            } else {
                SetLocalFlag(mUnk5758, member);
            }
            if (mSelectMember != 0) {
                mSelectMember->DeleteTask();
                mSelectMember = 0;
            }
        }
        break;
    case 0:
        if (GameUI::instance_->mUnkD8C == 1 && Config::instance_->mUnk48C.fn_801231D0(0) != 0) {
            if (!mUnk56F4.empty()) {
                fn_80376324(mUnk56F4.front());
                mUnk56F4.pop_front();
            }
            fn_803E4478(GameUI::instance_);
            break;
        }
        if (GameUI::instance_->mUnkD8C != 1 && !mUnk56F4.empty()) {
            mUnk56F4.clear();
        }
        PlayerManager::instance_->GetHead()->fn_800E3F5C();
        if (mUnk56A4 > 0) {
            if (mUnk569C > 0) {
                if (--mUnk569C <= 0) {
                    atn::RenderConfig::Unk240 param = atn::RenderConfig::instance_->GetUnk240();
                    mUnk56A8 = param;
                    param.mUnk00 = 1;
                    atn::RenderConfig::instance_->SetUnk240(param);
                    mUnk56CC = atn::RenderConfig::instance_->mFrameStep;
                    atn::RenderConfig::instance_->mFrameStep = 0.2f;
                }
            } else if (--mUnk56A4 <= 0) {
                atn::RenderConfig::instance_->SetUnk240(mUnk56A8);
                atn::RenderConfig::instance_->mFrameStep = mUnk56CC;
            }
        }
        if (mGlobalFlag[1] >= 10) {
            mGlobalFlag[2] = mGlobalFlag[1] / 10;
        } else if (mGlobalFlag[1] <= -10) {
            mGlobalFlag[2] = -1;
        } else {
            mGlobalFlag[2] = 0;
        }
        if (mUnk5590 != 0) {
            fn_8056C3DC(mUnk5590);
        }
        if (mFadeColor->mActive == 0) {
            mFadeState = 0;
        }
        if (mCamera.mMode == 1) {
            fn_8036CFA4();
        } else {
            fn_803E32EC(GameUI::instance_);
            PlayerTask* player = PlayerManager::instance_->GetHead();
            if (player->mUnk648 != 0) {
                if (Config::instance_->mUnk48C.fn_801231D0(11) != 0 && mUnk5590 != 0 &&
                    fn_80570A50(mUnk5590) != 0 && mUnk5594 != 0 && mUnk55A4 > 0) {
                    fn_803731E8();
                } else {
                    if (mCamera.mMode == 6 && mCamera.mMode == mCamera.mPrevMode && lbl_8087F9F8->mUnkA70 == 0) {
                        mCamera.fn_80390A88();
                    }
                    fn_8036CC90();
                }
            } else {
                if (player->mCtrlMode == 5) {
                    mCamera.fn_8038F52C(player);
                    fn_8037F744(&mCamera);
                } else {
                    fn_8036CC90();
                }
                if (TownTask::instance_ != 0 && Config::instance_->mUnk48C.fn_801231D0(45) != 0 && mTutorialPopup == 0) {
                    TownTask::instance_->mMiniMap->ToggleUnk160C();
                }
            }
        }
        fn_803792F0(&mUnkD18);
        break;
    case 6:
        if (lbl_8087F440 != 0 && !lbl_8087F440->IsQueriedTask() && mFadeCapture != 0 && mFadeCapture->mActive != 0 &&
            mFadeCapture->mTime <= 1) {
            mFadeCapture->mTime = 0;
            mFadeCapture->mStart = 2;
        }
        break;
    case 7:
        fn_80373AE8();
        if (mUnkD18.mUnk394 != 0) {
            mUnk10D8->GetMap()->fn_804A0580(0, PlayerManager::instance_->GetHead()->mPosition);
        } else {
            mUnk10D8->GetMap()->fn_804A0580(1, PlayerManager::instance_->GetHead()->mPosition);
        }
        if (mUnk5598 == 0 && mUnk55AC == 1) {
            bool end = false;
            fn_8037F744(&mCamera);
            if (GameUI::instance_ != 0) {
                GameUI::instance_->mUnk764 = GameUI::Unk764(6, 13);
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                end = true;
            }
            if (end) {
                fn_803737C0();
            }
        }
        mUnk55A4--;
        break;
    case 14:
        if (mCamera.mMode == mCamera.mPrevMode) {
            atn::RenderConfig::instance_->mUnk240.mUnk00 = 0;
        }
        fn_8023A614(atn::EffectManager::instance_, 5);
        fn_8023A614(atn::EffectManager::instance_, 7);
        fn_803792F0(&mUnkD18);
        mUnk10D8->GetMap()->fn_804A0580(0, PlayerManager::instance_->GetHead()->mPosition);
        if (lbl_8087F9F8->mUnkA70 == 0) {
            fn_803743AC();
        }
        break;
    case 8: {
        if (!fn_80116E7C(&Event::Manager::s_Instance->mCameras[Event::Manager::s_Instance->mActiveCamera])) {
            fn_8036CFA4();
        }
        SetConfig* config = SetConfig::instance_;
        if (Event::Manager::s_Instance->mSequence != 0 && Event::Manager::s_Instance->mSequence->mUnk194 == 10) {
            mUnk5650++;
        }
        if ((mUnk5650 > 90 || config->mUnk80 == 2) && Event::Manager::s_Instance->mSequence != 0 &&
            (Config::instance_->mUnk194 == 0 || Event::Manager::s_Instance->mSequence->mUnk190 != 413)) {
            switch (fn_80541214(Event::Manager::s_Instance->mSequence)->mUnk10) {
            case 1:
            case 2:
                if (mUnk5654 > 0) {
                    mUnk5654--;
                    fn_804A5E40(lbl_8087F580, 7, atn::Vector3(lbl_807C7030), 0);
                    if (Config::instance_->mUnk48C.fn_801231D0(40) != 0) {
                        fn_8047F994(Event::Manager::s_Instance, 0, 0);
                    }
                } else if (Config::instance_->mUnk48C.fn_801231D0(39) != 0) {
                    mUnk5654 = 120;
                }
                break;
            case 3: {
                atn::Keyboard* keyboard = atn::Keyboard::instance_;
                if (mUnk565C != 0 || Config::instance_->mUnk48C.fn_801231D0(39) != 0) {
                    fn_8047F994(Event::Manager::s_Instance, 0, 0);
                    mUnk565C = 0;
                } else if (fn_80123C7C(&Config::instance_->mUnk48C, 39) != 0) {
                    fn_8047F994(Event::Manager::s_Instance, 1, 0);
                } else if (keyboard != 0 && keyboard->Press(atn::Keyboard::PORT_0, 0xF1B1)) {
                    fn_8047F91C(Event::Manager::s_Instance);
                }
                break;
            }
            default:
                mUnk565C = 0;
                break;
            }
        } else if (Config::instance_->mUnk48C.fn_801231D0(39) != 0) {
            mUnk565C = 1;
        } else if (fn_80123C7C(&Config::instance_->mUnk48C, 39) != 0) {
            mUnk565C = 0;
        }
        if (Event::Manager::s_Instance != 0) {
            if (Event::Manager::s_Instance->mFixEventDelay != 0 && atn::RenderConfig::instance_->mUnk414 == 0 &&
                Event::Manager::s_Instance->mSequence != 0 &&
                Event::Manager::s_Instance->mSequence->mUnk194 == 10) {
                if (mUnk5768 == 0) {
                    mUnk5768 = 1;
                    mUnk5770 = OS_TICKS_TO_MSEC(OSGetTime());
                }
                s64 now = OS_TICKS_TO_MSEC(OSGetTime());
                int time = now - mUnk5770;
                mUnk5770 = now;
                mUnk5658 += time / 1000.0f - 1.0f / 30.0f;
                if (Event::Manager::s_Instance->mUnk1E74[1] != 0) {
                    Event::Manager::s_Instance->mUnk1E88[0] += 1.0f;
                }
                if (mUnk5658 >= 1.0f / 30.0f) {
                    int num = (float)floor(30.0f * mUnk5658);
                    mFlags |= 0x10;
                    int pause = mFlags & 1;
                    SetTaskPause(0);
                    for (int i = num; i > 0; i--) {
                        fn_800D2494(this);
                        fn_8023AE34(atn::EffectManager::instance_, 0, 0, -1);
                        fn_80239C14(atn::EffectManager::instance_);
                    }
                    mFlags &= ~0x10;
                    SetTaskPause(pause);
                    mUnk5658 -= 1.0f / 30.0f * num;
                    if (Event::Manager::s_Instance->mUnk1E74[1] != 0) {
                        for (int i = 0; i < num; i++) {
                            Event::Manager::s_Instance->mUnk1E88[0] += 1.0f;
                        }
                    }
                }
            }
            if (Event::Manager::s_Instance->mUnk1E74[1] != 0) {
                Event::Manager::s_Instance->mUnk1E88[1] += 1.0f;
            }
        }
        break;
    }
    case 9:
        mUnk10D8->GetMap()->fn_804A0580(1, PlayerManager::instance_->GetHead()->mPosition);
        fn_803792F0(&mUnkD18);
        if (mUnkD18.mUnk000 == 0) {
            fn_803727DC();
        }
        break;
    case 10:
    case 11:
        mUnk10D8->GetMap()->fn_804A0580(1, PlayerManager::instance_->GetHead()->mPosition);
        fn_803792F0(&mUnkD18);
        if (mUnkD18.mUnk358 > 150 && mUnk54E4 == 10) {
            mUnk54E4 = 11;
            atn::RenderConfig::Unk240 param = atn::RenderConfig::instance_->GetUnk240();
            param.mUnk00 = 0;
            atn::RenderConfig::instance_->SetUnk240(param);
        }
        break;
    case 12:
        fn_8037F744(&mCamera);
        if (mFadeColor->mActive == 0) {
            mFadeState = 0;
        }
        break;
    case 13:
        if (mTutorialTask->IsQueriedTask() && mTutorialTask->mUnk88 == 0) {
            fn_805BA358(mTutorialTask, &instance_->mCamera.mUnk1F4);
            if (lbl_8087F580 != 0) {
                fn_804A2F98(lbl_8087F580);
            }
        } else if (mTutorialTask->mUnk88 == 4) {
            if (lbl_8087F580 != 0) {
                fn_804A2FBC(lbl_8087F580);
            }
            fn_80376568();
        }
        break;
    }

    if (Config::instance_->mUnk48C.fn_801231D0(16) != 0 && fn_8036E170()) {
        mFadeCapture->mUnk78 = 18;
        mFadeCapture->fn_8006A900();
        mUnk5684 = 1;
        mUnk5688 = -1;
        mUnk568C = -1;
    }
    if (atn::SoundManager::instance_ != 0 && mUnk54E4 == 0) {
        atn::Vector3 position = PlayerManager::instance_->GetHead()->mPosition;
        position.y += 1.0f;
        atn::Vector3 rotation = mCamera.mCamera.mUnk2C;
        rotation.y = atn::NormalizeAngle((float)M_PI + rotation.y);
        fn_800C7F08(&atn::SoundManager::instance_->mListener, position, rotation);
    }
    if (mUnk564C > 0 && --mUnk564C <= 0 && PlayerManager::instance_ != 0 &&
        PlayerManager::instance_->GetHead() != 0) {
        PlayerManager::instance_->GetHead()->mUnk54C &= ~0x10;
    }
    if (PlayerManager::instance_ != 0) {
        int num = 0;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (!player->IsFreezeTask() && (player->mUnk54C & 0x2000) != 0x2000 && player->mParam->mUnk122 == 2) {
                num++;
            }
        }
        if (mGlobalFlag[134] != num) {
            SetGlobalFlag(134, num, 0);
        }
    }
    if (mUnk54E8 != mUnk54E4) {
        mUnk54E8 = mUnk54E4;
        mUnk54EC = 0;
    } else {
        mUnk54EC++;
    }
    if (mTutorialPopup != 0) {
        if (mTutorialPopup->IsDeletedTask()) {
            if (fn_80481668(Event::Manager::s_Instance) == 0) {
                mTutorialPopup->SetTaskPause(0);
            }
        } else if (mTutorialPopup->mUnk58 == 4) {
            mTutorialPopup->DeleteTask();
            mTutorialPopup = 0;
        }
    } else if (!mTutorialPopupQueue.empty() && mUnk54E4 != 8 && mUnk54E4 != 13) {
        int no = mTutorialPopupQueue.front();
        mTutorialPopupQueue.pop_front();
        fn_80376324(no);
    }
}

// The two functions below are inlined in GameTask::Draw; the names are descriptive.
static void ResetBattleView(GameUI* ui) {
    for (int i = 0; i < 7; i++) {
        ui->mUnkB08[i]->FreezeTask();
    }
    for (int i = 0; i < 4; i++) {
        ui->mUnkB08[i]->SetTimer(0.0f);
    }
}

static void UpdateBattleView(GameUI* ui) {
    if (!ui->mUnkB08[6]->IsFreezeTask() && ui->mUnkB08[5]->IsFreezeTask() && ui->mUnkB08[6]->IsFinished()) {
        ui->mUnkB08[6]->FreezeTask();
        ui->mUnkB08[5]->MeltTask();
    }
    if (!ui->mUnkB08[4]->IsFreezeTask() && ui->mUnkB08[4]->IsFinished()) {
        ui->mUnkB08[4]->FreezeTask();
    }
}

// Inlined; the name is descriptive. Shows the layouts 0 and 1, or 2 and 3 with the other setting of the buttons.
inline void GameTask::DrawBattleViewButton(GameUI* ui, int type) {
    if ((mUnk5594 != 0 && mUnk55A4 > 0) || mUnk55B8 > 0) {
        if ((type == 0 && ui->mUnkB08[0]->IsFreezeTask() && ui->mUnkB08[1]->IsFreezeTask()) ||
            (type != 0 && ui->mUnkB08[2]->IsFreezeTask() && ui->mUnkB08[3]->IsFreezeTask())) {
            atn::SE::Play(s_soundNames[5], 1.0f, 0, -1);
            if (type != 0) {
                ui->mUnkB08[2]->MeltTask();
            } else {
                ui->mUnkB08[0]->MeltTask();
            }
        } else if ((type == 0 && !ui->mUnkB08[0]->IsFreezeTask() && ui->mUnkB08[1]->IsFreezeTask()) ||
                   (type != 0 && !ui->mUnkB08[2]->IsFreezeTask() && ui->mUnkB08[3]->IsFreezeTask())) {
            if (type != 0) {
                ui->mUnkB08[3]->FreezeTask();
                if (ui->mUnkB08[2]->IsFinished()) {
                    ui->mUnkB08[3]->MeltTask();
                }
            } else {
                ui->mUnkB08[1]->FreezeTask();
                if (ui->mUnkB08[0]->IsFinished()) {
                    ui->mUnkB08[1]->MeltTask();
                }
            }
        } else if ((type == 0 && !ui->mUnkB08[1]->IsFreezeTask()) ||
                   (type != 0 && !ui->mUnkB08[3]->IsFreezeTask())) {
            if (type != 0) {
                ui->mUnkB08[2]->FreezeTask();
            } else {
                ui->mUnkB08[0]->FreezeTask();
            }
        }
    } else {
        if ((type == 0 && (!ui->mUnkB08[0]->IsFreezeTask() || !ui->mUnkB08[1]->IsFreezeTask())) ||
            (type != 0 && (!ui->mUnkB08[2]->IsFreezeTask() || !ui->mUnkB08[3]->IsFreezeTask()))) {
            atn::SE::Play(s_soundNames[6], 1.0f, 0, -1);
        }
        ResetBattleView(ui);
    }
}

// 0x8036B7F4
void GameTask::Draw() {
    if (Config::instance_->mDrawGameInfo != 0) {
        atn::DrawHelper::instance_->mUnkA0 = 19;
        float y = 45.0f;
        wchar_t text[0x100];
        wchar_t name[0x100];
        char line[0x100];
        if (GetCurrentMap() != 0 && GetCurrentMap()->mConfig != 0) {
            const MapIdTable* config = GetCurrentMap()->mConfig;
            atn::Font::instance_->ConvertUnicode(name, config->mFileName, 0x100);
            atn::swprintf(text, L"%s %s", name, config->mName);
            float width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
            atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF, true, 1,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            y += 15.0f;

            atn::swprintf(text, L"Chapter: %d", mSceneNo);
            width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
            atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF, true, 1,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            y += 15.0f;

            atn::Vector3 position = PlayerManager::instance_->GetHead()->mPosition;
            atn::swprintf(text, L"Pos: %.2f, %.2f, %.2f", position.x, position.y, position.z);
            width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
            atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF, true, 1,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            y += 15.0f;

            if (mUnk54E4 == 8) {
                Event::Sequence* sequence = Event::Manager::s_Instance->mSequence;
                if (sequence != 0) {
                    atn::Font::instance_->ConvertUnicode(name, sequence->GetUnk04(), 0x100);
                    if (fn_80541214(sequence) != 0) {
                        atn::swprintf(text, L"Event: %s  cut %d", name, fn_80541214(sequence)->mUnk0C);
                    } else {
                        atn::swprintf(text, L"Event: %s", name);
                    }
                    width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
                    atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF,
                                                          true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
                    y += 15.0f;
                }
            }
            if (Config::instance_->mUnk194 != 0) {
                unsigned int second = mUnk5744 / 30;
                atn::swprintf(text, L"PlayTime: %02d:%02d", second / 60, second % 60);
                width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
                atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF, true,
                                                      1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
                y += 15.0f;
            }
        }

        float total1 = atn::MemoryManager::Instance()->GetMem1Size() / 1048576.0f;
        float total2 = atn::MemoryManager::Instance()->GetMem2Size() / 1048576.0f;
        float total3 = atn::MemoryManager::Instance()->GetDebugSize() / 1048576.0f;
        float used1 = atn::MemoryManager::Instance()->mUnk138.GetField10() / 1048576.0f;
        float used2 = atn::MemoryManager::Instance()->mUnk150.GetField10() / 1048576.0f;
        float used3 = atn::MemoryManager::Instance()->mUnk168.GetField10() / 1048576.0f;
        sprintf(line, "MEM1+2: %8.4f / %8.4f", used1 + used2, total1 + total2);
        atn::Font::instance_->ConvertUnicode(text, line, 0x100);
        float width = atn::Font::instance_->GetFontSizeUnicode(12.0f, text, true, 1, 0.0f);
        atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, -1000000.0f, 12.0f, 12.0f, text, 0xFFFFFFFF,
                                              true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        y += 13.0f;
        sprintf(line, "MEMDBG: %8.4f / %8.4f", used3, total3);
        atn::Font::instance_->ConvertUnicode(text, line, 0x100);
        width = atn::Font::instance_->GetFontSizeUnicode(12.0f, text, true, 1, 0.0f);
        atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, -1000000.0f, 12.0f, 12.0f, text, 0xFFFFFFFF,
                                              true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        atn::DrawHelper::instance_->mUnkA0 = 18;
    }

    mFadeColor->FreezeTask();
    if (mNextSceneInfo.mUnk2C != 0) {
        if (mNextSceneInfo.mUnk2C == 1) {
            mFadeCapture->fn_8006A900();
        }
        mFadeColor->MeltTask();
        return;
    }
    if (mUnk563C >= 0) {
        mFadeCapture->mUnk78 = mUnk563C;
        mFadeCapture->fn_8006A900();
        mUnk563C = -1;
    }
    if (lbl_8087F120->IsFreezeTask()) {
        fn_801E9EA4(lbl_8087F120);
    }
    lbl_8087F120->FreezeTask();
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (mUnk54E4 == 0 && mCamera.mMode != 6 && mCamera.mMode != 5) {
        if ((player->mUnk648 != 0 && player->mUnk648->mCategory == 1) ||
            (player->mUnk12A7_40 && (player->GetCharaId() == 700022 || player->GetCharaId() == 700023))) {
            lbl_8087F120->MeltTask();
        }
    }
    fn_803D2A6C(GameUI::instance_);
    fn_803D83A8(GameUI::instance_);

    int type = SetConfig::instance_->mUnk08;
    bool showIcon = false;
    bool hide = false;
    switch (mUnk54E4) {
    case 1:
        mFadeColor->MeltTask();
        break;
    case 3:
        mFadeColor->MeltTask();
        break;
    case 0:
        if (mCamera.mMode == 3 || mCamera.mMode == 4) {
            fn_800E426C(PlayerManager::instance_->GetHead());
        }
        if (mUnk56D4 != 0) {
            mUnk56D4->DrawRegister();
        }
        mFadeColor->MeltTask();
        if (mCamera.mMode == 6 && mCamera.mMode == mCamera.mPrevMode) {
            showIcon = true;
        } else if (mCamera.mMode == 7) {
            showIcon = true;
            hide = true;
        } else if (mCamera.mMode == 5) {
            PlayerTask* head = PlayerManager::instance_->GetHead();
            if (lbl_8087F610 != 0 && head != 0 && head->mCtrlMode == 6 && head->mUnk560 == 13) {
                showIcon = true;
                hide = true;
            }
        }
        if (mUnk5590 != 0) {
            DrawBattleViewButton(GameUI::instance_, type);
        }
        break;
    case 7: {
        GameUI* ui = GameUI::instance_;
        UpdateBattleView(ui);
        fn_8056F2FC(mUnk5590, -mUnk5598);
        if (mUnkD18.mUnk394 != 0 && mUnk5598 == 0) {
            ui->mUnkB08[5]->mData.mVars.SetVariableFloat("iconOn", 0.0f);
            showIcon = true;
        }
        break;
    }
    case 14: {
        GameUI* ui = GameUI::instance_;
        UpdateBattleView(ui);
        if (mUnkD18.mUnk394 != 0) {
            ui->mUnkB08[5]->mData.mVars.SetVariableFloat("iconOn", 0.0f);
            showIcon = true;
            if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 == 0) {
                hide = true;
            }
        }
        break;
    }
    case 8:
        mFadeColor->MeltTask();
        if (mUnk5590 != 0) {
            ResetBattleView(GameUI::instance_);
        }
        break;
    case 9:
    case 10:
    case 11:
        fn_8037C69C(&mUnkD18);
        if (mUnk5590 != 0) {
            ResetBattleView(GameUI::instance_);
        }
        break;
    case 12:
        fn_8046ECDC(atn::Loader::sInstance, 1);
        mFadeColor->MeltTask();
        if (mUnk56E4 == 0) {
            PlayerTask* head = PlayerManager::instance_->GetHead();
            const gs::WarpPoint* point = mUnk10D8->FindPoint(mUnk56E8);
            if (point != 0) {
                head->SetPosition(point->mPosition);
                head->SetRotation(atn::Vector3(0.0f, point->mRotationY, 0.0f));
                head->fn_8016EB48(0, 0, 0);
                fn_8037EF30(&mCamera, 1, 1, -1.0f);
                if (mSceneNo >= 600000) {
                    PlayerTask* friendTask = PlayerManager::instance_->fn_8054A340(1);
                    if (friendTask != 0) {
                        atn::Vector3 offset(-5.0f, 0.0f, -5.0f);
                        offset.fn_80011410(atn::RotMatrixY(point->mRotationY));
                        int no = mUnk10D8->fn_803C1560(point->mPosition + offset, 0x80000000, 0, 0, -1.0f, 1);
                        if (no != 0) {
                            friendTask->SetPosition(mUnk10D8->fn_8030C190(no)->mPosition);
                            friendTask->SetRotation(atn::Vector3(0.0f, point->mRotationY, 0.0f));
                            friendTask->fn_8016EB48(0, 0, 0);
                        }
                    }
                }
            }
        } else if (mUnk56E4 > 5) {
            if (TownTask::instance_ == 0 || TownTask::instance_->IsChildTaskAllQueried()) {
                fn_8036FC58();
            }
        }
        mUnk56E4++;
        break;
    case 2:
    case 4:
    case 5:
    case 6:
    case 13:
        break;
    }
    fn_803DAB4C(GameUI::instance_, showIcon, hide);
    mCamera.fn_8039328C();
}

// 0x8036CA60
void GameTask::fn_8036CA60(int pointId) {
    mUnk10D8->SetTaskPause(0);
    if (pointId > 0) {
        mUnk10D8->fn_803C0F48(pointId);
    } else {
        mUnk10D8->fn_803C0F48(mUnk10D8->mDefaultPointId);
    }
    mCamera.SetMode(mCamera.mUnk804);
    fn_8037EF30(&mCamera, 1, 1, -1.0f);

    MapTask* map = mUnk10D8->GetMap();
    if (map->mType == 2 || map->mType == 3 || map->mType == 4) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if ((enemy->mUnk137C & 0x40) != 0x40) {
                enemy->ChangeArms(0, 0, 0);
            }
        }
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if ((player->mUnk137C & 0x40) != 0x40) {
                player->ChangeArms(0, 0, 0);
            }
        }
        if (map->mType == 2 && mUnk5590 == 0 && map->mId == 9) {
            mUnk5590 = new (MEMORY_TAG_1, "", "", 0) Unk5590;
            atn::EffectManager::instance_->mUnkCC = mUnk5590;
        }
    }

    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (mGamePauseTask != 0) {
        mGamePauseTask->mUnk50 = player;
    }
    if (EnvSeManager::instance_ != 0) {
        if (EnvSeManager::instance_->mState != 5) {
            MapTask* current = mUnk10D8->GetMap();
            if (current != 0 && current->mType == 2 && current->mId == 0x29 && current->mSubId == 13 &&
                pointId == 100) {
                EnvSeManager::instance_->mUnk074 = 3;
            }
            fn_8035E7CC(EnvSeManager::instance_);
        }
        fn_80360B00(EnvSeManager::instance_);
    }
    if (map->mType == 2 && map->mId == 0x28 && map->mSubId == 4) {
        mGlobalFlag[921] = 1;
    }
}

// 0x8036CC90
void GameTask::fn_8036CC90() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    mCamera.fn_8038F52C(player);
    if (mCamera.mMode != 6 && !player->IsFreezeTask() && !player->IsDeletedTask() && mUnk56D4 == 0) {
        fn_800E4278(player, this);
    }
    fn_8036CFA4();

    atn::RenderConfig::Dof render = atn::RenderConfig::instance_->GetDof();
    if (mCamera.mMode == 3 || mCamera.mMode == 4) {
        render.mUnk1C = 4.0f;
        atn::RenderConfig::instance_->SetDof(render);
    } else if (GetCurrentMap() != 0) {
        render.mUnk1C = GetCurrentMap()->mUnk0F0;
        float length = mCamera.mCamera.mUnk4C;
        if (length < 25.0f) {
            float rate = length / 25.0f;
            render.mUnk1C = rate * (GetCurrentMap()->mUnk0F0 - 1.0f) + 1.0f;
        }
        atn::RenderConfig::instance_->SetDof(render);
    }
    if (lbl_8087F610 != 0) {
        atn::RenderConfig::instance_->mDof.mEnabled = 0;
    }
    fn_8036D2D0();

    if (Config::instance_->mUnk48C.fn_801231D0(8) != 0 && GameUI::instance_->mUnkD8C == 2) {
        fn_803E4478(GameUI::instance_);
        SetGlobalFlag(172, 0, 0);
        BattleCharaTask::NextActionCommand command(5);
        command.mUnk04 = 3;
        if (PlayerManager::instance_ != 0) {
            PlayerTask* head = PlayerManager::instance_->GetHead();
            if (head != 0) {
                head->SetNextAction(command);
            }
        }
    }
    if (mUnk55B8 > 0) {
        mUnk55B8--;
    }
    if (mUnk55BC > 0) {
        mUnk55BC--;
    }
}

// 0x8036CFA4
void GameTask::fn_8036CFA4() {
    if (mUnk5664 != 0) {
        fn_8037F744(&mCamera);
    }
    int visible = 0;
    switch (mCamera.mMode) {
        case 0:
        case 2:
        case 8:
        case 9:
            if (Config::instance_->mPlayer.mAlwaysBirdview != 0) {
                visible = 1;
            }
            break;
        case 5:
        case 6: {
            atn::Vector3 rotation =
                atn::fn_80011034((mCamera.mCamera.mTarget - mCamera.mCamera.mPosition).GetNormalize());
            if (rotation.x >= (float)M_PI / 4 || mCamera.mMode == mCamera.mPrevMode) {
                visible = 1;
            }
            break;
        }
        case 7:
            if (mCamera.mMode == mCamera.mPrevMode) {
                visible = 1;
            }
            break;
    }
    if (mUnk56D4 != 0) {
        visible = 0;
    }
    mUnk10D8->GetMap()->fn_804A0580(!visible, PlayerManager::instance_->GetHead()->GetPosition());
}

// 0x8036D2D0
void GameTask::fn_8036D2D0() {
    if (mUnk56D4 != 0) {
        if (mUnkD18.mUnk000 != 0 && (mUnkD18.mUnk004 == 2 || mUnkD18.mUnk004 == 3)) {
            switch (db::GetPlayerTypeFromCharaId(mUnk56D4->mCharaId)) {
                case 0:
                    static_cast<BattleCharaTask*>(mUnk56D4)->fn_800E2FE0();
                    break;
                case 2:
                case 3:
                    static_cast<BattleCharaTask*>(mUnk56D4)->fn_800E2FE0();
                    if (mUnkD18.mUnk358 >= 61) {
                        EnemyManager::instance_->MeltTask();
                    }
                    if (mUnk56D4->mCtrlMode != 6 || mUnk56D4->mUnk560 != 14 || mUnkD18.mUnk000 == 0) {
                        if (mUnkD18.mUnk000 != 0) {
                            fn_80378CCC(&mUnkD18);
                        }
                        mUnk56D4 = 0;
                    }
                    break;
                case 4:
                case 6:
                    if (mUnk56D4->mCtrlMode == 6 && (mUnk56D4->GetUnk560() == 30 || mUnk56D4->GetUnk560() == 31)) {
                        static_cast<BattleCharaTask*>(mUnk56D4)->fn_800E2FE0();
                    }
                    break;
                case 1:
                case 5:
                    static_cast<BattleCharaTask*>(mUnk56D4)->fn_800E2FE0();
                    if (mUnk56D4->mCtrlMode != 6 || (mUnk56D4->mUnk560 != 30 && mUnk56D4->mUnk560 != 31)) {
                        fn_80378CCC(&mUnkD18);
                        mUnk56D4 = 0;
                    }
                    break;
            }
        } else {
            mUnk56D4 = 0;
        }
        if (mUnk56D4 == 0) {
            PlayerManager::instance_->SetTaskPause(0);
            PlayerManager::instance_->MeltTask();
            EnemyManager::instance_->SetTaskPause(0);
            EnemyManager::instance_->MeltTask();
            NpcManager::instance_->MeltTask();
            SkillEffectManager::instance_->SetUnk2928(0);
            mUnk10D8->mEventScript->SetTaskPause(0);
        }
        return;
    }

    if (--mUnk56D0 > 0) {
        return;
    }
    CharaTask* chara = mUnk56D8;
    if (chara == 0) {
        return;
    }
    int type = db::GetPlayerTypeFromCharaId(chara->mCharaId);
    switch (type) {
        case 0:
            if (chara->mCtrlMode == 6 && chara->mUnk560 == 132 && mUnkD18.mUnk000 == 0 && chara->mSkill != 0) {
                Unk800EFB78* data = fn_800EFB78(chara->mSkill->mUnkB0);
                if (data != 0 && data->mUnk34.GetXsca() != 0) {
                    fn_80378610(&mUnkD18, 2, chara, chara->mPosition);
                    fn_8037C690(&mUnkD18, data->mUnk34.GetXsca(), data->mUnk3C.GetXsca());
                    fn_803786FC(&mUnkD18, 0);
                    mUnkD18.mUnk358 = (int)chara->mModel.GetMotionFrame(0);
                    if (chara->mAIData.mTarget != 0) {
                        mUnkD18.SetUnk2FC(chara->mAIData.fn_8011BF3C(2));
                    }
                    mUnkD18.mUnk3B4 = 1;
                    mUnk56D4 = chara;
                    PlayerManager::instance_->SetTaskPause(1);
                    PlayerManager::instance_->FreezeTask();
                    EnemyManager::instance_->SetTaskPause(1);
                    EnemyManager::instance_->FreezeTask();
                }
            }
            break;
        case 2:
        case 3:
            if (chara->mCtrlMode == 6 && chara->mUnk560 == 14 && mUnkD18.mUnk000 == 0 &&
                chara->mModel.GetMotionFrame(0) < 3.0f && chara->mSkill != 0) {
                Unk800EFB78* data = fn_800EFB78(chara->mSkill->mUnkB0);
                if (data != 0 && data->mUnk34.GetXsca() != 0) {
                    fn_80378610(&mUnkD18, 3, chara, chara->mPosition);
                    fn_8037C690(&mUnkD18, data->mUnk34.GetXsca(), data->mUnk3C.GetXsca());
                    fn_803786FC(&mUnkD18, 0);
                    mUnkD18.mUnk358 = (int)chara->mModel.GetMotionFrame(0);
                    if (chara->mControl.get() != 0) {
                        mUnkD18.SetUnk2FC(chara->mControl->VFunc17());
                    }
                    if (chara->mAIData.mTarget != 0) {
                        mUnkD18.mUnk3AC = chara->mAIData.mTarget->GetKagenuiCameraAddScale();
                    }
                    mUnkD18.mUnk3B4 = 1;
                    mUnk56D4 = chara;
                    PlayerManager::instance_->SetTaskPause(1);
                    PlayerManager::instance_->FreezeTask();
                    EnemyManager::instance_->SetTaskPause(1);
                    EnemyManager::instance_->FreezeTask();
                }
            }
            break;
        case 1:
        case 4:
        case 5:
        case 6:
            if (chara->mCtrlMode == 6 && chara->mUnk560 == 30 && mUnkD18.mUnk000 == 0 &&
                chara->mModel.GetMotionFrame(0) < 3.0f + Config::instance_->mPlayer.mMagicCutFrame &&
                chara->mSkill != 0) {
                Unk800EFB78* data = fn_800EFB78(chara->mSkill->mUnkB0);
                if (data != 0 && data->mUnk34.GetXsca() != 0) {
                    fn_80378610(&mUnkD18, 2, chara, chara->mPosition);
                    fn_8037C690(&mUnkD18, data->mUnk34.GetXsca(), data->mUnk3C.GetXsca());
                    fn_803786FC(&mUnkD18, 0);
                    mUnkD18.mUnk358 = (int)chara->mModel.GetMotionFrame(0);
                    if (chara->mAIData.mTarget != 0 && chara->mType != 0) {
                        mUnkD18.SetUnk2FC(chara->mAIData.mTarget->GetMeteorCameraTargetOffset(chara->mRotation.y));
                        if (data->mUnk3C.GetXsca() != 0) {
                            mUnkD18.mUnk3AC = chara->mAIData.mTarget->GetMeteorCameraAddScale();
                            mUnkD18.mUnk3B0 =
                                0.4f * (chara->mPosition - chara->mAIData.mTarget->mPosition).fn_8000D3A4();
                        }
                    } else {
                        mUnkD18.SetUnk2FC(chara->mUnkF6C);
                        if (data->mUnk3C.GetXsca() != 0) {
                            mUnkD18.mUnk3B0 = 0.4f * (chara->mPosition - chara->mUnkF6C).fn_8000D3A4();
                        }
                    }
                    if (type == 1 || type == 5) {
                        mUnkD18.mUnk3B4 = 0;
                    } else {
                        mUnkD18.mUnk3B4 = 1;
                    }
                    mUnk56D4 = chara;
                    PlayerManager::instance_->SetTaskPause(1);
                    if (type == 4 || type == 6) {
                        PlayerManager::instance_->FreezeTask();
                    }
                    EnemyManager::instance_->SetTaskPause(1);
                }
            }
            break;
    }
    if (mUnk56D4 != 0) {
        if (GameUI::instance_ != 0) {
            fn_803E598C(GameUI::instance_, 2, 0, mUnk56D4->mSkill->mId);
        }
        NpcManager::instance_->FreezeTask();
        SkillEffectManager::instance_->SetUnk2928(1);
        mUnk10D8->mEventScript->SetTaskPause(1);
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player != 0) {
            if (player->IsUnkM()) {
                player->fn_80154344();
            }
            if (player->mUnk12A7_40) {
                player->fn_80155DAC(0);
            }
        }
    }
    mUnk56D8 = 0;
}

// 0x8036DAA8
bool GameTask::fn_8036DAA8(CharaTask* chara) {
    if (mUnk56D8 != 0 || mUnk56D4 != 0 || mUnkD18.mUnk000 != 0) {
        return false;
    }
    if (mUnk54E4 != 0) {
        return false;
    }
    mUnk56D8 = chara;
    return true;
}

// 0x8036DAF4
int GameTask::fn_8036DAF4(GameScene::HideWall* wall, const CharaTask* chara, int c, int d) {
    if (mUnk10D8 == 0) {
        return 0;
    }
    if (chara->mUnk12A4_80) {
        return 0;
    }
    return mUnk10D8->fn_803CB044(wall, chara, c, d);
}

// 0x8036DB24
int GameTask::fn_8036DB24(GameScene::HideWall* wall, const CharaTask* chara, int from, int to, const atn::Vector3* move) {
    if (mUnk10D8 != 0) {
        return mUnk10D8->fn_803CB474(wall, chara, from, to);
    }
    return 0;
}

// 0x8036DB3C
int GameTask::fn_8036DB3C(atn::Vector3* position, int* id, CharaTask* chara) {
    if (mUnk10D8 == 0) {
        return 0;
    }
    GameScene::HideWall wall;
    if (mUnk10D8->fn_803CB618(&wall, chara) != 0) {
        *id = wall.mStartNo;
        *position = wall.mStart;
        return 1;
    }
    return 0;
}

// 0x8036DBC0
int GameTask::fn_8036DBC0(const atn::Vector3& position, const atn::Vector3& direction, CharaTask* chara) {
    if (mUnk10D8 == 0) {
        return 0;
    }
    if (mUnk10D8->fn_803CB820(position, direction, chara) != 0) {
        return 1;
    }
    if (chara->mCtrlMode == 6) {
        return 0;
    }
    float length = direction.GetSquareLength();
    // Friends open doors only once in four frames.
    bool open = false;
    if (chara->IsUnkF() && (mUnk5744 + chara->mUnk80) % 4 == 0) {
        open = true;
    }
    if (length > (open ? 0.1f : 0.7f) && !chara->mUnk12A7_08) {
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
            if ((gimmick->mKind == 30 || gimmick->mKind == 31) && !gimmick->IsFreezeTask() && gimmick->Slot22()) {
                atn::Vector3 difference = gimmick->mPosition - chara->mPosition;
                float distance = difference.GetSquareLength();
                difference.fn_800F7FF0();
                if (distance < 64.0f) {
                    gmk::ScriptParam param;
                    param.mState = 3;
                    param.mUnk10 = chara;
                    gimmick->ScriptTrigger(&param);
                    chara->fn_8016D0A0(0);
                    return 1;
                }
            }
        }
    }
    return 0;
}

// 0x8036DDD4
PlayerTask* GameTask::fn_8036DDD4() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Vector3 direction = player->fn_8014052C();
    for (PlayerTask* friendTask = FriendManager::instance_->GetFriendTop(); friendTask != 0;
         friendTask = friendTask->GetNext()) {
        if (friendTask->IsFreezeTask() || friendTask->mUnkF50 != 0 || friendTask->fn_80175AEC()) {
            continue;
        }
        if (friendTask->IsUnkI() && !friendTask->fn_8015EB2C()) {
            continue;
        }
        if (friendTask->mStatus.mUnk0C == 0 && !(friendTask->mStatus.mHP / friendTask->mStatus.mUnkE8.mUnk84 < 1.0f) &&
            friendTask->mStatus.mUnk1C >= 0) {
            if (friendTask->vfunc59() == 0) {
                continue;
            }
            if (!friendTask->IsUnkD()) {
                continue;
            }
        }
        atn::Vector3 difference = friendTask->mPosition - player->mPosition;
        float distance = difference.GetSquareLength();
        difference.fn_800F7FF0();
        float length = 30.0f;
        if (Config::instance_->mPlayer.mTouchHelp != 0) {
            length *= 0.667f;
        }
        bool inFront = distance < length * length && difference.fn_801A03E8(direction) > 0.1f;
        if (inFront) {
            return friendTask;
        }
    }
    return 0;
}

// 0x8036E098
GimmickCommon* GameTask::fn_8036E098() {
    bool flag = mGlobalFlag[31] == 1;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Vector3 direction = player->fn_8014052C();
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mUnkE8 == 6 && gimmick->Slot16(player->mPosition, direction, flag)) {
            return gimmick;
        }
    }
    return 0;
}

// 0x8036E170
bool GameTask::fn_8036E170() {
    if (mUnk54E4 != 0 && mUnk54E4 != 14) {
        if (mUnk54E4 != 3) {
            return false;
        }
        if (lbl_8087F9C8 != 0 && lbl_8087F9C8->mUnk25B40 == 0) {
            return false;
        }
        if (lbl_8087F9E0 != 0 && lbl_8087F9E0->mUnk25B40 == 0) {
            return false;
        }
        if (lbl_8087F9D0 != 0 && lbl_8087F9D0->mUnk25B40 == 0) {
            return false;
        }
        if (lbl_8087F9D8 != 0 && lbl_8087F9D8->mUnk25B40 == 0) {
            return false;
        }
        if (lbl_8087F508 != 0) {
            return false;
        }
    }
    bool fadeEnd = mFadeColor->mActive != 0 ? mFadeColor->mTime > mFadeColor->mStart + mFadeColor->mDuration : true;
    if (!fadeEnd) {
        return false;
    }
    if (mFadeColor != 0 && mFadeColor->mActive != 0 && fn_8006A204(mFadeColor) == 0) {
        return false;
    }
    if (fn_80481668(Event::Manager::s_Instance) != 0) {
        return false;
    }
    if (mGlobalFlag[108] != 0 || lbl_8087F610 != 0) {
        return false;
    }
    if (GameUI::instance_->mUnk263C != 0 && GameUI::instance_->mUnk263C->GetState() != 0) {
        return false;
    }
    if (mUnk56D4 != 0 || mUnk56D8 != 0) {
        return false;
    }
    if (mUnk54E4 != 3) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player->fn_8017C974() || mUnk5760 > 0) {
            return false;
        }
        if (player->mMoveSpeed < 0.001f) {
            return false;
        }
        switch (player->mCtrlMode) {
            case 1:
                break;
            case 6:
                if (player->mUnk560 != 4) {
                    return false;
                }
                break;
            default:
                return false;
        }
    }
    if (mUnk10D8 != 0 && mUnk10D8->mEventScript != 0 && mUnk10D8->mEventScript->mUnkE8 > 0) {
        return false;
    }
    if (atn::NandManager::instance_ != 0) {
        int result;
        if (atn::NandManager::instance_->IsProcessing(result)) {
            return false;
        }
    }
    return true;
}

// 0x8036E430
void GameTask::OpenFieldMenu(int page, int arg2) {
    mFadeCapture->mUnk78 = 18;
    mFadeCapture->fn_8006A900();
    mUnk5684 = 1;
    mUnk5688 = page;
    mUnk568C = arg2;
}

// 0x8036E494
void GameTask::fn_8036E494() {
    mFadeCapture->mTime = 0;
    mFadeCapture->mColorStart = 0xFFFFFFFF;
    mFadeCapture->mColorEnd = 0xFF000000;
    mFadeCapture->mStart = 0;
    mFadeCapture->mHold = 100000;
    mFadeCapture->mDuration = 15;
    mFadeCapture->mDepth = -5.0f;
    mFadeCapture->mActive = 1;
    if (mUnk5590 != 0) {
        fn_80570A18(mUnk5590, 1);
        fn_80570A44(mUnk5590, 1);
        mUnk5594 = 0;
        mUnk55A4 = 0;
    }
    fn_8056B3D8(mUnk558C.get());

    NewCampTask::OpenOption option;
    if (mUnk5688 >= 0) {
        option.mUnk00 = mUnk5688;
    }
    if (mUnk568C >= 0) {
        switch (option.mUnk00) {
            case 2:
                option.mUnk04 = mUnk568C;
                break;
            case 5:
                option.mUnk08 = mUnk568C;
                break;
            case 4:
                option.mUnk10 = mUnk568C;
                break;
        }
    }
    fn_8036EA6C(1);
    if (mCampTask != 0) {
        mCampTask->MeltTask();
        fn_8052C10C(mCampTask, &option);
    }
    atn::SoundManager::instance_->mUnk34B4 = 1;
    fn_8004A1D4(atn::AudioDevice::GetInstance(), 8);
    EnvSeManager::instance_->SetUnk06C(4);
    atn::EffectManager::instance_->mUnkD0 = 1;
}

// 0x8036E624
void GameTask::CloseFieldMenu() {
    if (mUnk5590 != 0) {
        fn_80570A18(mUnk5590, 0);
        fn_80570A44(mUnk5590, 0);
    }
    fn_8056BD38(mUnk558C.get());
    fn_8036EE0C();
    if (mCampTask != 0) {
        mCampTask->FreezeTask();
    }
    atn::SoundManager::instance_->mUnk34B4 = 0;
    fn_8004A1D4(atn::AudioDevice::GetInstance(), atn::AudioDevice::GetInstance()->mUnk8C0);
    EnvSeManager::instance_->SetUnk06C(1);
    fn_803CE070(lbl_8087F480);
    atn::EffectManager::instance_->mUnkD0 = 0;
}

// 0x8036E6D4
void GameTask::fn_8036E6D4(int shopType, int arg2, int arg3) {
    if (instance_ != 0) {
        instance_->SetGlobalFlag(916, 1, 0);
    }
    fn_8036EA6C(3);
    switch (shopType) {
        case 0:
            fn_80584FE8(this, shopType, arg2, arg3);
            break;
        case 1:
            fn_80584FE8(this, shopType, arg2, arg3);
            break;
        case 4:
            fn_80584FE8(this, 4, arg2, arg3);
            break;
        case 2:
            if (arg2 == 0) {
                fn_80588688(this, arg2, arg3);
            } else if (arg2 == 1) {
                fn_8058ABF8(this, arg2, arg3, 0);
            } else if (arg2 == 2) {
                fn_80586DB4(this, arg2, arg3);
            } else if (arg2 == 3) {
                fn_8058ABF8(this, arg2, arg3, 1);
            } else if (arg2 == 4) {
                fn_8058ABF8(this, arg2, arg3, 2);
            } else if (arg2 == 5) {
                fn_8058ABF8(this, arg2, arg3, 3);
            } else {
                fn_80588688(this, arg2, arg3);
            }
            break;
    }
    if (fn_80481654(Event::Manager::s_Instance) != 0) {
        fn_8048169C(Event::Manager::s_Instance, 1);
    }
}

// 0x8036E89C
void GameTask::fn_8036E89C() {
    if (instance_ != 0) {
        instance_->SetGlobalFlag(916, 0, 0);
    }
    fn_8036EE0C();
    if (lbl_8087F9C8 != 0) {
        lbl_8087F9C8->DeleteTask();
    }
    if (lbl_8087F9E0 != 0) {
        lbl_8087F9E0->DeleteTask();
    }
    if (lbl_8087F9D0 != 0) {
        lbl_8087F9D0->DeleteTask();
    }
    if (lbl_8087F9D8 != 0) {
        lbl_8087F9D8->DeleteTask();
    }
}

// 0x8036E92C
void GameTask::fn_8036E92C() {
    fn_8036EA6C(4);
    MenuSaveTask::SetTask(this);
}

// 0x8036E964
void GameTask::fn_8036E964() {
    fn_8036EE0C();
    if (lbl_8087F068 != 0) {
        lbl_8087F068->DeleteTask();
    }
}

// 0x8036E994
void GameTask::fn_8036E994(int arg1, int arg2, int arg3) {
    fn_8036EA6C(5);
    mSelectMember = fn_80571630(this, arg1, 1);
    mUnk5754 = arg2;
    mUnk5758 = arg3;
}

// 0x8036EA04
void GameTask::fn_8036EA04() {
    fn_8036EA6C(3);
    fn_80468F54(this);
}

// 0x8036EA3C
void GameTask::fn_8036EA3C() {
    fn_8036EE0C();
    if (lbl_8087F508 != 0) {
        lbl_8087F508->DeleteTask();
    }
}

// 0x8036EA6C
void GameTask::fn_8036EA6C(int state) {
    mUnk5680 = mUnk54E4;
    mUnk54E4 = state;
    switch (state) {
        case 1:
            mUnk10D8->FreezeTask();
            GetCurrentMap()->FreezeTask();
            BattleTask::instance_->FreezeTask();
            PlayerManager::instance_->FreezeTask();
            EnemyManager::instance_->FreezeTask();
            NpcManager::instance_->FreezeTask();
            ChaseManager::sInstance->FreezeTask();
            lbl_8087EE68->FreezeTask();
            GimmickManager::instance_->FreezeTask();
            atn::EffectManager::instance_->FreezeTask();
            MapManager::instance_->SetUnk14C(6);
            lbl_8087F480->FreezeTask();
            GameUI::instance_->FreezeTask();
            if (lbl_8087F9F8 != 0) {
                lbl_8087F9F8->FreezeTask();
            }
            if (lbl_8087F9C8 != 0) {
                lbl_8087F9C8->FreezeTask();
            }
            if (lbl_8087F9E0 != 0) {
                lbl_8087F9E0->FreezeTask();
            }
            if (lbl_8087F9D0 != 0) {
                lbl_8087F9D0->FreezeTask();
            }
            if (lbl_8087F9D8 != 0) {
                lbl_8087F9D8->FreezeTask();
            }
            if (lbl_8087F508 != 0) {
                lbl_8087F508->FreezeTask();
            }
            SkillEffectManager::instance_->FreezeTask();
            if (Event::Manager::s_Instance != 0) {
                Event::Manager::s_Instance->FreezeTask();
            }
            break;
        case 3:
        case 4:
        case 5:
            MapManager::instance_->SetTaskPause(1);
            BattleTask::instance_->SetTaskPause(1);
            PlayerManager::instance_->SetTaskPause(1);
            EnemyManager::instance_->SetTaskPause(1);
            NpcManager::instance_->SetTaskPause(1);
            lbl_8087EE68->SetTaskPause(1);
            atn::EffectManager::instance_->SetTaskPause(1);
            EnvSeManager::instance_->SetTaskPause(1);
            mUnk10D8->SetTaskPause(1);
            if (Event::Manager::s_Instance != 0) {
                Event::Manager::s_Instance->SetTaskPause(1);
            }
            break;
        case 2:
            PlayerManager::instance_->GetHead()->mUnk54C |= 0x10;
            break;
    }
    if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
        TownTask::instance_->mMiniMap->FreezeTask();
    }
    fn_804A2F98(lbl_8087F580);
    fn_804A313C(lbl_8087F580);
    GameUI::instance_->mUnk263C->FreezeTask();
    GameUI::instance_->mUnk2640->FreezeTask();
    lbl_8087F578->FreezeTask();
    GameTimer::instance_->FreezeTask();
    fn_800D0518(atn::SoundManager::instance_, 1, 0.2f, 30);
    atn::SoundManager::instance_->mUnk34D4 = 2;
    fn_800CFBA0(atn::SoundManager::instance_, 8, 1, 4, 15);
    if (fn_800D089C(atn::SoundManager::instance_, 1, 1) > 0 && GameBgm::instance_ != 0 &&
        GameBgm::instance_->GetNumber() != 0x67) {
        fn_800CFBA0(atn::SoundManager::instance_, 2, 1, 4, 15);
    }
}

// 0x8036EE0C
void GameTask::fn_8036EE0C() {
    switch (mUnk54E4) {
        case 1:
            mUnk10D8->MeltTask();
            GetCurrentMap()->MeltTask();
            BattleTask::instance_->MeltTask();
            PlayerManager::instance_->MeltTask();
            EnemyManager::instance_->MeltTask();
            NpcManager::instance_->MeltTask();
            ChaseManager::sInstance->MeltTask();
            lbl_8087EE68->MeltTask();
            GimmickManager::instance_->MeltTask();
            atn::EffectManager::instance_->MeltTask();
            MapManager::instance_->SetUnk14C(0);
            lbl_8087F480->MeltTask();
            GameUI::instance_->MeltTask();
            if (lbl_8087F9F8 != 0) {
                lbl_8087F9F8->MeltTask();
            }
            if (lbl_8087F9C8 != 0) {
                lbl_8087F9C8->MeltTask();
            }
            if (lbl_8087F9E0 != 0) {
                lbl_8087F9E0->MeltTask();
            }
            if (lbl_8087F9D0 != 0) {
                lbl_8087F9D0->MeltTask();
            }
            if (lbl_8087F9D8 != 0) {
                lbl_8087F9D8->MeltTask();
            }
            if (lbl_8087F508 != 0) {
                lbl_8087F508->MeltTask();
            }
            SkillEffectManager::instance_->MeltTask();
            if (Event::Manager::s_Instance != 0) {
                Event::Manager::s_Instance->MeltTask();
            }
            break;
        case 3:
        case 4:
        case 5:
            MapManager::instance_->SetTaskPause(0);
            BattleTask::instance_->SetTaskPause(0);
            PlayerManager::instance_->SetTaskPause(0);
            EnemyManager::instance_->SetTaskPause(0);
            NpcManager::instance_->SetTaskPause(0);
            lbl_8087EE68->SetTaskPause(0);
            atn::EffectManager::instance_->SetTaskPause(0);
            EnvSeManager::instance_->SetTaskPause(0);
            mUnk10D8->SetTaskPause(0);
            fn_803E4100(GameUI::instance_);
            if (Event::Manager::s_Instance != 0) {
                Event::Manager::s_Instance->SetTaskPause(0);
            }
            break;
        case 2:
            PlayerManager::instance_->GetHead()->mUnk54C &= ~0x10;
            break;
    }

    bool hide = mUnk5680 == 1 || mUnk5680 == 3 || mUnk5680 == 4 || mUnk5680 == 5 || mUnk5680 == 14;
    if (!hide) {
        fn_804A2FBC(lbl_8087F580);
        GameTimer::instance_->MeltTask();
    }
    if (!hide) {
        if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
            TownTask::instance_->mMiniMap->MeltTask();
        }
        GameUI::instance_->mUnk263C->MeltTask();
        GameUI::instance_->mUnk2640->MeltTask();
        lbl_8087F578->MeltTask();
    }
    fn_804A313C(lbl_8087F580);
    if (!(1 <= mUnk5680 && mUnk5680 <= 5)) {
        fn_800D0518(atn::SoundManager::instance_, 1, 1.0f, 30);
        atn::SoundManager::instance_->mUnk34D4 = 1;
        fn_800CFBA0(atn::SoundManager::instance_, 8, 0, 4, 15);
        fn_800CFBA0(atn::SoundManager::instance_, 2, 0, 4, 15);
        Config::instance_->mUnk48C.mUnk14[36] = true;
        Config::instance_->mUnk48C.mUnk14[7] = true;
    }
    if (mUnk54E4 == 1 && (mUnk5680 == 3 || mUnk5680 == 4 || mUnk5680 == 5)) {
        mUnk54E4 = mUnk5680;
        mUnk5680 = 0;
        if (lbl_8087F9C8 != 0) {
            lbl_8087F9C8->VFunc14();
        }
        if (lbl_8087F9E0 != 0) {
            lbl_8087F9E0->VFunc14();
        }
        if (lbl_8087F9D0 != 0) {
            lbl_8087F9D0->VFunc14();
        }
        if (lbl_8087F9D8 != 0) {
            lbl_8087F9D8->VFunc14();
        }
    } else {
        mUnk54E4 = mUnk5680;
    }
}

inline void GameTask::ShowLearnedSkill(PlayerTask* player, int no) {
    Inventory::Unk6020& info = Inventory::instance_->mUnkDF30;
    info.mPlayer = player;
    info.mGrowth = player->mStatus.mUnk1A8;
    info.mGrowth.mUnk08 = 0.0f;
    info.mUnk8C = 0;
    info.mUnk80 = 0;
    info.mUnk88 = 0;
    Inventory::instance_->mUnkDFC0 = no;
    fn_80371790();
    fn_80374D64();
}

// 0x8036F268
void GameTask::fn_8036F268(int mapType, int mapId, int mapSubId, int pointId, int arg5, GameSaveData* saveData,
                           int fadeType, int arg8) {
    if (saveData == 0) {
        fn_803BAAE0(mUnk5628);
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        int type = db::GetPlayerTypeFromCharaId(player->mCharaId);
        if (type >= 0 && type <= Inventory::PARTY_MAX - 1) {
            Inventory::instance_->mStatus[type] = player->mStatus;
            Inventory::instance_->mStatus[type].mOwner = 0;
            Inventory::instance_->mStatus[type].mUnk380.clear();
        }
    }
    mNextSceneInfo.mSaveData = saveData;
    if (saveData != 0) {
        mNextSceneInfo.mUnk34 = 0;
        mNextSceneInfo.mMapType = saveData->mMapType;
        mNextSceneInfo.mMapId = saveData->mMapId;
        mNextSceneInfo.mMapSubId = saveData->mMapSubId;
        mNextSceneInfo.mPointId = -1;
    } else {
        mNextSceneInfo.mUnk34 = mUnk5628;
        mNextSceneInfo.mMapType = mapType;
        mNextSceneInfo.mMapId = mapId;
        mNextSceneInfo.mMapSubId = mapSubId;
        mNextSceneInfo.mPointId = pointId;
    }
    if (mUnk10D8 != 0 && mUnk10D8->GetMap() != 0) {
        mNextSceneInfo.mUnk18 = mUnk10D8->GetMap()->mType;
        mNextSceneInfo.mUnk1C = mUnk10D8->GetMap()->mId;
        mNextSceneInfo.mUnk20 = mUnk10D8->GetMap()->mSubId;
    } else {
        mNextSceneInfo.mUnk18 = -1;
        mNextSceneInfo.mUnk1C = -1;
        mNextSceneInfo.mUnk20 = -1;
    }
    mNextSceneInfo.mUnk24 = arg5;
    mNextSceneInfo.mUnk2C = 1;
    if (mFadeState == 1) {
        mFadeColor->mDepth = -100.1f;
    }
    mFadeCapture->mTime = 0;
    mFadeCapture->mStart = 0;
    mFadeCapture->mHold = 9999999;
    mFadeCapture->mColorStart = 0xFFFFFFFF;
    mFadeCapture->mColorEnd = 0xFF000000;
    mFadeCapture->mUnk78 = fadeType;
    mFadeCapture->mDuration = 30;
    if (mUnk563C >= 0) {
        mFadeCapture->mActive = 1;
        mUnk563C = -1;
    }
    if (saveData == 0) {
        mUnk5670 = 0;
    }

    int oldMapType = mOption.mMapType;
    int oldMapId = mOption.mMapId;
    mOption.mMapType = mNextSceneInfo.mMapType;
    mOption.mMapId = mNextSceneInfo.mMapId;
    mOption.mMapSubId = mNextSceneInfo.mMapSubId;
    mOption.mPointId = mNextSceneInfo.mPointId;

    mGlobalFlag[6] = 0;
    mGlobalFlag[27] = 0;
    mGlobalFlag[37] = 0;
    mGlobalFlag[3] = 0;
    mGlobalFlag[10] = 0;
    mGlobalFlag[11] = 0;
    mGlobalFlag[31] = 0;
    mGlobalFlag[32] = 0;
    mGlobalFlag[38] = 0;
    mGlobalFlag[43] = 0;
    mGlobalFlag[100] = 0;
    mGlobalFlag[102] = 0;
    mGlobalFlag[104] = 0;
    mGlobalFlag[105] = 0;
    mGlobalFlag[109] = 0;
    mGlobalFlag[137] = 0;
    mGlobalFlag[206] = 0;
    mGlobalFlag[210] = 0;
    mGlobalFlag[905] = 0;
    mGlobalFlag[906] = 0;
    mGlobalFlag[208] = 0;
    mGlobalFlag[212] = 0;
    mGlobalFlag[1352] = 0;
    mGlobalFlag[103] = 0;
    mGlobalFlag[217] = 0;
    mGlobalFlag[219] = 0;
    mGlobalFlag[281] = 0;
    mGlobalFlag[282] = 0;
    mGlobalFlag[101] = 0;
    mGlobalFlag[908] = 0;
    mGlobalFlag[909] = 0;
    mGlobalFlag[910] = 0;
    mGlobalFlag[288] = 0;
    mGlobalFlag[289] = 0;
    mGlobalFlag[916] = 0;
    mGlobalFlag[291] = 0;
    mGlobalFlag[917] = 0;
    mGlobalFlag[918] = 0;
    mGlobalFlag[921] = 0;

    if (atn::RenderManager::instance_->mLayers[4] != 0) {
        atn::RenderManager::instance_->mLayers[4]->SetEnabled(1);
    }
    if (atn::RenderManager::instance_->mLayers[3] != 0) {
        atn::RenderManager::instance_->mLayers[3]->SetEnabled(1);
    }
    atn::RenderConfig::instance_->mShadow.mEnabled = 1;
    atn::RenderConfig::instance_->mUnk02C = 0;
    mUnk56F4.clear();
    mTutorialPopupQueue.clear();

    if (oldMapType != mOption.mMapType || oldMapId != mOption.mMapId) {
        UpdateDungeonFinished();
    } else {
        mUnk5698 = 0;
    }
    lbl_8087F4E8->mField04.mField84 = 0;
    if (GameVoice::instance_ != 0) {
        fn_803EBAC8(GameVoice::instance_, 60, 0);
        fn_803EB4A8(GameVoice::instance_, 0, 0);
    }
    if (GameUI::instance_ != 0 && GameUI::instance_->mUnk2638 != 0) {
        fn_803E63D0(GameUI::instance_);
    }
    if (mTutorialPopup != 0 && mTutorialPopup->mUnk48 == 142) {
        mTutorialPopup->DeleteTask();
        mTutorialPopup = 0;
    }
    if (saveData != 0) {
        if (SongManager::instance_ != 0) {
            fn_805A2FD8(SongManager::instance_, 0);
        }
        if (atn::SoundManager::instance_ != 0) {
            fn_800CFD18(atn::SoundManager::instance_, this, 15);
        }
    }

    // Some maps share their music.
    int stop = 1;
    if (oldMapType == 2) {
        switch (oldMapId) {
            case 0x21:
            case 0x3F:
                if (mOption.mMapType == 2 && (mOption.mMapId == 0x21 || mOption.mMapId == 0x3F)) {
                    stop = 0;
                }
                break;
            case 0x22:
                if (mOption.mMapType == 2 && mOption.mMapId == 0x22) {
                    stop = 0;
                }
                break;
            case 0x28:
                if (mOption.mMapType == 2 && mOption.mMapId == 0x28) {
                    stop = 0;
                }
                break;
        }
    }
    if (stop && GameBgm::instance_ != 0 && GameBgm::instance_->GetNumber() > 0 &&
        !GameBgm::instance_->fn_8037D34C()) {
        GameBgm::instance_->fn_8037D3E8(1, 16, 45);
    }
}

// 0x8036FB4C
void GameTask::fn_8036FB4C(int arg1) {
    mUnk54E4 = 12;
    mUnk10D8->mEventScript->SetTaskPause(1);
    PlayerManager::instance_->SetTaskPause(1);
    EnemyManager::instance_->SetTaskPause(1);
    NpcManager::instance_->SetTaskPause(1);
    lbl_8087EE68->SetTaskPause(1);
    atn::EffectManager::instance_->SetTaskPause(1);
    mUnk56E4 = 0;
    mFadeCapture->mTime = 0;
    mFadeCapture->mHold = 9999999;
    mFadeCapture->mColorStart = 0xFFFFFFFF;
    mFadeCapture->mColorEnd = 0xFF000000;
    mFadeCapture->mUnk78 = 18;
    mFadeCapture->mDuration = 30;
    if (mUnk563C >= 0) {
        mFadeCapture->mActive = 1;
        mUnk563C = -1;
    }
    fn_803E4510(GameUI::instance_);
    mUnk56E8 = arg1;
    lbl_8087F4E8->mField04.mField84 = 0;
}

// 0x8036FC58
void GameTask::fn_8036FC58() {
    mUnk54E4 = 0;
    mUnk10D8->mEventScript->SetTaskPause(0);
    PlayerManager::instance_->SetTaskPause(0);
    EnemyManager::instance_->SetTaskPause(0);
    NpcManager::instance_->SetTaskPause(0);
    lbl_8087EE68->SetTaskPause(0);
    atn::EffectManager::instance_->SetTaskPause(0);
    mFadeCapture->mTime = 0;
    mFadeCapture->mHold = 0;
    mFadeCapture->mColorStart = 0xFF000000;
    mFadeCapture->mColorEnd = 0;
    mFadeCapture->mUnk78 = 18;
    mFadeCapture->mDuration = 30;
    if (mUnk563C >= 0) {
        mFadeCapture->mActive = 1;
        mUnk563C = -1;
    }
    mCamera.fn_803933A4();
    lbl_8087F4E8->mField04.mField84 = 1;
}

// 0x8036FD4C
bool GameTask::fn_8036FD4C() {
    bool loading = false;
    if (!mNextSceneInfo.mUnk28->IsQueriedTask()) {
        loading = true;
    }
    if (!PlayerManager::instance_->IsChildTaskAllQueried()) {
        loading = true;
    }
    if (!EnemyManager::instance_->IsChildTaskAllQueried()) {
        loading = true;
    }
    if (!NpcManager::instance_->IsChildTaskAllQueried()) {
        loading = true;
    }
    if (fn_800F3490(BattleTask::instance_) != 0) {
        loading = true;
    }
    if (fn_803D1574(GameUI::instance_) != 0) {
        loading = true;
    }
    if (!lbl_8087F8A8->IsChildTaskAllQueried()) {
        loading = true;
    }
    if (!lbl_8087F040->IsChildTaskAllQueried()) {
        loading = true;
    }
    if (fn_8006D3F8(atn::Font::instance_) != 0) {
        loading = true;
    }
    if (mFadeCapture->mTime < mFadeCapture->mStart + mFadeCapture->mDuration) {
        loading = true;
    } else if (loading) {
        fn_8046ECDC(atn::Loader::sInstance, 1);
    }
    return loading;
}

// 0x8036FE74
void GameTask::fn_8036FE74(atn::Vector3& position, atn::Vector3& rotation) {
    position = lbl_807C7030;
    rotation = lbl_807C7030;
    if (mNextSceneInfo.mSaveData != 0) {
        const GameSaveData* saveData = mNextSceneInfo.mSaveData;
        position = saveData->mPosition;
        rotation = saveData->mRotation;
    } else if (mNextSceneInfo.mUnk28 != 0) {
        const GameScene* scene = mNextSceneInfo.mUnk28;
        const gs::WarpPoint* point = scene->FindPoint(mNextSceneInfo.mPointId);
        if (point == 0) {
            point = scene->FindDefaultPoint();
        }
        if (point != 0) {
            position = point->mPosition;
            rotation.y = point->mRotationY;
        }
    } else if (mOption.mSaveData != 0) {
        const GameSaveData* saveData = mOption.mSaveData;
        position = saveData->mPosition;
        rotation = saveData->mRotation;
    } else if (mUnk10D8 != 0) {
        const GameScene* scene = mUnk10D8;
        const gs::WarpPoint* point = scene->FindPoint(mOption.mPointId);
        if (point == 0) {
            point = scene->FindDefaultPoint();
        }
        if (point != 0) {
            position = point->mPosition;
            rotation.y = point->mRotationY;
        }
    }
}

// 0x80370094
void GameTask::fn_80370094(int no) {
    if (atn::ErrorMessage::instance_ != 0) {
        char text[0x100];
        if (mSceneNo > no) {
            memset(text, 0, sizeof(text));
            sprintf(text, "[WARNING] rollback chapter %d -> %d\n", mSceneNo, no);
            atn::ErrorMessage::instance_->AddError(text);
        }
        if (mSceneNo < 0 || 999999 < mSceneNo) {
            memset(text, 0, sizeof(text));
            sprintf(text, "[WARNING] chapter is out of range %d\n", no);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
    mSceneNo = no;
}

// 0x80370174
int GameTask::GetGlobalFlag(int index) const {
    if ((unsigned int)index > GLOBAL_FLAG_LAST) {
        if (atn::ErrorMessage::instance_ != 0) {
            char text[0x100];
            sprintf(text, "GetGlobalFlag:Index Out Of Bounds! %d", index);
            atn::ErrorMessage::instance_->AddError(text);
        }
        return 0;
    }
    return mGlobalFlag[index];
}

// 0x803701E0: a skill of a player is on or off, also in the Inventory.
static void fn_803701E0(PlayerTask* player, int no, int enable) {
    if (player == 0) {
        return;
    }
    int type = db::GetPlayerTypeFromCharaId(player->mCharaId);
    if (!(0 <= type && type < Inventory::PARTY_MAX)) {
        return;
    }
    CharaStatusBase::Unk1A8& skills = Inventory::instance_->mStatus[type].mUnk1A8;
    if (enable) {
        skills.Learn(no);
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_801092C8(20, player, no, 0);
        }
    } else {
        skills.Forget(no);
    }
    if (player != 0) {
        if (skills.IsLearned(no)) {
            player->mStatus.mUnk1A8.Learn(no);
        } else {
            player->mStatus.mUnk1A8.Forget(no);
        }
    }
}

// 0x80370320
void GameTask::SetGlobalFlag(int index, int value, int arg2) {
    if ((unsigned int)index > GLOBAL_FLAG_LAST) {
        if (atn::ErrorMessage::instance_ != 0) {
            char text[0x100];
            sprintf(text, "SetGlobalFlag:Index Out Of Bounds! %d", index);
            atn::ErrorMessage::instance_->AddError(text);
        }
        return;
    }
    if (index == 0) {
        return;
    }
    if (mGlobalFlag[283] > 0 &&
        (index == 136 || index == 286 || index == 287 || index == 6 || index == 208 || index == 5)) {
        return;
    }
    if (Config::instance_->mUnk194 != 0 && (index == 287 || index == 6)) {
        return;
    }
    int oldValue = mGlobalFlag[index];
    mGlobalFlag[index] = value;
    if (mUnk10D8 != 0 && mUnk10D8->mEventScript != 0) {
        mUnk10D8->mEventScript->fn_803AB96C(1, index, oldValue, value);
    }
    if (arg2 != 0) {
        return;
    }

    if (oldValue != value && Inventory::instance_ != 0 && PlayerManager::instance_ != 0) {
        PlayerTask* player = PlayerManager::instance_->GetUnk54();
        if (index == 5) {
            fn_803701E0(player, 10, value == 0);
            fn_803701E0(player, 13, value == 0);
        }
        if (index == 136) {
            fn_803701E0(player, 9, value == 0);
            if (player != 0 && player->mStatus.mUnk1A8.IsLearned(9)) {
                ShowLearnedSkill(player, 9);
            }
        }
        if (index == 286) {
            fn_803701E0(player, 61, value == 0);
            if (player != 0 && player->mStatus.mUnk1A8.IsLearned(61)) {
                ShowLearnedSkill(player, 61);
            }
        }
        if (index == 287) {
            fn_803701E0(player, 2, value == 0);
            if (player != 0 && player->mStatus.mUnk1A8.IsLearned(2)) {
                ShowLearnedSkill(player, 2);
            }
        }
    }

    if (((index >= 140 && index <= 350) || (index >= 430 && index <= 480)) && oldValue != value && value != 0) {
        const TutorialParam* param = fn_8021F09C(index);
        if (param != 0 && (SetConfig::instance_->mUnk7C != 0 || index == 435) &&
            (mGlobalFlag[283] == 0 || index == 440 || index == 441)) {
            if (param->mUnk04 != 0) {
                fn_80376324(index);
            } else {
                if (!mUnk56F4.full()) {
                    mUnk56F4.push_back(index);
                }
                fn_803E43B8(GameUI::instance_, 1, index);
            }
        }
    }
    if (index == 172 && value != 0) {
        fn_803E4434(GameUI::instance_, 1, -1);
    }
    if (index == 109 && value != 0) {
        fn_801E97DC(lbl_8087F120);
    }
    if (index == 37 && value == 0 && oldValue != 0) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (player != 0) {
            mGlobalFlag[index] = oldValue;
            if (player->IsUnkM()) {
                player->fn_80154344();
            }
            if (player->mUnk12A7_40) {
                player->fn_80155DAC(0);
            }
            mGlobalFlag[index] = value;
        }
    }
}

// 0x80370A78
int GameTask::GetLocalFlag(int index) const {
    if ((unsigned int)index > LOCAL_FLAG_LAST) {
        if (atn::ErrorMessage::instance_ != 0) {
            char text[0x100];
            sprintf(text, "GetLocalFlag:Index Out Of Bounds! %d", index);
            atn::ErrorMessage::instance_->AddError(text);
        }
        return 0;
    }
    return mLocalFlag[index];
}

// 0x80370AE4
void GameTask::SetLocalFlag(int index, int value) {
    if ((unsigned int)index > LOCAL_FLAG_LAST) {
        if (atn::ErrorMessage::instance_ != 0) {
            char text[0x100];
            sprintf(text, "SetLocalFlag:Index Out Of Bounds! %d", index);
            atn::ErrorMessage::instance_->AddError(text);
        }
    } else {
        int oldValue = mLocalFlag[index];
        mLocalFlag[index] = value;
        if (mUnk10D8 != 0 && mUnk10D8->mEventScript != 0) {
            mUnk10D8->mEventScript->fn_803AB96C(0, index, oldValue, value);
        }
    }
}

// 0x80370B78
void GameTask::fn_80370B78(int color, int duration, int start, float depth) {
    mFadeState = 1;
    mFadeColor->mTime = 1;
    mFadeColor->mColorStart = color & 0xFFFFFF;
    mFadeColor->mColorEnd = color;
    mFadeColor->mStart = start;
    mFadeColor->mHold = 999999999;
    mFadeColor->mDuration = duration;
    mFadeColor->mDepth = depth;
    mFadeColor->mActive = 1;
}

// 0x80370BD0
void GameTask::fn_80370BD0(int duration, int start, float depth) {
    unsigned int color = mFadeColor->mColorEnd;
    mFadeState = 2;
    mFadeColor->mTime = 1;
    mFadeColor->mColorStart = color;
    mFadeColor->mColorEnd = color & 0xFFFFFF;
    mFadeColor->mStart = start;
    mFadeColor->mHold = 0;
    mFadeColor->mDuration = duration;
    mFadeColor->mDepth = depth;
    mFadeColor->mActive = 1;
}

// 0x80370C2C
bool GameTask::fn_80370C2C() const {
    if (mFadeColor->mActive != 0) {
        return mFadeColor->mTime > mFadeColor->mStart + mFadeColor->mDuration;
    }
    return true;
}

// 0x80370C6C
void GameTask::fn_80370C6C() {
    if (mUnk10D8->GetMap()->mType == 3 || mUnk10D8->GetMap()->mType == 4) {
        return;
    }
    mFadeCapture->mUnk78 = 18;
    mFadeCapture->fn_8006A900();
    mUnk566C = 1;
}

// 0x80370CD0
void GameTask::fn_80370CD0() {
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->ChangeBgm(0, 0.0f, 30, 1, 0);
    }
    if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
        TownTask::instance_->mMiniMap->FreezeTask();
    }
    if (GameVoice::instance_ != 0 && mUnk5638 == 0 && PlayerManager::instance_ != 0) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player != 0 && db::GetPlayerTypeFromCharaId(player->mCharaId) == 0 && player->IsUnkI()) {
            GameVoice::instance_->fn_803EA77C(0, 38, 0, 1.0f, 10.0f);
        }
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        player->mAIData.mUnkC0 = 0;
    }
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        enemy->mAIData.mUnkC0 = 0;
    }
    if (mUnk54E4 == 8) {
        Event::Manager::s_Instance->FreezeTask();
        fn_8048169C(Event::Manager::s_Instance, 1);
        fn_8047E528(Event::Manager::s_Instance);
    }
    GameUI::instance_->FreezeTask();
    GameUI::instance_->mUnk263C->Close(1);
    GameUI::instance_->mUnk263C->CloseChoice();
    fn_803B6C88(GameUI::instance_->mUnk2640, 1);
    BattleTask::instance_->FreezeTask();
    lbl_8087EE68->FreezeTask();
    PlayerManager::instance_->SetTaskPause(1);
    EnemyManager::instance_->SetTaskPause(1);
    NpcManager::instance_->SetTaskPause(1);
    SkillEffectManager::instance_->FreezeTask();
    if (mUnk10D8 != 0) {
        mUnk10D8->FreezeTask();
    }
    if (mTutorialPopup != 0) {
        mTutorialPopup->DeleteTask();
        mTutorialPopup = 0;
    }
    mUnk56F4.clear();
    mTutorialPopupQueue.clear();
    int arg = 0;
    if (mGlobalFlag[211] != 0) {
        arg = 1;
    }
    fn_80376B68(this, arg);

    mFadeCapture->mTime = 0;
    mFadeCapture->mColorStart = 0xFFFFFFFF;
    mFadeCapture->mColorEnd = 0x00FFFFFF;
    mFadeCapture->mStart = 2;
    mFadeCapture->mHold = 0;
    mFadeCapture->mDuration = 30;
    mFadeCapture->mStep = 1;
    mFadeCapture->mDepth = -100.0f;
    mFadeCapture->mActive = 1;
    mFadeCapture->mDepth = -5.0f;
    mUnk54E4 = 6;
}

// 0x80370F8C
void GameTask::fn_80370F8C(int retry, GameSaveData* saveData, int arg3) {
    if (retry) {
        mUnk574C = mGlobalFlag[282] + 1;
    }
    if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
        TownTask::instance_->mMiniMap->MeltTask();
    }
    GameUI::instance_->MeltTask();
    BattleTask::instance_->MeltTask();
    lbl_8087EE68->MeltTask();
    PlayerManager::instance_->SetTaskPause(1);
    EnemyManager::instance_->SetTaskPause(1);
    NpcManager::instance_->SetTaskPause(1);
    SkillEffectManager::instance_->MeltTask();
    GameUI::instance_->mUnk263C->Close(1);
    fn_803B6C88(GameUI::instance_->mUnk2640, 1);
    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
        fn_805AA738(lbl_8087F9F8);
        instance_->fn_803743AC();
    }
    Event::Manager::s_Instance->MeltTask();
    GameBgm::instance_->ChangeBgm(0, 1.0f, 60, 1, 0);
    if (arg3 == 0) {
        if (saveData != 0) {
            instance_->fn_8036F268(0, 0, 0, 0, 1, saveData, 18, 0);
        } else {
            instance_->fn_8036F268(0, 0, 0, 0, 1, mSaveBuffer->GetData(), 18, 0);
        }
    } else if (mUnk10D8 != 0) {
        mUnk10D8->MeltTask();
    }
}

// 0x80371164
void GameTask::fn_80371164() {
    int id;
    if (201000 <= mSceneNo && mSceneNo < 205000) {
        id = 403;
    } else if (205000 <= mSceneNo && mSceneNo < 301000) {
        id = 408;
    } else {
        id = 201;
    }
    bool arena = false;
    if (GetCurrentMap() != 0) {
        int mapType = GetCurrentMap()->mType;
        int mapId = GetCurrentMap()->mId;
        if (mapType == 2 && (mapId == 22 || mapId == 20)) {
            id = 312;
            arena = true;
        }
    }
    const Unk80216544* entry = fn_80216544(id, instance_->mGlobalFlag[99]);
    if (entry != 0) {
        mUnk5668 = 1;
        fn_8036F268(entry->mMapType, entry->mMapId, entry->mMapSubId, arena ? 200 : entry->mPointId, 1, 0, 18, 0);
    }
}

// 0x803712BC
void GameTask::fn_803712BC() {
    atn::FadeColor* fade = atn::FadeColor::fn_8006A250(mParent, 5, 0xFF000000, 0xFF000000);
    fade->mActive = 1;
    fade->mDeleteAtEnd = 1;
    SequenceRegister::GetInstance()->SetNext("Title");
    DeleteTask();
}

// 0x80371320
void GameTask::fn_80371320(PlayerTask* player) {
    if (mGamePauseTask != 0) {
        mGamePauseTask->mUnk50 = player;
    }
}

// 0x80371334
void GameTask::StartEvent() {
    mUnk54E4 = 8;
    GameUI::instance_->mUnk263C->Close(1);
    fn_803B6C88(GameUI::instance_->mUnk2640, 1);
    if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
        TownTask::instance_->mMiniMap->FreezeTask();
    }
    if (mUnk5590 != 0) {
        fn_80570A18(mUnk5590, 1);
        fn_80570A68(mUnk5590);
        mUnk5594 = 0;
        mUnk55A4 = 0;
    }
    mUnk5650 = 0;
    mUnk5654 = 0;
    mUnk5658 = 0.0f;
    mUnk565C = 0;
    fn_804A2F98(lbl_8087F580);
    BattleTask::instance_->fn_80371664();
    fn_8054E520(lbl_8087F8A8);
    if (mTutorialPopup != 0) {
        mTutorialPopup->DeleteTask();
        mTutorialPopup = 0;
    }
    SkillEffectManager::instance_->FreezeTask();
    fn_80450B28();
    fn_800F1378(lbl_8087F040);

    atn::RenderConfig::Unk374 param = atn::RenderConfig::GetInstance()->fn_80366DA4();
    param.mUnk00 = 0;
    atn::RenderConfig::GetInstance()->fn_80366DAC(param);
    atn::RenderConfig::Dof render = atn::RenderConfig::instance_->GetDof();
    render.mUnk1C = GetCurrentMap()->mUnk0F0;
    atn::RenderConfig::instance_->SetDof(render);

    if (GameVoice::instance_ != 0) {
        fn_803EB4A8(GameVoice::instance_, 0, 0);
        fn_803EAC3C(GameVoice::instance_, 0);
    }
    if (PlayerManager::instance_ != 0) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player != 0 && player->mCtrlMode == 6 && player->mUnk560 == 13) {
            player->fn_8016DA4C();
            player->fn_8016EB48(0, 0, 0);
            mCamera.SetMode(mCamera.mUnk804);
        }
    }
    lbl_8087F4E8->mField04.mField84 = 0;
    fn_800A5B30(atn::Pad::instance_, 10);
    VISetTimeToDimming(1);
    fn_8037177C();
}

// 0x80371674
void GameTask::EndEvent() {
    mUnk54E4 = 0;
    if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
        TownTask::instance_->mMiniMap->MeltTask();
    }
    if (mUnk5590 != 0) {
        fn_80570A18(mUnk5590, 0);
        fn_80570A44(mUnk5590, 0);
    }
    mUnk5650 = 0;
    mUnk5654 = 0;
    fn_804A2FBC(lbl_8087F580);
    mCamera.SetShake(0, 0.0f, 0.0f);
    mUnk5674 = 0;
    SkillEffectManager::instance_->MeltTask();
    fn_80450B44();
    if (GameVoice::instance_ != 0) {
        fn_803EB4A8(GameVoice::instance_, 0, 0);
    }
    lbl_8087F4E8->mField04.mField84 = 1;
    fn_800A5B30(atn::Pad::instance_, 5);
    VISetTimeToDimming(0);
}

// 0x8037177C
void GameTask::fn_8037177C() {
    mUnk5768 = 0;
    mUnk5770 = 0;
}

// 0x80371790
void GameTask::fn_80371790() {
    const atn::static_vector<Inventory::Unk6020, 8>& levelUps = Inventory::instance_->mUnk601C;
    int count = 0;
    CharaTask* first = 0;
    fn_803786F0(&mUnkD18);

    atn::static_vector<Inventory::Unk6020, 8> members;
    for (unsigned int i = 0; i < levelUps.size(); i++) {
        members.push_back(levelUps[i]);
    }
    if (Inventory::instance_->mUnkDF30.mPlayer != 0) {
        members.push_back(Inventory::instance_->mUnkDF30);
    }
    if (mUnk5590 != 0) {
        fn_80570A18(mUnk5590, 1);
        fn_80570A68(mUnk5590);
        mUnk5594 = 0;
        mUnk55A4 = 0;
    }
    if (Config::instance_->mUnk0D0 != 1) {
        fn_8056B3D8(mUnk558C.get());
    }

    for (unsigned int i = 0; i < members.size(); i++) {
        const Inventory::Unk6020& member = members[i];
        if (member.mUnk8C > 0 || Inventory::instance_->mUnkDF30.mPlayer == member.mPlayer) {
            CharaTask* chara = member.mPlayer;
            if (chara->IsUnkA()) {
                if (first == 0) {
                    first = chara;
                }
                if (Config::instance_->mUnk0D0 == 1) {
                    fn_8037865C(&mUnkD18, chara, chara->mPosition, chara->mRotation, 0);
                } else {
                    int no = mUnk10D8->fn_803C1560(chara->mPosition, chara->fn_80179D44(), 0, 0, 8.0f, 1);
                    atn::Vector3 position = mUnk10D8->fn_8030C190(no)->GetPosition();
                    atn::Vector3 rotation = chara->mRotation;
                    for (int j = 0; j < 4; j++) {
                        atn::Vector3 start = position;
                        start.y += 5.0f;
                        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                        direction.fn_80011410(atn::RotMatrixY(rotation.y));
                        if (fn_801404F8()->fn_8004ED34(0, start, start + direction * 20.0f, 0x80000008, 0, 0) == 0) {
                            break;
                        }
                        rotation.y = atn::NormalizeAngle(rotation.y + (float)M_PI / 2);
                    }

                    bool learned = false;
                    if (chara->mCharaId == 1) {
                        int playerType = db::GetPlayerTypeFromCharaId(chara->mCharaId);
                        for (int j = 1; j <= member.mUnk8C; j++) {
                            const PlayerSkillParam* param =
                                fn_80219160(playerType, chara->mStatus.mUnk28.mUnk78 - j);
                            if (param != 0) {
                                for (int k = 0; k < 128; k++) {
                                    if (param->mLearned[k] == 0 && chara->mStatus.fn_801346C8(k, 0)) {
                                        learned = true;
                                        break;
                                    }
                                }
                            }
                            if (learned) {
                                break;
                            }
                        }
                    }
                    const PlayerSkillParam* param =
                        fn_80219160(db::GetPlayerTypeFromCharaId(chara->mCharaId),
                                        chara->mStatus.mUnk28.mUnk78 - levelUps[i].mUnk8C);
                    int num = 0;
                    if (param != 0) {
                        for (int k = 0; k < 128; k++) {
                            if (param->mLearned[k] == 0 && chara->mStatus.fn_801346C8(k, 0)) {
                                num++;
                            }
                        }
                    }
                    if (Inventory::instance_->mUnkDFC0 > 0) {
                        learned = true;
                        num++;
                    }

                    chara->ChangeArms(0, 1, 0);
                    if (learned) {
                        chara->mModel.SetMotion(0, 375, 1.0f, 0, 1, 0.1f, 1);
                    } else if (chara->mParam->mUnk11C == 2) {
                        chara->mModel.SetMotion(0, 4, 1.0f, 1, 0, 0.1f, 1);
                    } else if (chara->mCharaId == 1) {
                        chara->mModel.SetMotion(0, 5, 1.0f, 1, 0, 0.1f, 1);
                    } else {
                        chara->mModel.SetMotion(0, 3, 1.0f, 1, 0, 0.1f, 1);
                    }
                    chara->mModel.SetUnk34C(1);
                    chara->mModel.SetUnk20(0, 1.0f);
                    chara->mModel.SetMotionSpeed(0, 1.0f);

                    atn::Matrix3x4 matrix = atn::TransMatrix(position);
                    matrix.RotateYXZ(rotation);
                    matrix.fn_80372754(chara->mScale);
                    chara->mModel.fn_80316E38(matrix);
                    fn_80097E80(&chara->mModel, 1);
                    chara->mModel.fn_8000D430(atn::Model::MotionCallback());
                    chara->fn_80148B38(10.0f);
                    chara->mModel.SetMotionFrame(0, 0.0f);
                    fn_8037865C(&mUnkD18, chara, position, rotation, num);
                }
                count++;
            }
        }
    }

    fn_8037C690(&mUnkD18, mBattleCameraFile.GetXsca(), 0);
    if (count <= 0) {
        Inventory::instance_->fn_8044D028();
        return;
    }
    fn_80378610(&mUnkD18, 5, first, atn::Vector3(0.0f, 0.0f, 0.0f));
    fn_803786FC(&mUnkD18, 0);
    fn_803792F0(&mUnkD18);
    mUnk54E4 = 9;
    GameUI::instance_->mUnk263C->Close(1);
    fn_803B6C88(GameUI::instance_->mUnk2640, 1);
    fn_804A2F98(lbl_8087F580);
    BattleTask::instance_->fn_80371664();
    fn_8054E520(lbl_8087F8A8);
    atn::RenderConfig::Unk374 param = atn::RenderConfig::instance_->fn_80366DA4();
    param.mUnk00 = 0;
    atn::RenderConfig::instance_->fn_80366DAC(param);
    if (Config::instance_->mUnk0D0 == 1) {
        PlayerManager::instance_->SetTaskPause(1);
    } else {
        PlayerManager::instance_->FreezeTask();
    }
    FriendManager::instance_->SetTaskPause(1);
    EnemyManager::instance_->FreezeTask();
    mUnk10D8->SetTaskPause(1);
}

// 0x803727DC
void GameTask::fn_803727DC() {
    mUnk54E4 = 0;
    if (mUnk5590 != 0) {
        fn_80570A18(mUnk5590, 0);
        fn_80570A44(mUnk5590, 0);
    }
    if (Config::instance_->mUnk0D0 != 1) {
        fn_8056BD38(mUnk558C.get());
    }
    atn::RenderConfig::Unk240 param = atn::RenderConfig::instance_->mUnk240;
    param.mUnk00 = 0;
    atn::RenderConfig::instance_->mUnk240 = param;
    if (Config::instance_->mUnk0D0 == 1) {
        PlayerManager::instance_->SetTaskPause(0);
    } else {
        PlayerManager::instance_->MeltTask();
    }
    FriendManager::instance_->SetTaskPause(0);
    EnemyManager::instance_->MeltTask();
    mUnk10D8->SetTaskPause(0);
    fn_804A2FBC(lbl_8087F580);
    Inventory::instance_->fn_8044D028();
    if (Inventory::instance_->mUnkDF30.mPlayer != 0) {
        Inventory::instance_->mUnkDF30.mPlayer = 0;
        Inventory::instance_->mUnkDFC0 = 0;
    }
    if (GameUI::instance_->mUnkD8C == 1 && mGlobalFlag[207] != 0) {
        fn_8037F744(&mCamera);
        if (!mUnk56F4.empty()) {
            fn_80376324(mUnk56F4.front());
            mUnk56F4.pop_front();
        }
        fn_803E4478(GameUI::instance_);
    }
}

// 0x803729B4
void GameTask::fn_803729B4(CharaTask* chara) {
    if (chara == 0) {
        return;
    }
    BattleTask::GetInstance()->fn_801011B8();
    fn_8059C330(SkillEffectManager::GetInstance(), 0);
    atn::EffectManager::GetInstance()->SetTaskPause(1);
    atn::EffectManager::GetInstance()->fn_80373084(1);
    fn_8023A60C(atn::EffectManager::GetInstance(), 0);
    fn_8023A60C(atn::EffectManager::GetInstance(), 2);
    fn_8023A60C(atn::EffectManager::GetInstance(), 3);
    fn_8023A60C(atn::EffectManager::GetInstance(), 5);

    const gs::WarpPoint* point = mUnk10D8->FindPoint(99991);
    atn::Vector3 position(point != 0 ? point->mPosition : chara->GetPosition());
    atn::Vector3 rotation;
    if (point != 0) {
        rotation.Set(0.0f, point->mRotationY, 0.0f);
    } else {
        rotation = chara->GetDirection();
        for (int i = 0; i < 4; i++) {
            atn::Vector3 start(position);
            start.y += 5.0f;
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            direction.fn_80011410(atn::RotMatrixY(rotation.y));
            atn::Vector3 end = start + direction * 20.0f;
            if (fn_801404F8()->fn_8004ED34(0, start, end, 0x80000008, 0, 0) == 0) {
                break;
            }
            rotation.y = atn::NormalizeAngle((float)M_PI / 2 + rotation.y);
        }
    }

    std::vector<CharaTask*> charas;
    atn::static_vector<MP::PlayerInfo, 8>& players = MP::Manager2::Instance()->fn_8037308C().mUnk08;
    for (unsigned int i = 0; i < players.size(); i++) {
        if (players[i].mChara != 0) {
            charas.push_back(players[i].mChara);
        }
    }

    fn_803786F0(&mUnkD18);
    for (unsigned int i = 0; i < charas.size(); i++) {
        CharaTask* member = charas[i];
        member->GetStatus()->ResetHpMp();
        member->fn_80178A6C();
        if (member->GetUnk12A4_80()) {
            member->fn_801539E0();
        }
        if (member->GetUnk12A7_40()) {
            member->fn_80155DAC(0);
        }
        if (member->GetCtrlMode() == 6 && member->fn_80318F90() != 0) {
            member->fn_80318F90()->VFunc21();
        }
        member->fn_80373094().fn_80129A48(1.0f);
        member->fn_80373094().fn_80129A6C();
        member->fn_801750FC();
        member->ChangeArms(0, 0, 0);
        if (i == 0) {
            member->GetModel()->SetMotion(0, 375, 1.0f, 0, 1, 0.1f, 1);
        } else {
            int motionNo = member->GetUnk484(0);
            member->GetModel()->SetMotion(0, motionNo, 1.0f, 0, 1, 0.1f, 1);
        }
        member->GetModel()->SetUnk34C(1);
        member->GetModel()->SetUnk20(0, 1.0f);
        member->GetModel()->SetMotionSpeed(0, 1.0f);

        atn::Vector3 offset;
        if (i == 0) {
            offset.Set(0.0f, 0.0f, 0.0f);
        } else if (i % 2 == 1) {
            offset.Set(10.0f + 8.0f * ((i - 1) / 2), 0.0f, i > 2 ? -14.0f : -8.0f);
        } else if (i % 2 == 0) {
            offset.Set(-10.0f - 8.0f * ((i - 1) / 2), 0.0f, i > 2 ? -14.0f : -8.0f);
        }
        atn::Vector3 memberPosition = position + offset.fn_8010F6FC(atn::EulerMatrix(rotation));
        atn::Matrix3x4 matrix = atn::TransMatrix(memberPosition);
        matrix.RotateYXZ(rotation);
        matrix.fn_80372754(member->fn_803727D4());
        member->GetModel()->fn_80316E38(matrix);
        fn_80097E80(member->GetModel(), 1);
        member->GetModel()->fn_8000D430(atn::Model::MotionCallback());
        member->fn_80148B38(10.0f);
        member->GetModel()->SetMotionFrame(0, 0.0f);
        member->FreezeTask();
        member->SetPosition(memberPosition);
        member->SetRotation(rotation);
        fn_8037865C(&mUnkD18, member, position, rotation, 0);
    }

    fn_8037C690(&mUnkD18, mBattleCameraFile.GetXsca(), 0);
    fn_80378610(&mUnkD18, 6, chara, atn::Vector3(0.0f, 0.0f, 0.0f));
    fn_803786FC(&mUnkD18, 0);
    fn_803792F0(&mUnkD18);
    mUnk54E4 = 10;
    GameUI::GetInstance()->fn_8036E428()->Close(1);
    fn_803B6C88(GameUI::GetInstance()->fn_8036EE04(), 1);
    BattleTask::GetInstance()->fn_80371664();
    fn_8054E520(fn_8036635C());
    atn::RenderConfig::GetInstance()->fn_80366DF8(0);
    atn::RenderConfig::ColorMatrix color = atn::RenderConfig::GetInstance()->GetColorMatrix();
    color.mEnabled = 0;
    atn::RenderConfig::GetInstance()->SetColorMatrix(color);
    atn::RenderConfig::GetInstance()->fn_80366E00(1.0f);
    atn::RenderConfig::Unk374 param = atn::RenderConfig::GetInstance()->fn_80366DA4();
    param.mUnk00 = 0;
    atn::RenderConfig::GetInstance()->fn_80366DAC(param);
    fn_804DA3F8(MP::Manager2::Instance());
}

// 0x80373118
void GameTask::fn_80373118() {
    mFadeCapture->mStart++;
    mFadeColor->mStart++;
    mUnk5760++;
}

// 0x80373148
MapTask* GameTask::GetCurrentMap() {
    return mUnk10D8 != 0 ? mUnk10D8->GetMap() : 0;
}

// 0x80373164
void GameTask::fn_80373164(CharaTask* chara, const atn::Vector3& position, int arg2) {
    if (mUnk56D4 != 0 && mUnk56D4 == chara) {
        if (arg2 != 0) {
            mUnkD18.mUnk358 = (int)mUnkD18.mUnk3B0 - 30;
        }
    } else if (mUnk5594 != 0 && mUnkD18.mUnk004 == 0 && mUnkD18.mUnk210 == chara) {
        mUnkD18.mUnk2FC = position;
        mUnk5614 = mUnk5598;
    }
}

// Inlined in 0x803737C0 and 0x803743AC; the name is descriptive.
static void EndBattleView(GameUI* ui) {
    for (int i = 0; i < 6; i++) {
        ui->mUnkB08[i]->FreezeTask();
        ui->mUnkB08[i]->SetTimer(0.0f);
    }
    ui->mUnkB08[5]->mData.mVars.SetVariableFloat("iconOn", 1.0f);
    for (int i = 6; i < 12; i++) {
        ui->mUnkB08[i]->FreezeTask();
        ui->mUnkB08[i]->SetTimer(0.0f);
    }
}

// 0x803731E8
void GameTask::fn_803731E8() {
    mUnk54E4 = 7;
    mUnk5598 = 88;
    mUnk55A4 = 15;
    mUnk559C = 90;
    fn_8056F5B8(mUnk5590, 0);
    if (mUnk5594 == 0) {
        fn_80378610(&mUnkD18, 1, PlayerManager::instance_->GetHead(), atn::Vector3(0.0f, 0.0f, 0.0f));
    }
    mUnkD18.mUnk394 = 1;
    fn_803786FC(&mUnkD18, mUnkD18.mUnk210 == PlayerManager::instance_->GetHead() ? 0 : 30);

    BattleTask::instance_->FreezeTask();
    PlayerManager::instance_->FreezeTask();
    EnemyManager::instance_->FreezeTask();
    NpcManager::instance_->FreezeTask();
    FriendManager::instance_->FreezeTask();
    lbl_8087EE68->FreezeTask();
    mUnk10D8->SetTaskPause(1);
    fn_803EE514(GimmickManager::instance_);
    BattleTask::instance_->fn_8010129C();
    GameTimer::instance_->FreezeTask();
    GameUI* ui = GameUI::instance_;
    ui->mUnkB08[0]->FreezeTask();
    ui->mUnkB08[1]->FreezeTask();
    ui->mUnkB08[2]->FreezeTask();
    ui->mUnkB08[3]->FreezeTask();
    ui->mUnkB08[4]->MeltTask();
    ui->mUnkB08[4]->SetTimer(0.0f);
    ui->mUnkB08[6]->MeltTask();
    ui->mUnkB08[6]->SetTimer(0.0f);
    ui->mUnkB08[5]->FreezeTask();
    for (int i = 7; i < 12; i++) {
        ui->mUnkB08[i]->FreezeTask();
        ui->mUnkB08[i]->SetTimer(0.0f);
    }
    atn::EffectManager::instance_->SetTaskPause(1);
    atn::EffectManager::instance_->fn_80373084(1);
    fn_8023A60C(atn::EffectManager::instance_, 0);
    fn_8023A60C(atn::EffectManager::instance_, 2);
    fn_8023A60C(atn::EffectManager::instance_, 3);
    fn_8023A60C(atn::EffectManager::instance_, 5);
    fn_80570258(mUnk5590, -mUnk5598);
    fn_8056D8CC(mUnk5590, mUnk559C - mUnk5598, 1, 0);
    fn_803792F0(&mUnkD18);

    fn_800CFA28(atn::SoundManager::instance_, 1, 1, 2, 10);
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D49C(GameBgm::instance_->GetVolume() * 0.2f, 10);
    }
    mUnk55A8 = atn::SE::Play(s_soundNames[1], 1.0f, 0, -1);
    if (ArenaTask::instance_ != 0) {
        fn_80043D58(ArenaTask::instance_, 2);
    }

    atn::RenderConfig::instance_->fn_80366DF8(1);
    atn::RenderConfig::ColorMatrix color = atn::RenderConfig::instance_->mColorMatrix;
    mUnk55C4 = color;
    color.mEnabled = 1;
    color.mUnk48 = 1;
    color.mUnk4C = 1.0f;
    atn::RenderConfig::instance_->SetColorMatrix(color);
    mUnk55C0 = atn::RenderConfig::instance_->GetFrameStep();
    atn::RenderConfig::instance_->fn_80366E00(1.0f);
    mUnk55A0 = 20;
    GameCamera::Param param = mCamera.mBirdViewParam;
    param.mLength *= 0.5f;
    param.mAngleOfView *= 0.8f;
    param.mPitch *= 0.6f;
    mCamera.mUnk4B4.Start(param, 1.0f, 1.0f / 30.0f);
}

// 0x803737C0
void GameTask::fn_803737C0() {
    mUnk54E4 = 0;
    mUnk5598 = 60;
    mUnk5594 = 0;
    mUnk55B0 = 0;
    mUnk55B4 = 0;
    fn_80378CCC(&mUnkD18);

    BattleTask::instance_->MeltTask();
    PlayerManager::instance_->MeltTask();
    EnemyManager::instance_->MeltTask();
    NpcManager::instance_->MeltTask();
    FriendManager::instance_->MeltTask();
    lbl_8087EE68->MeltTask();
    mUnk10D8->SetTaskPause(0);
    fn_803EE560(GimmickManager::instance_);
    GameTimer::instance_->MeltTask();
    EndBattleView(GameUI::instance_);
    fn_803E4950(GameUI::instance_);
    atn::EffectManager::instance_->SetTaskPause(0);
    fn_800CFA28(atn::SoundManager::instance_, 1, 0, 2, 30);
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D49C(GameBgm::instance_->mUnkE0, 30);
    }
    fn_80570A18(mUnk5590, 0);
    fn_8059D26C(SkillEffectManager::instance_, 1);
    if (Config::instance_->mUnk090 != 0) {
        BattleTask::instance_->fn_8010AB34();
    }
    atn::RenderConfig::instance_->SetColorMatrix(mUnk55C4);
    atn::RenderConfig::instance_->fn_80366E00(mUnk55C0);
}

// 0x80373AE8
void GameTask::fn_80373AE8() {
    if (mUnk5598 > 0) {
        if (mUnk559C > 0) {
            if (mUnk55A0 > 0) {
                mUnk55A0--;
                mCamera.mUnk4B4.mRate = 1.0f;
                mUnkD18.mUnk3A0 = 1.0f;
                if (mUnk55A0 <= 0) {
                    atn::SE::Play(s_soundNames[2], 1.0f, 0, -1);
                    mUnk55A8.SetVolume(0.1f, 5);
                }
                mUnkD18.mUnk350 = mUnkD18.mUnk354;
            } else {
                fn_8056D8CC(mUnk5590, mUnk559C - mUnk5598, 1, 0);
                for (int i = 0; i < 3; i++) {
                    fn_8023A614(atn::EffectManager::instance_, 1);
                }
                mUnk559C -= 3;
                if (mUnk559C <= 0) {
                    atn::RenderConfig::instance_->fn_80366DF8(0);
                    mUnk55A0 = 24;
                    mUnk55A8.SetVolume(1.0f, 30);
                }
                float rate = mUnk559C / 90.0f;
                mUnkD18.mUnk350 = mUnkD18.mUnk354;
                mUnkD18.mUnk3A0 = rate;
                mCamera.mUnk4B4.mRate = rate * rate;
            }
            fn_803792F0(&mUnkD18);
        } else if (mUnk55A0 > 0) {
            mUnk55A0--;
            atn::RenderConfig::ColorMatrix color = atn::RenderConfig::instance_->GetColorMatrix();
            float rate = 1.0f / 8.0f;
            if (mUnk55A0 > 16) {
                color.mUnk4C = rate * (24 - mUnk55A0) + 1.0f;
            } else if (mUnk55A0 > 8) {
                color.mUnk4C = rate * (mUnk55A0 - 8) + 1.0f;
            } else {
                color.mUnk4C = mUnk55A0 * rate;
            }
            atn::RenderConfig::instance_->SetColorMatrix(color);
            fn_803792F0(&mUnkD18);
        } else {
            if (mUnkD18.mUnk350 <= 0) {
                atn::EffectManager::instance_->SetTaskPause(0);
                mUnk5598--;
                fn_8056D8CC(mUnk5590, mUnk559C - mUnk5598, 1, 1);
                if (mUnk5614 == mUnk5598 && mUnk55B4 != 0) {
                    const char* name = fn_800EFE3C(mUnk55B4->mUnkB0);
                    if (name != 0) {
                        atn::SE::Play(name, 1.0f, 0, -1);
                    }
                }
                if (mUnk5598 == 0) {
                    mFadeCapture->mTime = 0;
                    mFadeCapture->mStart = 0;
                    mFadeCapture->mHold = 0;
                    mFadeCapture->mColorStart = 0xFFFFFFFF;
                    mFadeCapture->mColorEnd = 0x00FFFFFF;
                    mUnk563C = 14;
                    mUnk55AC = 0;
                    mUnk55A8.Stop(30, 0);
                    if (mUnk55B4 != 0 && fn_8021A984(mUnk55B4)) {
                        mCamera.mUnk8D4 = 1;
                    }
                }
            }
            fn_803792F0(&mUnkD18);
        }
    } else {
        if (mUnk55AC == 0) {
            mUnk55AC = 1;
            mFadeCapture->mActive = 1;
            fn_805704B0(mUnk5590);
            fn_802328DC(60);
            fn_8059D17C(SkillEffectManager::instance_);
            fn_802328DC(0);
            if (ArenaTask::instance_ != 0) {
                fn_80043D58(ArenaTask::instance_, 3);
            }
            atn::EffectManager::instance_->fn_80373084(0);
            atn::EffectManager::instance_->SetTaskPause(1);
        } else {
            fn_8023A614(atn::EffectManager::instance_, 5);
        }
        fn_803792F0(&mUnkD18);
    }
}

// 0x80373F78
void GameTask::fn_80373F78() {
    if (mUnk5590 != 0 && fn_80570A50(mUnk5590)) {
        fn_803731E8();
    }
}

// 0x80373FC4
void GameTask::fn_80373FC4() {
    mUnk54E4 = 14;
    mUnk55B8 = 2;
    mUnkD18.mUnk394 = 1;
    fn_80378CAC(&mUnkD18);

    BattleTask::instance_->SetTaskPause(1);
    lbl_8087F8A8->FreezeTask();
    PlayerManager::instance_->SetTaskPause(1);
    EnemyManager::instance_->SetTaskPause(1);
    NpcManager::instance_->SetTaskPause(1);
    lbl_8087EE68->FreezeTask();
    mUnk10D8->SetTaskPause(1);
    GimmickManager::instance_->SetTaskPause(1);
    fn_80450B28();
    GameTimer::instance_->FreezeTask();
    GameUI* ui = GameUI::instance_;
    ui->mUnkB08[0]->FreezeTask();
    ui->mUnkB08[1]->FreezeTask();
    ui->mUnkB08[2]->FreezeTask();
    ui->mUnkB08[3]->FreezeTask();
    for (int i = 7; i < 12; i++) {
        ui->mUnkB08[i]->FreezeTask();
        ui->mUnkB08[i]->SetTimer(0.0f);
    }
    atn::EffectManager::instance_->SetTaskPause(1);
    fn_8023A60C(atn::EffectManager::instance_, 5);
    fn_804A2F98(lbl_8087F580);
    fn_800CFA28(atn::SoundManager::instance_, 1, 1, 2, 10);
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D49C(GameBgm::instance_->GetVolume() * 0.5f, 10);
    }

    atn::RenderConfig::instance_->fn_80366DF8(1);
    atn::RenderConfig::ColorMatrix color = atn::RenderConfig::GetInstance()->GetColorMatrix();
    mUnk55C4 = color;
    mUnk55C0 = atn::RenderConfig::instance_->GetFrameStep();
    atn::RenderConfig::instance_->fn_80366E00(1.0f);

    atn::Vector3 position = PlayerManager::instance_->GetHead()->mPosition;
    atn::Vector3 rotation = PlayerManager::instance_->GetHead()->mRotation;
    mCamera.mUnk8E4 = 1;
    mCamera.SetMode(6);
    mCamera.fn_803903E0(position, -rotation.y, 1);

    fn_802328DC(60);
    fn_8059D17C(SkillEffectManager::instance_);
    fn_802328DC(0);
    atn::EffectManager::instance_->fn_80373084(0);
    atn::EffectManager::instance_->SetTaskPause(1);
    if (mUnkD18.mUnk394 != 0) {
        fn_805AA4E8(lbl_8087F9F8);
    }
    atn::SE::Play("SE_UICOM_022", 1.0f, 0, -1);
    GameUI::instance_->mUnk263C->FreezeTask();
    GameUI::instance_->mUnk2640->FreezeTask();
    fn_800CFBA0(atn::SoundManager::instance_, 8, 1, 2, 15);
}

// 0x803743AC
void GameTask::fn_803743AC() {
    mUnk54E4 = 0;
    fn_80378CCC(&mUnkD18);
    mUnk55B8 = 0;
    mUnk55BC = 0;

    BattleTask::instance_->SetTaskPause(0);
    lbl_8087F8A8->MeltTask();
    PlayerManager::instance_->SetTaskPause(0);
    EnemyManager::instance_->SetTaskPause(0);
    NpcManager::instance_->SetTaskPause(0);
    lbl_8087EE68->MeltTask();
    mUnk10D8->SetTaskPause(0);
    GimmickManager::instance_->SetTaskPause(0);
    fn_80450B44();
    GameTimer::instance_->MeltTask();
    EndBattleView(GameUI::instance_);
    fn_803E4950(GameUI::instance_);
    atn::EffectManager::instance_->SetTaskPause(0);
    fn_800CFA28(atn::SoundManager::instance_, 1, 0, 2, 30);
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D49C(GameBgm::instance_->mUnkE0, 30);
    }
    fn_8059D26C(SkillEffectManager::instance_, 1);
    fn_804A2FBC(lbl_8087F580);
    BattleTask::instance_->fn_801058F8();

    atn::RenderConfig::instance_->fn_80366DF8(0);
    atn::RenderConfig::instance_->SetColorMatrix(mUnk55C4);
    atn::RenderConfig::instance_->fn_80366E00(mUnk55C0);
    GameUI::instance_->mUnk263C->MeltTask();
    GameUI::instance_->mUnk2640->MeltTask();
    fn_800CFBA0(atn::SoundManager::instance_, 8, 0, 2, 15);
    Config::instance_->mUnk48C.fn_80124BE4();
    Config::instance_->mUnk48C.mUnk14[7] = 1;
}

// 0x80374710
void GameTask::fn_80374710(int pointId) {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    mCamera.SetMode(6);
    atn::Vector3 position = player->mPosition;
    float angle = -player->mRotation.y;
    if (pointId > 0) {
        const gs::WarpPoint* point = mUnk10D8 != 0 ? mUnk10D8->FindPoint(pointId) : 0;
        if (point != 0) {
            position = point->mPosition;
            angle = -point->mRotationY;
        }
        mCamera.mUnk8E4 = 0;
    } else {
        mCamera.mUnk8E4 = 1;
    }
    mCamera.fn_803903E0(position, angle, 1);
    mCamera.mUnk8E8 = 0;
    if (GetCurrentMap() != 0 && GetCurrentMap()->mType == 2 && GetCurrentMap()->mId == 11 &&
        GetCurrentMap()->mSubId == 2 && pointId == 6003) {
        mCamera.mUnk8E8 = 1;
    }
    player->mUnk54C |= 0x10;
    BattleTask::instance_->mUnk367B0 = mUnk561C;
    if (lbl_8087F480 != 0) {
        fn_803CDAE4(lbl_8087F480);
    }
}


// 0x803748E0
void GameTask::fn_803748E0(int arg1) {
    mCamera.SetMode(mCamera.mUnk804);
    mCamera.mUnk8E8 = 0;
    PlayerManager::instance_->GetHead()->mUnk54C &= ~0x10;
    BattleTask::instance_->mUnk367B0 = mUnk5618;
    if (arg1 != 0 && lbl_8087F480 != 0) {
        fn_803CDB64(lbl_8087F480);
    }
}
// 0x80374964
void GameTask::fn_80374964(int state) {
    if ((mUnk5638 == 0 && state == 0) || (mUnk5638 != 0 && state != 0)) {
        return;
    }
    mUnk5638 = state;
    if (state == 0) {
        bool enable = fn_803761BC();
        if (enable) {
            mGlobalFlag[4] = 0;
        }
        fn_80375194(0, 0, 60.0f);
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_8010ABF4();
        }
        if (lbl_8087F480 != 0) {
            fn_803CDB68(lbl_8087F480);
        }
        if (lbl_8087F9F8 != 0) {
            fn_805ADC04(lbl_8087F9F8);
        }
        return;
    }

    if (Config::instance_->mPlayer.mAddExpImmediately == 0) {
        Inventory::instance_->fn_80449ABC(0, -1);
    }
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010AC60();
    }
    if (mUnk5638 == 1 || mUnk5638 == 3) {
        fn_800F0D14(lbl_8087F040, 0);
        if (lbl_8087F480 != 0) {
            fn_803CDC48(lbl_8087F480);
        }
    }
    if (lbl_8087F9F8 != 0) {
        fn_805ADC14(lbl_8087F9F8);
    }
    if (mUnk5638 != 2) {
        fn_80374D64();
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        player->fn_8016DA4C();
        if (player->mCtrlMode == 6 && player->mControl.get() != 0) {
            player->mControl->VFunc21();
        }
    }
    if (mUnk5638 == 3) {
        fn_80371790();
    } else {
        Inventory::instance_->fn_8044D028();
    }
    if (fn_80376150() && mGlobalFlag[5] == 0) {
        mGlobalFlag[4] = 1;
    }

    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (Config::instance_->mAttractHate.mBattleEndReset != 0) {
            player->fn_80164DCC(1);
        }
        if (player->IsUnkI()) {
            const db::Skill* skill = db::GetSkill(10001);
            DamageResult result;
            fn_8003EA3C(&result, skill, player, player, 0, lbl_807C6B90, 0, 0);
        }
        player->mStatus.fn_80133B30(0);
        player->mStatus.ResetHpMp();
        player->mStatus.mUnk224 = player->mStatus.mUnkE8.mUnk98;
        player->mStatus.mUnk2F4 = 0.0f;
        player->ClearConditionEffect();
        player->fn_80178A6C();
        if (player->mActionMode == 3 || player->mActionMode == 4) {
            player->fn_8016EB48(0, 0, 0);
        }
        if (player->mCtrlMode == 6 && player->mUnk560 == 15) {
            static_cast<chr::ControlWallUp*>(player->mControl.get())->SetUnk4E(true);
        }
        player->fn_801750FC();
        if (player->mCtrlMode == 6 && player->mUnk560 == 33) {
            player->SetControlMode(player->mPrevCtrlMode);
        }
    }
    fn_8059C330(SkillEffectManager::instance_, 0);
    fn_80016FB4(lbl_8087EE68);
    fn_801E97DC(lbl_8087F120);
    fn_803E0D84(GameUI::instance_);
}

// 0x80374D64
void GameTask::fn_80374D64() {
    if (Config::instance_->mUnk194 != 0) {
        return;
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        const PlayerSkillParam* param = fn_80219074(player);
        if (param == 0) {
            continue;
        }
        int playerType = db::GetPlayerTypeFromCharaId(player->mCharaId);
        for (int i = 0; i < 128; i++) {
            if (param->mLearned[i] == 0 || !player->mStatus.fn_801346C8(i, 0)) {
                continue;
            }
            switch (i) {
                case 9:
                    fn_803750E4(163);
                    break;
                case 15:
                    fn_803750E4(164);
                    break;
                case 2:
                    fn_803750E4(190);
                    break;
                case 16:
                    fn_803750E4(225);
                    break;
                case 14:
                    fn_803750E4(157);
                    break;
                case 7:
                    fn_803750E4(221);
                    break;
                case 46:
                    fn_803750E4(222);
                    break;
                case 34:
                    fn_803750E4(226);
                    break;
                case 19:
                    fn_803750E4(300);
                    break;
                case 26:
                    if (playerType == 5) {
                        fn_803750E4(301);
                        break;
                    }
                default:
                    if (i == 57) {
                        fn_803750E4(302);
                    } else if (i == 23) {
                        fn_803750E4(303);
                    } else if (i == 50) {
                        fn_803750E4(304);
                    } else if (i == 26 && playerType == 1) {
                        fn_803750E4(305);
                    } else if (i == 62 || i == 63) {
                        fn_803750E4(334);
                    }
                    break;
            }
        }
        if (param->mSkills[5] > 0) {
            if (player->mType == 0) {
                fn_803750E4(167);
            } else {
                fn_803750E4(227);
            }
        }
    }
}


// 0x803750E4
void GameTask::fn_803750E4(int index) {
    if (GetGlobalFlag(index) == 0) {
        SetGlobalFlag(index, 1, 0);
    }
}

// 0x80375184
bool GameTask::fn_80375184() const {
    return mUnk5638 == 0;
}

// 0x80375194
void GameTask::fn_80375194(int id, int no, float length) {
    mUnk5644 = id;
    mUnk5640 = no;
    PlayerTask* leader = PlayerManager::instance_->GetHead();
    for (PlayerTask* player = leader; player != 0; player = player->GetNext()) {
        if (!player->IsFreezeTask() && !player->IsUnkJ() && player->mUnkC54 != 0) {
            player->fn_801546F4(mUnk5640, leader->GetPosition(), length);
        }
    }
}

// 0x80375254
const AiNumbers* GameTask::fn_80375254() const {
    const AiNumbers* result = fn_8021CF08(mUnk5644, mUnk5640);
    if (result == 0) {
        result = fn_8021CF08(0, mUnk5640);
    }
    return result;
}

// 0x8037529C
void GameTask::StartFadeCapture(unsigned int colorStart, unsigned int colorEnd, int start, int hold, int duration) {
    mFadeCapture->mTime = 0;
    mFadeCapture->mColorStart = colorStart;
    mFadeCapture->mColorEnd = colorEnd;
    mFadeCapture->mStart = start;
    mFadeCapture->mHold = hold;
    mFadeCapture->mDuration = duration;
    mFadeCapture->mStep = 1;
    mFadeCapture->mDepth = -100.0f;
    mFadeCapture->mActive = 1;
}
// 0x803752F4
bool GameTask::fn_803752F4(const char* name) {
    if (name == 0 || strlen(name) < 5) {
        return true;
    }
    if (strncmp(name, "dg", 2) == 0) {
        int mapNo = atoi(name + 2);
        const DungeonFlag* flag = FindDungeonFlag(name);
        if (flag == 0) {
            const ChapterTable* chapter = db::GetChapterTable(2, mapNo);
            if (chapter != 0 && chapter->mNext != 0) {
                return mSceneNo >= chapter->mNext->mChapter;
            }
        } else {
            return GetGlobalFlag(flag->mFlag) >= flag->mValue;
        }
    }
    return true;
}

// 0x803754C4
bool GameTask::fn_803754C4() const {
    if (mCampTask != 0 && !mCampTask->IsFreezeTask()) {
        return true;
    }
    return false;
}

// 0x803754F0
bool GameTask::fn_803754F0() {
    if (mUnk5694 != 0 && GetCurrentMap() != 0) {
        int mapType = GetCurrentMap()->mType;
        int mapNo = GetCurrentMap()->mId;
        int subNo = GetCurrentMap()->mSubId;
        if (fn_8037587C(mapType, mapNo, subNo)) {
            if (mapType == 2 && mapNo == 9) {
                return false;
            }
            return true;
        }
    }
    return false;
}

// Inlined; the name is descriptive. The dungeon is finished and can be entered again.
inline bool GameTask::IsFinishedDungeon(int mapType, int mapNo, int subNo) {
    bool result = false;
    const MapIdTable* table = db::GetMapIdTableFromId(mapType, mapNo, subNo);
    if (table != 0 && table->mMapType == 2 && IsOpenDungeon(table->mFileName)) {
        const DungeonFlag* flag = FindDungeonFlag(table->mFileName);
        if (flag == 0) {
            const ChapterTable* chapter = db::GetChapterTable(2, table->mMapNo);
            if (chapter != 0 && chapter->mNext != 0) {
                result = mSceneNo >= chapter->mNext->mChapter;
            }
        } else {
            result = GetGlobalFlag(flag->mFlag) >= flag->mValue;
        }
    }
    return result;
}

// 0x8037587C
bool GameTask::fn_8037587C(int mapType, int mapNo, int subNo) {
    bool result = false;
    const MapIdTable* table = db::GetMapIdTableFromId(mapType, mapNo, subNo);
    if (table != 0 && table->mMapType == 2) {
        result = IsFinishedDungeon(mapType, mapNo, subNo);
        if (result) {
            result = !IsClosedDungeon(table->mFileName);
        }
    }
    return result;
}

// 0x80375B78
int GameTask::fn_80375B78(bool arg1) {
    int level = 0;
    const MapIdTable* table = db::GetMapIdTableFromId(mOption.mMapType, mOption.mMapId, mOption.mMapSubId);
    if (table != 0 && table->mMapType == 2) {
        int flag = FindDungeonLevelFlag(table->mFileName);
        if (flag > 0) {
            level = GetGlobalFlag(flag);
        } else if (mGlobalFlag[281] > 0) {
            level = mGlobalFlag[281];
        } else if (arg1) {
            level = table->mUnkBC;
        }
        if (Config::instance_->mGameOver.mEasyModeType == 1 && arg1) {
            level -= mGlobalFlag[282];
        }
    }
    return level;
}

// 0x80375D0C
int GameTask::fn_80375D0C() {
    int level = 0;
    const ChapterTable* chapter = instance_->mChapter;
    if (fn_803754F0()) {
        chapter = db::GetChapterTableByChapter(instance_->mSceneNo);
    }
    if (chapter != 0) {
        const Config::DifficultyInfo& difficulty = Config::instance_->mDifficulty[Config::instance_->mCurrentLevel];
        level = (int)(chapter->mUnk54 * difficulty.mLevelMul + 0.2f);
        level += difficulty.mLevelAdd;
    }
    const MapIdTable* table = db::GetMapIdTableFromId(mOption.mMapType, mOption.mMapId, mOption.mMapSubId);
    if (table != 0 && table->mMapType == 2) {
        level += table->mUnkBC;
    }
    return level;
}


// 0x80376150
bool GameTask::fn_80376150() const {
    if (mUnk10D8 == 0 || mUnk10D8->GetMap() == 0) {
        return false;
    }
    return mGlobalFlag[4] == 0 && mUnk10D8->GetMap()->mType != 1;
}

// 0x80376194
void GameTask::fn_80376194(int value) {
    mGlobalFlag[4] = !value;
}

// 0x803761A4
int GameTask::fn_803761A4() const {
    return 1;
}

// 0x803761AC
bool GameTask::fn_803761AC() const {
    return GetGlobalFlag(6) == 0;
}

// 0x803761BC
bool GameTask::fn_803761BC() const {
    return GetGlobalFlag(5) == 0;
}

// 0x803761CC
bool GameTask::fn_803761CC() const {
    return GetGlobalFlag(11) == 0;
}

// 0x803761DC
int GameTask::fn_803761DC() const {
    return GetGlobalFlag(2);
}

// 0x803761E4
void GameTask::fn_803761E4(int value) {
    mGlobalFlag[13] = value;
}

// 0x803761EC
int GameTask::fn_803761EC() const {
    return GetGlobalFlag(14);
}

// 0x803761F4
void GameTask::fn_803761F4(int value) {
    mGlobalFlag[14] = value;
}

// 0x803761FC
bool GameTask::fn_803761FC() const {
    return GetGlobalFlag(32) != 0;
}

// 0x80376210
bool GameTask::fn_80376210() const {
    return GetGlobalFlag(38) != 0;
}

// 0x80376224
bool GameTask::fn_80376224() const {
    return GetGlobalFlag(39) != 0;
}

// 0x80376238
bool GameTask::fn_80376238() const {
    return GetGlobalFlag(44) != 0;
}

// 0x8037624C
void GameTask::fn_8037624C(int value) {
    mGlobalFlag[44] = value;
}

// 0x80376254
void GameTask::fn_80376254(int arg1, int arg2) {
    mUnk569C = arg1;
    mUnk56A4 = arg2;
    if (arg1 <= 0) {
        atn::RenderConfig::Unk240 param = atn::RenderConfig::instance_->GetUnk240();
        mUnk56A8 = param;
        param.mUnk00 = 1;
        atn::RenderConfig::instance_->SetUnk240(param);
        mUnk56CC = atn::RenderConfig::instance_->GetFrameStep();
        atn::RenderConfig::instance_->fn_80366E00(0.2f);
    }
}

// 0x80376324
void GameTask::fn_80376324(int no) {
    const TutorialParam* param = fn_8021F09C(no);
    if (param == 0) {
        return;
    }
    if (param->mUnk04 != 0) {
        if (mTutorialPopup != 0 || mTutorialTask != 0) {
            if (!mTutorialPopupQueue.full()) {
                mTutorialPopupQueue.push_back(no);
            }
        } else {
            mTutorialPopup = fn_805BC6CC(this, no, PlayerManager::instance_->GetHead());
            if (no == 142 && GetGlobalFlag(no) > 1) {
                mTutorialPopup->mUnkAC = 3.0f;
            }
            if (fn_80481668(Event::Manager::s_Instance) != 0) {
                mTutorialPopup->SetTaskPause(1);
            }
        }
    } else {
        if (mTutorialPopup != 0) {
            mTutorialPopup->DeleteTask();
            mTutorialPopup = 0;
            mTutorialPopupQueue.clear();
        }
        if (mUnk5590 != 0) {
            fn_80570A18(mUnk5590, 1);
        }
        fn_8056B3D8(mUnk558C.get());
        PlayerManager::instance_->SetTaskPause(1);
        FriendManager::instance_->SetTaskPause(1);
        EnemyManager::instance_->SetTaskPause(1);
        mUnk10D8->SetTaskPause(1);
        atn::EffectManager::instance_->SetTaskPause(1);
        GameUI::instance_->mUnk263C->FreezeTask();
        GameUI::instance_->mUnk2640->FreezeTask();
        if (atn::SoundManager::instance_ != 0) {
            fn_800CFBA0(atn::SoundManager::instance_, 8, 1, 2, 15);
        }
        mUnk54E4 = 13;
        mTutorialTask = fn_805B9F54(this, no, PlayerManager::instance_->GetHead());
        if (no == 167 && mGlobalFlag[319] == 0) {
            SetGlobalFlag(319, 1, 0);
        }
    }
}

// 0x80376568
void GameTask::fn_80376568() {
    if (mUnk5590 != 0) {
        fn_80570A18(mUnk5590, 0);
        fn_80570A44(mUnk5590, 0);
    }
    fn_8056BD38(mUnk558C.get());
    PlayerManager::instance_->SetTaskPause(0);
    FriendManager::instance_->SetTaskPause(0);
    EnemyManager::instance_->SetTaskPause(0);
    mUnk10D8->SetTaskPause(0);
    atn::EffectManager::instance_->SetTaskPause(0);
    GameUI::instance_->mUnk263C->MeltTask();
    GameUI::instance_->mUnk2640->MeltTask();
    if (atn::SoundManager::instance_ != 0) {
        fn_800CFBA0(atn::SoundManager::instance_, 8, 0, 2, 15);
    }
    mUnk54E4 = 0;
    mTutorialTask->DeleteTask();
    mTutorialTask = 0;
    if (atn::Keyboard::instance_ != 0 && atn::Keyboard::instance_->On(atn::Keyboard::PORT_0, 0xF1B1)) {
        mUnk56F4.clear();
    }
    if (!mUnk56F4.empty()) {
        fn_80376324(mUnk56F4.front());
        mUnk56F4.pop_front();
    }
}

// 0x803766E4
void GameTask::fn_803766E4() {
    if (mTutorialPopup != 0) {
        mTutorialPopup->DeleteTask();
        mTutorialPopup = 0;
    }
    mTutorialPopupQueue.clear();
}

// 0x80376730
void GameTask::fn_80376730() {
    if (Config::instance_->mUnk194 == 0 && mUnk5694 == 0 && mUnk5748 == 0) {
        GameSaveWriteBuffer* buffer = mSaveBuffer.get();
        if (buffer != 0 && !mGameSaveBackground->mUnk154) {
            fn_803BDEE4(buffer->GetData());
            fn_803BE8C0(buffer, buffer->GetData(), fn_8004B20C());
            if (mUnk5630 != 0) {
                mUnk5630 = 0;
            }
            mGameSaveBackground->Start(*mSaveBuffer, 0, 1);
            SetGlobalFlag(142, mGlobalFlag[142] + 1, 0);
        }
    }
}

// 0x80376804
void GamePauseTask::LoopExecute() {
    if (mUnk58 > 0 && --mUnk58 == 0) {
        mUnk48->SetTaskPause(1);
        atn::EffectManager::instance_->SetTaskPause(1);
    }
    if (mUnk54 > 0) {
        mUnk54--;
        if (mUnk5C) {
            mUnk5C(mUnk54);
        }
        if (mUnk54 == 0) {
            mUnk48->SetTaskPause(0);
            atn::EffectManager::instance_->SetTaskPause(0);
        }
    }
}

// 0x80376A0C
GamePauseTask::~GamePauseTask() {}
