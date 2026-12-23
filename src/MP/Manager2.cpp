#include "MP/Manager2.h"

#include <algorithm>
#include <revolution/os/OSTime.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "AIManager.h"
#include "Arms.h"
#include "AttackInfo.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "EventHookList.h"
#include "GameBgm.h"
#include "GameScene.h"
#include "GameTask.h"
#include "Protector.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "GimmickManager.h"
#include "HomingBullet.h"
#include "Inventory.h"
#include "LogMessageTask.h"
#include "MP/Chara.h"
#include "MP/D2ACommonDialog.h"
#include "MP/D2AMpMenu.h"
#include "MP/D2AMpMenuCockpit.h"
#include "MP/D2AMpMenuFriendRoom.h"
#include "MP/D2AMpMenuLobby.h"
#include "MP/D2AMpMenuMessageList.h"
#include "MP/D2AMpMenuResult.h"
#include "MP/D2AMpMenuSetRule.h"
#include "MP/ManagerMP.h"
#include "MP/PacketPackMP.h"
#include "MP/Popup.h"
#include "MP/SaveLoad.h"
#include "MP/Text.h"
#include "MapManager.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "PopupTask.h"
#include "SetConfig.h"
#include "SpecialEnemyBase.h"
#include "atn/AudioDevice.h"
#include "atn/ColliUtil.h"
#include "atn/Crc.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/FadeColor.h"
#include "atn/Font.h"
#include "atn/Keyboard.h"
#include "atn/Loader.h"
#include "atn/MatrixUtil.h"
#include "atn/Model.h"
#include "atn/Pad.h"
#include "atn/net/FuncMessage.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "atn/WiiPad.h"
#include "boost/array.h"
#include "db/EquipParam.h"
#include "db/Item.h"
#include "db/Skill.h"
#include "gmk/Cannonball.h"
#include "gmk/DropItem.h"
#include "gmk/Item.h"


namespace atn {
class Unk8087EEA8;  // class of the singleton lbl_8087EEA8, name unknown
}

namespace MP {

static int lbl_8087F604 = atn::crc32("CustomData");
int lbl_8087E160 = 1;  // version, sent as "lw_debug" when the consoles look for each other
}

// The classes of two singletons, only with the members that are used here. The names are descriptive.
struct ChannelMenu {  // instance lbl_8087F420, shown when there is no network
    int GetUnk40() const { return mUnk40; }  // 0x804D6038

    unsigned char mUnk00[0xC];
    int mUnk0C;  // +0x0C, 1 during the multiplayer
    unsigned char mUnk10[0x30];
    int mUnk40;  // +0x40
};
struct FriendTask {  // instance lbl_8087F4E8
    unsigned char mUnk00[0x88];
    int mUnk88;  // +0x88, 0 during the multiplayer
};

// The options of fn_8003EA3C, sizeof 0x18. Descriptive name.
struct SkillOption {
    SkillOption() : mUnk00(1), mUnk04(1.0f), mUnk08(1.0f), mUnk0C(0), mUnk10(1.0f), mUnk14(0) {}

    int mUnk00;    // +0x00
    float mUnk04;  // +0x04
    float mUnk08;  // +0x08
    int mUnk0C;    // +0x0C
    float mUnk10;  // +0x10
    int mUnk14;    // +0x14
};

extern "C" {
void fn_8050E098(MP::PacketPackMP* pack, int target, int messageId, const atn::net::FuncMessagePayload* data,
                 int reliable);
void fn_8050DDE0(MP::PacketPackMP* pack, int target, int);
void fn_8050DE38(MP::PacketPackMP* pack);
void fn_804BA350(MP::D2AMpMenuFriendRoom* menu, int);
void fn_804B691C(MP::D2AMpMenuCockpit* menu);
void fn_804B67E4(MP::D2AMpMenuCockpit* menu, int no);
int fn_8005C220(atn::Unk8087EEA8* device, int a, int b);

char* fn_800DC97C(int value, char* text, int base);
int fn_806ABE70(const char* text);  // sets the own status text that the friends see
int fn_806ABEE0(char* text);        // and returns it

// Friends of the matchmaking service. The numbers are places in UserData::mFriends.
std::wstring fn_8050F468(const atn::net::Manager::UserData* list);  // own friend key as text
std::wstring fn_8050F474(u64 key);
int fn_8050F5AC(atn::net::Manager::UserData* list, int);            // first friend, -1 without one
int fn_8050F668(atn::net::Manager::UserData* list, int);            // next friend
const wchar_t* fn_8050F728(const atn::net::Manager::UserData* list, int no);
void fn_8050F738(atn::net::Manager::UserData* list, int no, const wchar_t* name);
u64 fn_8050F768(const atn::net::Manager::UserData* list, int no);   // friend key
int fn_8050F85C(const atn::net::Manager::UserData* list, int no, char* text, int* state);
void fn_8006F420(atn::Font* font, char* dest, const wchar_t* text, unsigned int size);

int fn_80509B50(MP::ManagerMP* manager, s64);
void fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                 unsigned int flags, const SkillOption* option, int, int);  // applies the damage of a skill
void fn_8003F1E4(DamageResult* result, const db::Item* item, CharaTask* attacker, CharaTask* target,
                 unsigned int flags);  // applies the effect of an item
const MP::ItemTableEntry* fn_80506530(const MP::ItemTable* table, int no);
void fn_804B6204(MP::D2AMpMenuCockpit* menu, int time);
const char* fn_8050F8B4(const atn::net::Manager::UserData* list, int no);  // name of a key for the search
int fn_80509B24(MP::ManagerMP* manager, int, int);
void fn_803E5E64(GameUI* ui, int item, int num, int);
void fn_8054D798(PopupTask* task, int type, const wchar_t* text, const atn::Vector3& position, int a,
                 unsigned int flags, int c, bool d, const CharaTask* attacker, const CharaTask* target, int g, int h, int i);
void fn_804B671C(MP::D2AMpMenuCockpit* menu, int score, int side);
int fn_80509CB0(MP::ManagerMP* manager);
int fn_80509DA4(MP::ManagerMP* manager);
void fn_80502730(MP::SaveLoad* saveLoad);
int fn_80502874(MP::SaveLoad* saveLoad, int a, const atn::net::Manager::UserData* list, int size);
int fn_803BD2B0(MP::EquipStorage* storage, int itemId, int num);  // adds an item
int fn_803BD49C(MP::EquipStorage* storage, int itemId);           // number of an item

int fn_805076FC(const MP::LevelTable* table, int mode, int stage, int place);  // experience for a match
int fn_80507658(const MP::LevelTable* table, int exp);
const MP::LevelTable::Level* fn_805075C8(const MP::LevelTable* table, int exp);
int fn_80507768(const MP::LevelTable* table, int exp);
int fn_80506560(const MP::ItemTable* table, int mode, int level, int place);

MP::D2AMpMenuResult* fn_804C566C(atn::Task* parent);  // creates lbl_8087F5E4
void fn_800C3094(const char* name);  // loads the files of a group
void fn_800C3124(const char* name);  // and releases them

void fn_804AE820(atn::Task* parent);  // creates lbl_8087F59C
void fn_804B4C50(atn::Task* parent);  // creates lbl_8087F5A8
void fn_804AC430(atn::Task* parent);  // creates lbl_8087F588
void fn_80239798(atn::Task* parent, int, int, int, int);
void fn_8004829C(atn::AudioDevice* device, const char** groups, int num);
void fn_80049654(atn::AudioDevice* device);
void fn_8004895C(atn::AudioDevice* device);
void fn_803E836C(atn::Task* parent);  // creates the GameVoice
int fn_800C310C();
void fn_8050CDD4(atn::net::Manager::NetThread* thread, void (*func)(), int priority);
void fn_8050CFCC();
void fn_8050CEA0(atn::net::Manager::NetThread* thread);
int fn_8050CF18(atn::net::Manager::NetThread* thread);

int fn_8050C844(MP::Ranking* ranking, int);
void fn_8050C1DC(MP::Ranking* ranking, const atn::net::Manager::UserData* list);
void fn_8050C7F4(MP::Ranking* ranking);
void fn_80509300(MP::ManagerMP* manager);
int fn_80624D40();                                         // is the parental control on
int fn_8050C16C(MP::ManagerMP* manager);                   // has the service an error
int fn_8050C12C(MP::ManagerMP* manager, int* type);        // takes the last error
int fn_80698828(int type);
void fn_804AC83C(MP::D2ACommonDialog* dialog, int, int layout, float);
void fn_804ACE68(MP::D2ACommonDialog* dialog);
void fn_804ACD10(MP::D2ACommonDialog* dialog);
void fn_804AD1EC(MP::D2ACommonDialog* dialog, const wchar_t* text);
void fn_8050A5F0(MP::ManagerMP* manager);
void fn_8050C2F8(MP::Ranking* ranking);
void fn_8050DE60(MP::PacketPackMP* pack);
int fn_8050284C(const MP::SaveLoad* saveLoad);
void fn_804AF520(MP::D2AMpMenu* menu, int state);
int fn_8050C0B8(MP::ManagerMP* manager);
void fn_804B6944(MP::D2AMpMenuCockpit* menu);
void fn_804B9D40(atn::Task* menu);
void fn_804BBB60(MP::D2AMpMenuFriendRoom* menu);
void fn_804C5638(MP::D2AMpMenuMessageList* menu);
void fn_804C8740(MP::D2AMpMenuResult* menu);
void fn_8050CF94(atn::net::Manager::NetThread* thread);
void fn_8050CF20(atn::net::Manager::NetThread* thread, const MP::NetCallbacks* callbacks, int);
void fn_80509F0C(MP::ManagerMP* manager);
int fn_80509AFC(MP::ManagerMP* manager);
int fn_804AC734(const MP::D2ACommonDialog* dialog);
MP::SaveLoad* fn_80502100(atn::Task* parent);
void fn_8050270C(MP::SaveLoad* saveLoad);
int fn_8050EB30(const atn::net::Manager::UserData* list);  // checks the checksum
void fn_80364E7C(ChannelMenu* menu, int);
void fn_8036503C(ChannelMenu* menu);
void fn_80365320(ChannelMenu* menu);
void fn_80505DD4(atn::Task* parent);
void fn_8046ECDC(atn::Loader* loader, int);
void fn_805061CC(MP::ItemTable* table, const char* text, unsigned int size);
void fn_80506D98(MP::PlayMessageTable* table, const char* text, unsigned int size);
void fn_80507314(MP::LevelTable* table, const char* text, unsigned int size);
void fn_803BE590(MP::SaveFile* save);
int fn_80509A9C(MP::ManagerMP* manager);
void fn_8050A638(MP::ManagerMP* manager, int);
void fn_8050BDC8(MP::ManagerMP* manager);
void fn_8037EF30(GameCamera* camera, int a, int b, float c);
void fn_804B50C0(MP::D2AMpMenuCockpit* menu, int state);
void fn_8050F8C8(atn::net::Manager::UserData* list, int start);
int fn_8050E61C(int type);
void fn_804C35F0(MP::D2AMpMenuMessageList* menu, int);
void fn_804C5E1C(MP::D2AMpMenuResult* menu);
void fn_804C6888(MP::D2AMpMenuResult* menu, int seconds);
bool fn_804C8204(const MP::D2AMpMenuResult* menu);
void fn_804C5E9C(MP::D2AMpMenuResult* menu, int screen);
void fn_804C7C34(MP::D2AMpMenuResult* menu, int item, int, int);
int fn_80509C8C(MP::ManagerMP* manager);
void fn_8050A3D4(MP::ManagerMP* manager, int);
void fn_8050CCD4(MP::Ranking* ranking, int, int score, const wchar_t* name, int size);
void fn_8050C89C(MP::Ranking* ranking, int, int num, int, void (*callback)());
void fn_8050CB28(MP::Ranking* ranking, int, int num, int, void (*callback)());
void fn_8050C9D8(MP::Ranking* ranking, int, int num, int, void (*callback)());

// Functions of this file that are not written yet.

wchar_t* fn_8068B2A0(int value, wchar_t* text, int radix);
const char* fn_8050B96C(MP::ManagerMP* manager, int state);  // name of a state of the connection
// Values of a match that the matchmaking service has found; the last argument is the default.
int fn_806B3AE0(const MP::GameServer* server, const char* key, int value);
const char* fn_806B3B80(const MP::GameServer* server, const char* key, const char* value);
void fn_8050E630(MP::PacketPackMP* pack, int condition, const char* format, ...);
const unsigned char* fn_8050E534(MP::PacketPackMP* pack, const unsigned char* data, unsigned int size);
unsigned char fn_8050E414(MP::PacketPackMP* pack, const unsigned char** cursor, int);
unsigned int fn_8050E59C(MP::PacketPackMP* pack, unsigned int id, const unsigned char* data);
const atn::EffFile* fn_800EFD04(int no);
void fn_8012111C(CharaMotionCommand* command);
void fn_805011D0(MP::CharaSlot* slot);  // brings a character back
void fn_805010C4(MP::CharaSlot* slot);
void fn_8050A730(int id, const unsigned char* data);
void fn_8050A964(int id, const unsigned char* data);
void fn_8050A984(int id, const unsigned char* data);
void fn_8050A994(int id, const unsigned char* data);
void fn_8050A7F8(int id, const unsigned char* data);
void fn_8050A8A8(int id, const unsigned char* data);
}

namespace MP {
int fn_804ED76C(ProfileData* data, int write);
int fn_804EDB10(const GameServer* server);
int fn_804EDCD0(const unsigned char* data);
int fn_804EE044(unsigned int id, const unsigned char* data, unsigned int size);
}

// Callbacks of the network thread (MP::NetCallbacks).
void fn_804F60E4();
int fn_804F7ECC(atn::net::Manager::UserData* list, int size);
int fn_804F7EF4(atn::net::Manager::UserData* list, int size);
int fn_804F7F1C();
int fn_804F7F38();

extern atn::Unk8087EEA8* lbl_8087EEA8;
extern atn::Task* lbl_8087F5B0;  // another menu, class unknown
extern const char* const lbl_80887594;  // names of the tables
extern const char* const lbl_80887598;
extern const char* const lbl_8088759C;
extern const char* const lbl_808875A0;
extern unsigned char lbl_8087F614;  // the countdown in the lobby runs
extern MP::D2AMpMenuFriendRoom* lbl_8087F5B8;
extern MP::D2AMpMenuLobby* lbl_8087F5C4;
extern const char* const lbl_808875AC;
extern const char* const lbl_807910A8[2];
extern MP::D2AMpMenuCockpit* lbl_8087F5A8;
extern MP::D2AMpMenuMessageList* lbl_8087F5D4;
extern PopupTask* lbl_8087F8A8;
extern int lbl_8087F5D8;  // page of the voices
extern MP::D2AMpMenuResult* lbl_8087F5E4;
extern const SkillOption lbl_807C6B90;  // the default options
extern MP::Popup* lbl_8087F840;
extern const char* const lbl_808875A4;
extern const char* const lbl_808875A8;
extern const GameTask::Option lbl_807C8B10[3][10];
extern MP::Ranking* lbl_8087F5A4;
extern ChannelMenu* lbl_8087F420;
extern FriendTask* lbl_8087F4E8;
extern MP::ManagerMP* lbl_8087F618;
extern MP::D2AMpMenu* lbl_8087F59C;
extern MP::PacketPackMP* lbl_8087F62C;
extern int lbl_8087F630;

namespace MP {

typedef atn::static_vector<const gs::WarpPoint*, 32> StartPoints;

}  // namespace MP

namespace MP {

// The characters in the order of the menu, and the choices for the computer players.
static const int lbl_80759B78[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 21, 11, 13, 14, 15, 17, 18, 22, 23, 19, 20};
static const int lbl_80759BD4[] = {0, 6, 1, 2, 3, 5, 4, 8, 7, 10, 9, 11, 13, 19, 20, 14, 15, 23, 17, 18, 22};
static const int lbl_80759C28[] = {0, 1, 2, 7, 8, 9, 10, 11, 13, 14, 17, 18, 22, 23, 19};
static const int lbl_80759C68[] = {3, 4, 5, 6, 15, 20};
static const int lbl_80759C80[] = {0, 6, 1, 2, 3, 5, 4};
static const int lbl_80759CA0[] = {0, 1, 2};
static const int lbl_80759CB0[] = {3, 4, 5, 6};

// Fields 0 and 1 of the status text that the friends see.
// What is sent in which frame: 2 the positions, 4 the characters, 8 the status.
static int lbl_80790F78[30] = {14, 0, 2, 0, 2, 0, 14, 0, 2, 0, 2, 0, 14, 0, 2,
                               0,  2, 0, 14, 0, 2, 0, 2, 0, 14, 0, 2, 0, 2, 0};
static const char* lbl_80790FF0[10] = {
    "VO_ARCOM_010", "VO_ARCOM_020", "VO_ARCOM_030", "VO_ARCOM_040", "VO_ARCOM_050",
    "VO_ARCOM_060", "VO_ARCOM_070", "VO_ARCOM_071", "VO_ARCOM_080", "VO_ARCOM_090",
};
static const char* lbl_80791018[36] = {
    "VO_AR001_040", "VO_AR001_050", "VO_AR001_100", "VO_AR001_120", "VO_AR001_150", "VO_AR001_160",
    "VO_AR001_170", "VO_AR001_180", "VO_AR001_200", "VO_AR001_230", "VO_AR002_020", "VO_AR002_040",
    "VO_AR002_080", "VO_AR002_150", "VO_AR002_160", "VO_AR002_230", "VO_AR002_270", "VO_AR002_280",
    "VO_AR002_290", "VO_AR002_310", "VO_AR002_320", "VO_AR002_350", "VO_AR002_430", "VO_AR002_450",
    "VO_AR003_012", "VO_AR003_030", "VO_AR003_120", "VO_AR003_230", "VO_AR003_360", "VO_AR003_490",
    "VO_AR003_580", "VO_AR003_630", "VO_AR003_640", "VO_AR003_650", "VO_AR003_670", "VO_AR003_680",
};
static const char* const lbl_80791190[] = {"0", "1", "2", "3", "4", "5"};
static const char* const lbl_807911A8[] = {"0", "1", "2"};

enum { FIELD_STATUS, FIELD_MODE, FIELD_NAME, FIELD_NUM, FIELD_MAX, FIELD_KEY, FIELD_NUM_OF };

PacketPackMP* getCryptInstance();  // returns lbl_8087F62C

// State of one motion set of a model as it is sent, sizeof 0x0A. Descriptive name.
struct MotionPacket {
    unsigned short mMotionNo;     // +0x00
    unsigned short mFrame;        // +0x02, 63 steps for one frame
    unsigned char mBlend;         // +0x04, 255 for 1.0
    unsigned char mBlendSpeed;    // +0x05
    unsigned char mUnk06;         // +0x06
    unsigned char mLoop : 1;      // +0x07
    unsigned char mUnk07_7F : 7;
    signed char mSpeed;           // +0x08, 127 for 10.0
};

// State of a character as it is sent, sizeof 0x14. Descriptive name.
struct CharaPacket {
    int mArms;                         // +0x00
    unsigned short mCtrlMode;          // +0x04
    unsigned short mUnk06;             // +0x06
    unsigned short mUnk08;             // +0x08
    unsigned short mUnk0A;             // +0x0A
    int mSkill;                        // +0x0C
    TargetId mTarget;                  // +0x10
    unsigned char mUnk12_80 : 1;       // +0x12
    unsigned char mUnk12_40 : 1;
    unsigned char mUnk12_20 : 1;
    unsigned char mUnk12_10 : 1;
    unsigned char mUnk12_08 : 1;
    unsigned char mUnk12_04 : 1;
    unsigned char mUnk12_02 : 1;
    unsigned char mUnk12_01 : 1;
    unsigned char mCondition80000 : 1;    // +0x13, one bit of CharaStatus::mUnk0C each
    unsigned char mCondition4 : 1;
    unsigned char mCondition2000000 : 1;
    unsigned char mCondition400000 : 1;
    unsigned char mCondition1 : 1;
    unsigned char mCondition8000 : 1;
    unsigned char mCondition20 : 1;
    unsigned char mCondition80 : 1;
};

// Instances, used by the larger functions through these inline functions.
inline ManagerMP* fn_804D1698() { return lbl_8087F628; }
inline D2AMpMenu* fn_804D16D0() { return lbl_8087F59C; }
inline D2AMpMenuCockpit* fn_804D16D8() { return lbl_8087F5A8; }
inline D2ACommonDialog* fn_804D16E0() { return lbl_8087F588; }
inline ChannelMenu* fn_804D16F4() { return lbl_8087F420; }
inline atn::Task* fn_804D5FB4() { return lbl_8087F5B0; }
inline D2AMpMenuFriendRoom* fn_804D5FBC() { return lbl_8087F5B8; }
inline D2AMpMenuLobby* fn_804D5FC4() { return lbl_8087F5C4; }
inline D2AMpMenuMessageList* fn_804D5FCC() { return lbl_8087F5D4; }
inline D2AMpMenuResult* fn_804D5FD4() { return lbl_8087F5E4; }
inline D2AMpMenuSetRule* fn_804D5FDC() { return lbl_8087F5F0; }
inline Popup* fn_804D640C() { return lbl_8087F840; }
inline Ranking* fn_804D6684() { return lbl_8087F5A4; }
inline Manager2* fn_800F7F90() { return lbl_8087F610; }
inline PopupTask* fn_8036635C() { return lbl_8087F8A8; }

enum { FRIEND_LIST_SAVE_SIZE = 0x9F0 };  // the part of UserData that is saved

s64 fn_804CF194() {
    return OSGetTime();
}

void fn_804CF198(const MotionPacket* packet, atn::Model* model, int set) {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 10) {
        return;
    }
    int motionNo = model->mMotionSets[set].mMotionNo;
    model->SetMotion(set, packet->mMotionNo, 0.0f, packet->mLoop, 0, 0.1f, 1);
    float frame = packet->mFrame / 63.0f;
    float speed = packet->mSpeed / 12.7f;
    if (packet->mMotionNo != motionNo ||
        (packet->mLoop == 0 && fabsf(frame - model->mMotionSets[set].mFrame) > 8.0f * speed)) {
        model->mMotionSets[set].mFrame = frame;
    } else if (packet->mLoop == 0) {
        float difference = frame - model->mMotionSets[set].mFrame;
        if (fabsf(difference) > 4.0f * speed) {
            if (difference > 4.0f * speed) {
                model->mMotionSets[set].mFrame += 2.0f * speed;
            } else {
                model->mMotionSets[set].mFrame -= 2.0f * speed;
            }
        }
    }
    model->mMotionSets[set].mSpeed = speed;
    model->mMotionSets[set].mBlend = packet->mBlend / 255.0f;
    model->mMotionSets[set].mBlendSpeed = packet->mBlendSpeed / 255.0f;
    model->mMotionSets[set].mUnk20 = packet->mUnk06 / 255.0f;
}

void fn_804CF374(MotionPacket* packet, const atn::Model* model, int set) {
    const atn::Model::MotionSet& motion = model->mMotionSets[set];
    packet->mMotionNo = motion.mMotionNo;
    packet->mFrame = 63.0f * motion.mFrame;
    packet->mSpeed = 12.7f * motion.mSpeed;
    packet->mBlend = 255.0f * motion.mBlend;
    packet->mBlendSpeed = 255.0f * motion.mBlendSpeed;
    packet->mUnk06 = 255.0f * motion.mUnk20;
    packet->mLoop = motion.mLoop;
}

// Motion set with the largest weight.
int fn_804CF424(const atn::Model* model) {
    int result = 0;
    float weight = 0.0f;
    for (int i = 0; i < model->mUnk34C; i++) {
        if (weight < model->mMotionSets[i].mUnk20) {
            weight = model->mMotionSets[i].mUnk20;
            result = i;
        }
    }
    return result;
}

void fn_804CF468(CharaPacket* packet, const CharaTask* chara) {
    packet->mArms = chara->mUnk674;
    packet->mCtrlMode = chara->mCtrlMode;
    packet->mUnk06 = chara->mUnk560;
    packet->mUnk08 = chara->IsUnkE() ? (int)chara->mUnkFB8 : 0;
    packet->mUnk0A = chara->IsUnkE() ? (int)chara->mUnkFBC : 0;
    packet->mSkill = chara->mSkill != 0 ? chara->mSkill->mId : 0;
    packet->mUnk12_80 = chara->mUnk12A7_20;
    packet->mUnk12_40 = chara->mUnk12A7_40;
    packet->mUnk12_20 = chara->mUnk12A4_80;
    packet->mUnk12_10 = chara->mUnk12A6_04;
    packet->mUnk12_08 = chara->mUnk12AA_01;
    packet->mUnk12_04 = chara->mUnk12AB_02;
    packet->mUnk12_01 = chara->mUnk12A4_80 && chara->mUnkC48 != 0;
    packet->mUnk12_02 = 0;
    packet->mTarget = lbl_8087F610->fn_804EAEE4(chara->mAIData.mTarget);
    packet->mCondition80000 = chara->mStatus.fn_8013A16C(0x80000);
    packet->mCondition4 = chara->mStatus.fn_8013A16C(4);
    packet->mCondition2000000 = chara->mStatus.fn_8013A16C(0x2000000);
    packet->mCondition400000 = chara->mStatus.fn_8013A16C(0x400000);
    packet->mCondition1 = chara->mStatus.fn_8013A16C(1);
    packet->mCondition8000 = chara->mStatus.fn_8013A16C(0x8000);
    packet->mCondition20 = chara->mStatus.fn_8013A16C(0x20);
    packet->mCondition80 = chara->mStatus.fn_8013A16C(0x80);
}

int fn_804CF634(const CharaTask* chara) {
    return chara->mUnk12AB_02;
}

void fn_804CF640(const CharaPacket* packet, CharaTask* chara) {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 10) {
        return;
    }
    if (packet->mArms != chara->mUnk674) {
        if (packet->mArms == -1) {
            chara->fn_8014EEC4(0);
        } else {
            chara->ChangeArms(packet->mArms, 0, 0);
        }
    }
    chara->SetControlMode(packet->mCtrlMode);
    chara->mUnk560 = packet->mUnk06;
    chara->mUnkFB8 = packet->mUnk08;
    chara->mUnkFBC = packet->mUnk0A;
    const db::Skill* skill = packet->mSkill > 0 ? db::GetSkill(packet->mSkill) : 0;
    chara->mPrevSkill = chara->mSkill;
    chara->mSkill = skill;
    if (!chara->mStatus.fn_8013A16C(0x20)) {
        chara->mUnk12A7_20 = packet->mUnk12_80 == 1;
        chara->fn_80155DAC(packet->mUnk12_40 == 1);
        chara->mUnk12A4_80 = packet->mUnk12_20 == 1;
        chara->mUnk12A6_04 = packet->mUnk12_10 == 1;
        chara->mUnk12AA_01 = packet->mUnk12_08 == 1;
        if (packet->mUnk12_04 != 1) {
            chara->mColliCapsule.SetFlags(1);
        } else {
            chara->mColliCapsule.ClearFlags(1);
        }
        int hide = 0;
        if (packet->mUnk12_01 == 1) {
            hide = 3;
        }
        chara->mUnkC48 = hide;

        if (packet->mCondition80000 && !chara->mStatus.fn_8013A16C(0x80000)) {
            chara->mStatus.fn_80133130(0x80000, 100000, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107E58(chara->GetModel());
                BattleTask* battle = BattleTask::GetInstance();
                atn::Vector3 offset = chara->GetConditionEffOffset();
                battle->fn_80107DA4(chara->GetModel(), chara->GetModel(), offset, chara->GetConditionEffScale());
            }
        } else if (!packet->mCondition80000 && chara->mStatus.fn_8013A16C(0x80000)) {
            chara->mStatus.ClearCondition(0x80000);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107E58(chara->GetModel());
            }
        }
        if (packet->mCondition4 && !chara->mStatus.fn_8013A16C(4)) {
            chara->mStatus.fn_80133130(4, 100000, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107D94(chara->GetModel());
                BattleTask::GetInstance()->fn_80107CEC(chara->GetModel(), chara->GetModel(), chara->GetConditionEffScale());
            }
        } else if (!packet->mCondition4 && chara->mStatus.fn_8013A16C(4)) {
            chara->mStatus.ClearCondition(4);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107D94(chara->GetModel());
            }
        }
        if (packet->mCondition2000000 && !chara->mStatus.fn_8013A16C(0x2000000)) {
            chara->mStatus.fn_80133130(0x2000000, 100000, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107FC8(chara->GetModel());
                BattleTask::GetInstance()->fn_80107F20(chara->GetModel(), chara->GetModel(), chara->GetConditionEffScale());
            }
        } else if (!packet->mCondition2000000 && chara->mStatus.fn_8013A16C(0x2000000)) {
            chara->mStatus.ClearCondition(0x2000000);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107FC8(chara->GetModel());
            }
        }
        if (packet->mCondition400000 && !chara->mStatus.fn_8013A16C(0x400000)) {
            chara->mStatus.fn_80133130(0x400000, 100000, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107F10(chara->GetModel());
                BattleTask::GetInstance()->fn_80107E68(chara->GetModel(), chara->GetModel());
            }
        } else if (!packet->mCondition400000 && chara->mStatus.fn_8013A16C(0x400000)) {
            chara->mStatus.ClearCondition(0x400000);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107F10(chara->GetModel());
            }
        }
        if (packet->mCondition1 && !chara->mStatus.fn_8013A16C(1)) {
            chara->mStatus.fn_80133130(1, 100000, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_801079B0(chara->GetModel());
                BattleTask::GetInstance()->fn_80107908(chara->GetModel(), chara->GetModel());
            }
        } else if (!packet->mCondition1 && chara->mStatus.fn_8013A16C(1)) {
            chara->mStatus.ClearCondition(1);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_801079B0(chara->GetModel());
            }
        }
        if (packet->mCondition8000 && !chara->mStatus.fn_8013A16C(0x8000)) {
            chara->mStatus.fn_80133130(0x8000, 100000, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107BD8(chara->GetModel());
                BattleTask::GetInstance()->fn_80107380(chara);
                BattleTask::GetInstance()->fn_80107B30(chara->GetModel(), chara->GetModel());
                BattleTask::GetInstance()->fn_80107274(chara);
            }
        } else if (!packet->mCondition8000 && chara->mStatus.fn_8013A16C(0x8000)) {
            chara->mStatus.ClearCondition(0x8000);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107BD8(chara->GetModel());
                BattleTask::GetInstance()->fn_80107380(chara);
            }
        }
        if (packet->mCondition80 && !chara->mStatus.fn_8013A16C(0x80)) {
            chara->mStatus.fn_80133130(0x80, 100000, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107798(chara->GetModel(), 1);
                BattleTask::GetInstance()->fn_801076D0(chara->GetModel(), chara->GetModel());
            }
        } else if (!packet->mCondition80 && chara->mStatus.fn_8013A16C(0x80)) {
            chara->mStatus.ClearCondition(0x80);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80107798(chara->GetModel(), 1);
            }
        }
    } else {
        chara->mColliCapsule.ClearFlags(1);
    }
    chara->fn_8017C7F8(packet->mUnk12_04);
    if (packet->mUnk12_04 == 1) {
        chara->mUnk54C |= 0x2000;
    } else {
        chara->mUnk54C &= ~0x2000;
    }
    chara->mAIData.mUnkC0 = packet->mUnk12_04 != 1;
    if (packet->mUnk12_02 && packet->mCondition20 && !chara->mStatus.fn_8013A16C(0x20)) {
        if (chara->mUnk12A5_40 == 1) {
            chara->mStatus.SetCondition(0x20, 0);
        } else {
            chara->SetDead();
        }
    }
    if (lbl_8087F610->fn_804EB7C8(chara) != 0) {
        PlayerInfo* player = lbl_8087F610->fn_804EB7C8(chara);
        if (player->mChara != 0 && ((BattleCharaTask*)player->mChara)->mUnk1454 != 1) {
            player->mChara->mAIData.mPrevTarget = player->mChara->mAIData.mTarget;
            player->mChara->mAIData.mTarget = lbl_8087F610->GetTarget(packet->mTarget);
        }
    }
    if (lbl_8087F610->fn_804EB818(chara) != 0) {
        ListEntry* entry = lbl_8087F610->fn_804EB818(chara);
        if (entry->mChara != 0 && ((BattleCharaTask*)entry->mChara)->mUnk1454 != 1) {
            entry->mChara->mAIData.mPrevTarget = entry->mChara->mAIData.mTarget;
            entry->mChara->mAIData.mTarget = lbl_8087F610->GetTarget(packet->mTarget);
        }
    }
}

void fn_804D0090(atn::ColliBase* colli, int enable) {
    if (enable) {
        colli->SetFlags(1);
    } else {
        colli->ClearFlags(1);
    }
}

void fn_804D00B8(int flag, int value) {
    if (GameTask::instance_ != 0) {
        GameTask::instance_->SetLocalFlag(flag, value);
    }
}

bool fn_804D00DC(unsigned short key) {
    if (atn::Keyboard::GetInstance() != 0) {
        return atn::Keyboard::GetInstance()->On(atn::Keyboard::PORT_0, key);
    }
    return false;
}

int fn_804D0140(int button) {
    if (lbl_8087EEA8 != 0) {
        return fn_8005C220(lbl_8087EEA8, 0, button);
    }
    return 0;
}

// Clear color of the renderer.
inline void fn_804D0304(atn::RenderConfig* config, const atn::Color& color) {
    config->mClearColor = color;
}

// Colors of the menus, used while there is no GameTask.
inline void fn_804D0164() {
    atn::RenderConfig::ColorMatrix matrix;
    matrix.mEnabled = 1;
    matrix.mRow[0].x = 0.9f;
    matrix.mRow[0].y = 0.1f;
    matrix.mRow[0].z = 0.1f;
    matrix.mRow[0].w = 0.0f;
    matrix.mRow[1].x = 0.1f;
    matrix.mRow[1].y = 0.9f;
    matrix.mRow[1].z = 0.1f;
    matrix.mRow[1].w = 0.0f;
    matrix.mRow[2].x = 0.1f;
    matrix.mRow[2].y = 0.1f;
    matrix.mRow[2].z = 0.9f;
    matrix.mRow[2].w = 0.0f;
    matrix.mRow[3].x = 0.0f;
    matrix.mRow[3].y = 0.0f;
    matrix.mRow[3].z = 0.0f;
    matrix.mRow[3].w = 0.0f;
    atn::RenderConfig::GetInstance()->mColorMatrix = matrix;
    atn::RenderConfig::GetInstance()->mDof.mEnabled = 0;
    atn::RenderConfig::GetInstance()->mBloom.mEnabled = 0;
    fn_804D0304(atn::RenderConfig::GetInstance(), atn::Color(0.8627451f, 0.8627451f, 0.8627451f, 1.0f));
}

// Header and data of a message that this file sends; the size does not count itself. Descriptive names.
struct FuncPacketBase {
    explicit FuncPacketBase(int id) : mSize(2), mId(id) {}  // 0x804D6414

    short mSize;  // +0x00
    short mId;    // +0x02
};

// Object that the constructors of the packets reset, 0x8087F5FC with the destructor 0x804D818C.
struct PacketCounter {
    ~PacketCounter() {}

    static PacketCounter& Instance() {
        static PacketCounter sInstance;
        return sInstance;
    }

    int mCount;
};

template <typename T>
struct FuncPacket : FuncPacketBase {
    explicit FuncPacket(int id) : FuncPacketBase(id) {
        PacketCounter::Instance().mCount = 0;
        mSize = sizeof(T) + 2;
    }

    T* GetData() { return &mData; }

    T mData;  // +0x04
};

// Messages with one number (0x804EA538 to 0x804EA814).
struct NumberData : atn::net::FuncMessagePayload {
    int mValue;  // +0x00
};
struct ByteData : atn::net::FuncMessagePayload {
    signed char mValue;  // +0x00
};

// Messages 0x1040 and 0x1048 (0x804D8250): the rules and the players in the lobby.
struct LobbyData : atn::net::FuncMessagePayload {
    int mStage;                     // +0x00
    int mTimeLimit;                 // +0x04
    unsigned char mUnk08;           // +0x08
    PlayerSetting mSetting;         // +0x09
    PlayerFlags mFlags;             // +0x25
    unsigned char mTeams[8];        // +0x29
    unsigned char mCharas[8];       // +0x31
    unsigned char mPrevTeams[8];    // +0x39
    unsigned char mUnk41;           // +0x41
    int mPrevCharas[8];             // +0x42
    short mUnk62;                   // +0x62
    short mUnk64;                   // +0x64
    unsigned char mUnk66;           // +0x66
    unsigned char mUnk67;           // +0x67
    unsigned char mSequence;        // +0x68
    unsigned char mUnk69;           // +0x69
    unsigned char mMode;            // +0x6A
    unsigned char mUnk6B;           // +0x6B
    unsigned char mType;            // +0x6C
} __attribute__((packed));

// Message 0x1009 (0x804D8914): one piece of the equipment.
struct EquipData : atn::net::FuncMessagePayload {
    int mSlot;        // +0x00
    EquipBase mBase;  // +0x04
};

// Message 0x100A (0x804D8914): one weapon.
struct WeaponData : atn::net::FuncMessagePayload {
    int mSlot;    // +0x00
    int mWeapon;  // +0x04
};

extern "C" {
// Read a piece of the equipment or a weapon of a character from the save file; false if there is none.
bool fn_803BD0FC(const EquipStorage* storage, EquipData* data, int chara, int slot);
bool fn_803BAE54(const ItemStorage* storage, EquipData* data, int chara, int slot);
bool fn_803BD22C(const EquipStorage* storage, WeaponData* data, int chara, int slot);
}

Manager2::Manager2(atn::Task* parent) : atn::Task(parent) {
    if (lbl_8087F4E8 != 0 && lbl_8087F4E8->mUnk88 == 1) {
        lbl_8087F4E8->mUnk88 = 0;
    }
    if (lbl_8087F618 == 0) {
        lbl_8087F618 = new (MEMORY_TAG_1, "", "", 0) ManagerMP;
    }
    lbl_8087F628 = lbl_8087F618;
    if (lbl_8087F61C == 0) {
        lbl_8087F61C = new (MEMORY_TAG_1, "", "", 0) PacketPackMP;
    }
    lbl_8087F62C = lbl_8087F61C;
    if (lbl_8087F630 > 0) {
        lbl_8087F628->SetUnkC218(lbl_8087F630);
    }
    lbl_8087F628->SetUnkC215(lbl_8087F630 != 0);
    if (lbl_8087F5A4 == 0) {
        lbl_8087F5A4 = new (MEMORY_TAG_1, "", "", 0) Ranking;
    }
    SetState(STATE_INIT);
    mUnk50C = 0;
    mUnk9974 = 0;
    mGameInfo = 1;
    mDebugInfo = 0;
    mClientsInfo = 1;
    mPlayersInfo = 0;
    mControlInfo = 0;
    mUnk530 = 1;
    mPropagateSetting = 1;
    mUnk534 = 0;
    mUnk538 = 0;
    mState.mUnk0E = 0;
    mFrame = 0;
    mLobbyUpdateTimer = 30;
    mVisualUpdateTimer = 1;
    mStatusUpdateTimer = 10;
    mSyncUpdateTimer = 30;
    mUnk558 = 0;
    mGameTask = 0;
    mUnk548 = 0;
    mUnk544 = 0;
    mMode540 = GAME_MODE_PLAYER;
    mMatchGroup = 2;
    mUnk999C = 0;
    mUnk999D = 0;
    mUnk550 = 0;
    mUnk554 = 0;
    mStartTime = 0;
    mUnk60C = 0;
    mUnk5C0 = 1;
    mUnk974C = 0;
    mErrorNextState = -1;
    mUnk53C = 0;
    mRespawnTime = 450;
    mCharaSpeedInterpK = 0.95f;
    mErrorMessage = -1;
    mUnk600 = 30;
    mUnk604 = 1;
    mUnk608 = -1;
    mSaveLoad = 0;
    mUnk99F0 = 0;
    mUnk99F1 = 0;
    mUnk99F2 = 0;
    mUnk9978[0] = 0;
    mUnk99F3 = 0;
    mUnk9760 = 0;
    mUnk9764 = 1;
    mUnk9768 = 0;
    mUnk976C = 0;
    memset(mUnk96CC, 0, sizeof(mUnk96CC));
    memset(mUnk96EC, 0, sizeof(mUnk96EC));
    memset(mUnk970C, 0, sizeof(mUnk970C));
    memset(mUnk972C, 0, sizeof(mUnk972C));
    memset(mSlotIds, 0, sizeof(mSlotIds));
    memset(mSlotCharas, PLAYER_ID_NONE, sizeof(mSlotCharas));
    EventHookList::Instance().Clear();
    EventHookList::Instance().Add(-1, fn_804EB938);

    atn::MindowsFolder* folder = mMindows.CreateFolder("Multiplayer");
    folder->AddInt("MatchGroup", &mMatchGroup, 2, 999, 1, 0, 0);
    folder->AddBool("Game info", &mGameInfo, 0, 0);
    folder->AddBool("Debug info", &mDebugInfo, 0, 0);
    folder->AddBool("Clients info", &mClientsInfo, 0, 0);
    folder->AddBool("Players info", &mPlayersInfo, 0, 0);
    folder->AddBool("Control info", &mControlInfo, 0, 0);
    atn::MindowsFolder* rules = folder->AddFolder("Rules");
    rules->AddInt("Time limit", &mRule.mUnk564, -1, 6000, 60, 0, 0);
    rules->AddInt("Score limit", &mRule.mScoreLimit, -1, 1000, 10, 0, 0);
    atn::MindowsFolder* setting = folder->AddFolder("Setting");
    folder->AddBool("Propagate Setting", &mPropagateSetting, 0, 0);
    setting->AddInt("Lobby update timer", &mLobbyUpdateTimer, 0, 10000, 1, 0, 0);
    setting->AddInt("Visual update timer", &mVisualUpdateTimer, 0, 10000, 1, 0, 0);
    setting->AddInt("Status update timer", &mStatusUpdateTimer, 0, 10000, 1, 0, 0);
    setting->AddInt("Sync update timer", &mSyncUpdateTimer, 0, 10000, 1, 0, 0);
    setting->AddInt("Profiler timer", lbl_8087F628->GetTimer(0), 0, 10000, 1, fn_804F60D8, 0);
    setting->AddInt("Host update timer", lbl_8087F628->GetTimer(1), 0, 10000, 1, fn_804F60DC, 0);
    setting->AddInt("Host ping timer", lbl_8087F628->GetTimer(2), 0, 10000, 1, fn_804F60E0, 0);
    atn::MindowsFolder* gameplay = folder->AddFolder("Gameplay");
    gameplay->AddInt("Respawn time", &mRespawnTime, 0, 10000, 30, 0, 0);
    gameplay->AddFloat("CharaSpeedInterpK", &mCharaSpeedInterpK, 0.0f, 1.0f, 0.02f, 0, 0);
    atn::MindowsFolder* schedule = folder->AddFolder("Schedule");
    for (int i = 0; i < sizeof(lbl_80790F78) / sizeof(lbl_80790F78[0]); i++) {
        char name[16];
        sprintf(name, "%d", i);
        schedule->AddInt(name, &lbl_80790F78[i], 0, 255, 1, 0, 0);
    }

    SetConfig::instance_->mUnk7C = 0;
    mUnk99BC = 0;
    fn_804AE820(this);
    lbl_8087F59C->SetTaskPause(1);
    fn_804B4C50(this);
    lbl_8087F5A8->SetTaskPause(1);
    fn_804AC430(this);
    lbl_8087F588->SetTaskPause(1);
    MapManager::SetTask(this);
    mUnk9770 = 0;
    atn::SoundManager::instance_->fn_800CDF84();
    const char* groups[3] = {"GROUP_SYSTEM", "GROUP_PC001", "GROUP_MP_EM003"};
    fn_8004829C(atn::AudioDevice::GetInstance(), groups, 3);
    if (GameBgm::instance_ == 0) {
        GameBgm::SetTask(this);
    }
    if (GameVoice::instance_ == 0) {
        fn_803E836C(this);
        GameVoice::instance_->mUnk10C = 3;
    }
    mCamera.mPosition = atn::Vector3(0.0f, -99500.0f, 0.0f);
    mCamera.mTarget = atn::Vector3(0.0f, -99500.0f, 10.0f);
    mCamera.mAngleOfView = 1.0471976f;
    fn_80239798(this, 576, 1152, 8, 384);
    atn::EffectManager::instance_->GroupClear(this, 0, 0);
    mUnk9968.LoadRequest("be010_008.efp");
    for (int i = 0; i < PENDING_MAX; i++) {
        mPending[i].mUsed = 0;
    }
    fn_8050CDD4(lbl_8087F628->GetNetThread(), fn_8050CFCC, 17);
    lbl_8087F420->mUnk0C = 1;
    if (atn::WiiPad::instance_ != 0) {
        atn::WiiPad::instance_->mUnk40E0 = 1;
    }
    mFadeColor = atn::FadeColor::fn_8006A250(this, 15, 0xFF000000, 0);
    mFadeColor->mDeleteAtEnd = 1;
    mFadeColor->mStart = 99999;
    mFadeColor->mActive = 1;
}

Manager2::~Manager2() {
    fn_80049654(atn::AudioDevice::GetInstance());
    fn_8004895C(atn::AudioDevice::GetInstance());
    atn::SoundManager::instance_->fn_800CE368();
    SetConfig::instance_->mUnk7C = 1;
    while (lbl_8087F628->GetNetThread()->mUnk324 == 0) {
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)100));
    }
    fn_8050CEA0(lbl_8087F628->GetNetThread());
    while (!fn_8050CF18(lbl_8087F628->GetNetThread())) {
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)100));
    }
    if (lbl_8087F5A4 != 0) {
        delete lbl_8087F5A4;
        lbl_8087F5A4 = 0;
    }
    lbl_8087F628->VFunc01();
    if (lbl_8087F618 != 0) {
        delete lbl_8087F618;
        lbl_8087F618 = 0;
    }
    lbl_8087F628 = 0;
    lbl_8087F62C = 0;
    EventHookList::Instance().Clear();
    lbl_8087F610 = 0;
    if (mUnk9974 != 0) {
        mUnk9974 = 0;
    }
    if (mUnk9770 == 0) {
        mUnk9770 = 0;
    }
    lbl_8087F420->mUnk0C = 0;
    if (atn::WiiPad::instance_ != 0) {
        atn::WiiPad::instance_->mUnk40E0 = 0;
    }
    if (lbl_8087F4E8 != 0 && lbl_8087F4E8->mUnk88 == 0) {
        lbl_8087F4E8->mUnk88 = 1;
    }
}

bool Manager2::Query() {
    mFadeColor->mStart = 99999;
    if (!fn_800C310C() && !mUnk9968.IsLoading() && IsChildTaskAllQueried()) {
        atn::eff::nbEffGroup(this, 0);
        lbl_8087F59C->SetTaskPause(0);
        lbl_8087F59C->SetUnk299C2(0);
        lbl_8087F588->SetTaskPause(0);
        mFadeColor->mStart = 0;
        return true;
    }
    return false;
}

// Message 0x1012: the item that a player has won.
struct ResultItemData : atn::net::FuncMessagePayload {
    int mId;    // +0x00
    int mItem;  // +0x04
};

// Message 0x1034: the computer players.
struct SlotData : atn::net::FuncMessagePayload {
    unsigned char mIds[8];     // +0x00
    unsigned char mCharas[8];  // +0x08
};

// Messages 0x103A and 0x103B: a player gets or loses the protection, dies or comes back.
struct PlayerFlagData : atn::net::FuncMessagePayload {
    unsigned char mId;  // +0x00
    unsigned char mOn;  // +0x01
};
struct PlayerLifeData : atn::net::FuncMessagePayload {
    unsigned char mId;      // +0x00
    unsigned char mDead;    // +0x01
    unsigned char mUnk02;   // +0x02, CharaStatus::mUnk224
};

// Message 0x1004: the rules that the host has chosen.
struct RuleData : atn::net::FuncMessagePayload {
    int mStage;          // +0x00
    int mTimeLimit;      // +0x04
    int mScoreLimit;     // +0x08
    int mUnk0C[8];       // +0x0C
    int mUnk2C[3];       // +0x2C
    int mRandom;         // +0x38
};

// Messages 0x1015 (own player) and 0x101C (computer player or enemy).
struct StatusData : atn::net::FuncMessagePayload {
    int mHP;                       // +0x00
    unsigned short mScore;         // +0x04
    unsigned char mUnk06;          // +0x06
    unsigned char mUnk07;          // +0x07
    unsigned char mAlive : 1;      // +0x08
    unsigned char mUnk08_40 : 1;
    unsigned char mUnk08_20 : 1;
    unsigned char mIsEntry : 1;
    unsigned char mUnk08_0F : 4;
    unsigned char mId;             // +0x09, player or index of the enemy
};

// Messages 0x1014 (own player), 0x101A and 0x101B (computer player or enemy).
struct CharaData : atn::net::FuncMessagePayload {
    CharaPacket mChara;  // +0x00
    unsigned char mId;   // +0x14
};
struct EnemyData : atn::net::FuncMessagePayload {
    CharaPacket mChara;        // +0x00
    unsigned char mId;         // +0x14
    unsigned char mSync[16];   // +0x15, written by SpecialEnemyBase::GetSyncState
} __attribute__((packed));

// Three numbers of 16 bits. Descriptive name.
struct HalfVector {
    short x;
    short y;
    short z;
};

// Messages 0x1017 (own player) and 0x101E (computer player or enemy).
struct MoveData : atn::net::FuncMessagePayload {
    atn::Vector3 mPosition;  // +0x00
    atn::Vector3 mMove;      // +0x0C
    HalfVector mUnk18;       // +0x18
    HalfVector mUnk1E;       // +0x1E
    float mAngle;            // +0x24
    float mTurn;             // +0x28
};
struct PlayerMoveData : MoveData {
    MotionPacket mMotion;  // +0x2C
};
struct CharaMoveData : MoveData {
    int mId;                 // +0x2C, player or index of the enemy
    unsigned char mIsEntry;  // +0x30
    MotionPacket mMotion;    // +0x31
} __attribute__((packed));

// Messages 0x1030 and 0x103E: a player speaks.
struct VoiceData : atn::net::FuncMessagePayload {
    int mVoice;  // +0x00
    int mUnk04;  // +0x04
};
struct VoiceNoData : atn::net::FuncMessagePayload {
    unsigned short mChara;  // +0x00
    unsigned short mNo;     // +0x02
};

// Message 0x1008: the state of a player in the lobby.
struct PlayerStateData : atn::net::FuncMessagePayload {
    PlayerSetting mSetting;  // +0x00, not set by 0x804FAA80
    PlayerFlags mFlags;      // +0x1C
};

// Message 0x1036: a player wants to change the team.
struct TeamData : atn::net::FuncMessagePayload {
    unsigned char mSequence;  // +0x00
    unsigned char mTeam;      // +0x01
};

// Message 0x1041 and others that only have a number.
struct SequenceData : atn::net::FuncMessagePayload {
    unsigned char mSequence;
};

void Manager2::fn_804D8250(PlayerInfo* player, int type) {
    if (type == 2 && mUnk999D == 1) {
        return;
    }
    FuncPacket<LobbyData> packet(type == 2 ? 0x1048 : 0x1040);
    LobbyData* data = packet.GetData();
    data->mSetting = player->mSetting;
    data->mFlags.mValue = player->mFlags;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        data->mTeams[i] = mPlayers[i].mTeam;
        data->mCharas[i] = mPlayers[i].mSetting.mChara;
        data->mPrevCharas[i] = mPlayers[i].mPrevChara;
        data->mPrevTeams[i] = mPlayers[i].mPrevTeam;
    }
    data->mStage = mRule.mStage;
    data->mTimeLimit = mRule.mUnk564;
    data->mUnk66 = mRule.mUnk5A0;
    data->mUnk67 = mRule.mUnk5A8;
    data->mUnk69 = mRule.mUnk5B4;
    data->mType = type;
    data->mMode = mMode540;
    data->mUnk6B = mRule.mUnk5A4;
    data->mUnk08 = mRule.mUnk5B0 != 0;
    data->mUnk64 = mState.mUnk0C;
    switch (type) {
    case 0:
        for (int i = 0; i < 8; i++) {
            lbl_8087F610->SetLobbySequence(i, -1);
        }
        for (unsigned int i = 0; i < mPlayers.size(); i++) {
            if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId) {
                data->mSequence = player->GetNextSequence();
                mLobbySequences[mPlayers[i].mId] = data->mSequence;
                fn_8050E098(getCryptInstance(), mPlayers[i].mId, 0x1040, data, 1);
                lbl_8087F610->fn_804F5A9C(mPlayers[i].mId, 300, mLobbySequences[mPlayers[i].mId]);
            }
        }
        break;
    case 1:
        mUnk999D = 1;
        fn_8050E098(getCryptInstance(), -1, 0x1040, data, 1);
        fn_8050DDE0(getCryptInstance(), -1, 1);
        break;
    case 2:
        fn_8050E098(getCryptInstance(), -1, 0x1048, data, 1);
        break;
    }
}

// Message 0x1043: the points of all players when the match is over.
struct ScoreData : atn::net::FuncMessagePayload {
    short mScores[8];  // +0x00
    int mResult;       // +0x10
};

void Manager2::LoopExecute() {
    if (mState == STATE_PLAY && !GetUnk50C()) {
        for (int i = 0; i < GetPlayerNum(); i++) {
            PlayerInfo* player = GetPlayer(i);
            if (player != 0 && player->mValid == 1 && player->mChara != 0) {
                if (player->mChara->IsDeletedTask() == 1) {
                    player->mChara->SetTaskPause(0);
                }
                if (player->mChara->IsFreezeTask() == 1) {
                    player->mChara->fn_80176ACC();
                    player->mChara->SetUnk12A6_80(0);
                    player->mChara->SetTaskPause(0);
                }
            }
        }
    }
    for (int i = 0; i < GetPlayerNum(); i++) {
        PlayerInfo* player = GetPlayer(i);
        if (player != 0 && player->mValid == 1 && player->mChara != 0) {
            if (player->mChara->GetStatus()->GetUnk0C_20() == 1 || fn_804CF634(player->mChara)) {
                fn_804D0090(player->mChara->GetColliCapsule(), 0);
            } else {
                fn_804D0090(player->mChara->GetColliCapsule(), 1);
            }
        }
    }
    fn_804D5F6C();
    fn_804F5FD0();
    fn_80509300(fn_804D1698());
    fn_8050C2F8(fn_804D6684());
    if (fn_804D1698()->IsConnected() == 1) {
        if (mUnk9978[0] == 0 && fn_800F7F90()->fn_804DC688() == 1) {
            mUnk9978[0] = 1;
        }
        fn_804D1698();
        fn_8050DE60(getCryptInstance());
        fn_804F5A98();
    } else {
        mUnk9978[0] = 0;
    }
    if ((fn_804D1698()->GetUnkC8() == 3 || fn_804D6684()->GetUnk00() == 2) && mState.GetState() != -1 &&
        mState.GetState() != STATE_ERROR && mState.GetState() != -2 && mState.GetState() != -3) {
        fn_804FB474(-2, 22);
    }
    mUnk4F8 = 0;
    if (mState == STATE_LOBBY && mSaveLoad != 0) {
        fn_8050284C(mSaveLoad);
    }
    if (mGameTask == 0) {
        fn_804D0164();
    }

    switch (mState) {
    case STATE_ERROR: {
        if (mUnk9750 != 139) {
            fn_804DC454(0);
        }
        if (mErrorMessage >= 0) {
            fn_804FAD4C(mErrorMessage);
        }
        mErrorMessage = -1;
        fn_804AF520(fn_804D16D0(), 22);
        bool lost = false;
        int error = fn_8050C0B8(fn_804D1698());
        if (error == 2 || error == 3) {
            lost = true;
            if (mErrorNextState != 22) {
                mErrorNextState = 22;
            }
        }
        if (mErrorNextState == 22) {
            if (fn_804D16D8() != 0) {
                fn_804B6944(fn_804D16D8());
            }
            if (fn_804D5FB4() != 0) {
                fn_804B9D40(fn_804D5FB4());
            }
            if (fn_804D5FBC() != 0) {
                fn_804BBB60(fn_804D5FBC());
            }
            if (fn_804D5FC4() != 0) {
                fn_804D5FC4()->fn_804C2F98();
            }
            if (fn_804D5FCC() != 0) {
                fn_804C5638(fn_804D5FCC());
            }
            if (fn_804D5FD4() != 0) {
                fn_804C8740(fn_804D5FD4());
            }
            if (fn_804D5FDC() != 0) {
                fn_804D5FDC()->fn_804CF190();
            }
        }
        if (fn_804D1698()->GetNetThread() != 0) {
            fn_8050CF94(fn_804D1698()->GetNetThread());
            while (!fn_804D1698()->GetNetThread()->GetUnk324()) {
                OSSleepTicks(OS_MSEC_TO_TICKS((s64)100));
            }
        }
        mState = -1;
        int layout = 1;
        if (fn_804D1698()->GetUnkBECC() == 3) {
            layout = 3;
        }
        fn_804D1698()->ClearUnkBE80();
        fn_80509F0C(fn_804D1698());
        fn_804DBD0C(layout);
        if (lost || (mErrorNextState == 22 && mUnk9750 != 161 && mUnk9750 != 162)) {
            fn_80509AFC(fn_804D1698());
        }
        break;
    }
    case -1: {
        bool closed = false;
        if (!fn_804D16E0()->IsClosed()) {
            if (fn_804AC734(fn_804D16E0())) {
                closed = true;
            }
        } else {
            closed = true;
        }
        if (closed == true) {
            fn_804DBD0C(2);
            fn_804DF120(true);
            if (mErrorNextState == 22) {
                mState = -2;
            } else {
                mState = -3;
            }
            SetUnk50C(0);
        }
        break;
    }
    case -3:
        mState = STATE_MENU;
        fn_804AF520(fn_804D16D0(), mErrorNextState);
        mErrorNextState = -1;
        fn_804FB678();
        break;
    case -2:
        if (fn_804D1698()->GetNetThread()->GetUnk324() == 1) {
            mState = 7;
            mErrorNextState = -1;
            if (mUnk9750 == 139) {
                fn_804AF520(fn_804D16D0(), 5);
            } else {
                fn_804AF520(fn_804D16D0(), 2);
                fn_804FB678();
            }
            fn_804D16D0()->fn_804D6018();
        }
        break;
    case STATE_INIT:
        mSaveLoad = fn_80502100(this);
        fn_8050270C(mSaveLoad);
        fn_804F7ECC(fn_804D1698()->GetUserData()->fn_804D6024(), FRIEND_LIST_SAVE_SIZE);
        SetState(1);
        break;
    case 1:
        if (!fn_804F7F1C()) {
            if (fn_8050EB30(fn_804D1698()->GetUserData())) {
                if (fn_804D16F4() != 0) {
                    fn_80364E7C(fn_804D16F4(), 12);
                }
                SetState(2);
            } else {
                SetState(3);
            }
        }
        break;
    case 2:
        if (fn_804D16F4() != 0) {
            fn_8036503C(fn_804D16F4());
        }
        if (atn::Pad::GetInstance()->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            if (!fn_804D16F4()->GetUnk40()) {
                if (fn_804D16F4() != 0) {
                    fn_80365320(fn_804D16F4());
                }
                mUnk9760 = 1;
                atn::SE::Play("SE_UICOM_001", 1.0f, 0, -1);
                SetState(3);
            } else {
                if (fn_804D16F4() != 0) {
                    fn_80365320(fn_804D16F4());
                }
                atn::SE::Play("SE_UICOM_002", 1.0f, 0, -1);
                DeleteTask();
            }
        } else if (atn::Pad::GetInstance()->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
            if (fn_804D16F4() != 0) {
                fn_80365320(fn_804D16F4());
            }
            atn::SE::Play("SE_UICOM_002", 1.0f, 0, -1);
            DeleteTask();
        }
        break;
    case 3:
        fn_80505DD4(this);
        mUnk9770 = MapTask::SetTask(this, "titlle_white.map");
        mUnk9770->SetTaskPause(1);
        mUnk2B58.VFunc01(lbl_80887598);
        mUnk2B60.VFunc01(lbl_8088759C);
        mUnk2B68.VFunc01(lbl_808875A0);
        mUnk2B50.VFunc01(lbl_80887594);
        mCallbacks.mUnk00 = 0;
        // Both buttons of the controller or Z of the keyboard: without the friends.
        if ((fn_804D0140(6) && fn_804D0140(5)) || fn_804D00DC('Z')) {
            mCallbacks.mUnk00 = 1;
        }
        if (mUnk9760 != 0) {
            mCallbacks.mUnk00 = 1;
            mUnk9760 = 0;
        }
        mCallbacks.mUnk04 = 0;
        mCallbacks.mUnk08 = fn_804EE044;
        mCallbacks.mUnk0C = fn_804ED76C;
        mCallbacks.mUnk10 = fn_804EDB10;
        mCallbacks.mUnk14 = fn_804EDCD0;
        mCallbacks.mUnk18 = fn_804F7ECC;
        mCallbacks.mUnk1C = fn_804F7EF4;
        mCallbacks.mUnk20 = fn_804F7F1C;
        mCallbacks.mUnk24 = fn_804F7F38;
        fn_8050CF20(fn_804D1698()->GetNetThread(), &mCallbacks, 1);
        mState = 4;
        break;
    case 4:
        fn_8046ECDC(atn::Loader::GetInstance(), 0);
        if (fn_804D1698()->GetNetThread()->GetUnk324() == 1) {
            mState = 5;
            SetUnk99BC(0);
            SetUnk50C(0);
            atn::net::Manager::UserData* list = fn_804D1698()->GetUserData();
            list->SetExp(list->GetSetting()->mExp);
            fn_804D605C();
        }
        break;
    case 5: {
        bool ready = true;
        if (mUnk2B58.IsLoading() || mUnk2B60.IsLoading() || mUnk2B68.IsLoading() || mUnk2B50.IsLoading()) {
            ready = false;
        }
        if (!IsChildTaskAllQueried()) {
            ready = false;
        }
        if (ready) {
            unsigned int size = mUnk2B60.GetSize();
            fn_805061CC(&mItemTable, mUnk2B60.GetBuffer(), size);
            size = mUnk2B68.GetSize();
            fn_80506D98(&mMessages, mUnk2B68.GetBuffer(), size);
            size = mUnk2B50.GetSize();
            fn_80507314(&mLevelTable, mUnk2B50.GetBuffer(), size);
            mUnk2B58.Release();
            mUnk2B60.Release();
            mUnk2B68.Release();
            mUnk2B50.Release();
            mState = 7;
            if (wcslen(fn_804D1698()->GetUserData()->GetName())) {
                fn_804AF520(fn_804D16D0(), 2);
            } else {
                fn_804AF520(fn_804D16D0(), 5);
            }
            fn_804D16D0()->fn_804D60F0(15);
            mUnk9770->SetTaskPause(0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk9968, 0, 1);
            if (mSaveLoad->GetSaveFile() != 0) {
                if (mSaveLoad->GetSaveFile()->GetItems()->GetItem(0) != 0) {
                    mUnk550 = mSaveLoad->GetSaveFile()->GetItems()->GetItem(0)->mUnkA0;
                }
                fn_803BE590(mSaveLoad->GetSaveFile());
            }
            if (mCallbacks.mUnk00 != 0) {
                fn_804D1698()->GetUserData()->fn_8050EAEC();
                fn_804F7EF4(fn_804D1698()->GetUserData()->fn_804D6024(), FRIEND_LIST_SAVE_SIZE);
            }
            if (GameBgm::GetInstance() != 0) {
                GameBgm::GetInstance()->ChangeBgm(1352, 0.7f, 0, 1, 0);
            }
        }
        fn_8046ECDC(atn::Loader::GetInstance(), 0);
        break;
    }
    case 7:
        if (fn_804D16D0()->GetUnkBC() == 7) {
            SetState(8);
        } else if (fn_804D16D0()->IsUnkBC14()) {
            fn_804D0304(atn::RenderConfig::GetInstance(), atn::Color(0.0f, 0.0f, 0.0f, 1.0f));
            DeleteTask();
        }
        break;
    case 8:
        fn_80509A9C(fn_804D1698());
        mState = 9;
        mUnk976C = 0;
        break;
    case 9:
        if (fn_804D1698()->IsConnected() && !mUnk2B58.IsLoading() && !mUnk2B60.IsLoading()) {
            mState = STATE_MENU;
            mUnk53C = 0;
            fn_804D1698()->SetUnkC(0);
            fn_804AF520(fn_804D16D0(), 9);
        }
        break;
    case STATE_MENU:
        mUnk53C = 0;
        fn_804D1698()->SetUnkC(1);
        fn_8050A638(fn_804D1698(), 0);
        break;
    case 11: {
        mUnk53C = 0;
        fn_804D1698()->SetUnkC(1);
        fn_8050A638(fn_804D1698(), 0);
        for (int i = 0; i < sizeof(mUnk9A74) / sizeof(mUnk9A74[0]); i++) {
            mUnk9A74[i] = 0;
        }
        for (int i = 0; i < sizeof(mLoadSequences) / sizeof(mLoadSequences[0]); i++) {
            mLoadSequences[i] = -1;
        }
        for (int i = 0; i < sizeof(mSyncFlags) / sizeof(mSyncFlags[0]); i++) {
            mSyncFlags[i] = -1;
        }
        for (int i = 0; i < sizeof(mUnk9A34) / sizeof(mUnk9A34[0]); i++) {
            mUnk9A34[i] = -1;
        }
        bool joined = false;
        if (fn_804D1698()->fn_804D616C()) {
            joined = true;
        } else if (fn_804D1698()->IsOnline() == 1 && fn_804D1698()->GetMyId() == 0) {
            joined = true;
            fn_8050CF94(fn_804D1698()->GetNetThread());
        }
        bool leave = false;
        bool friends = false;
        if (joined == true) {
            mPlayers.resize(fn_804D1698()->GetUnk264());
            fn_804DF314();
            fn_804FB66C();
            SetUnk5B0(0);
            leave = true;
            unsigned char id = fn_804D1698()->GetMyId();
            if (id >= mPlayers.size()) {
                fn_804FB474(158, 9);
            } else {
                mPlayers[id].mId = id;
                mPlayers[id].mValid = 1;
                mPlayers[id].mUnk0D0_40000000 = 1;
                mPlayers[id].mUnkD53 = 0;
                mState = STATE_LOBBY;
                fn_800F7F90()->mUnk9978[1] = PLAYER_ID_NONE;
                mUnk544 = 0;
                if (fn_804D1698()->GetUnk25C() == 1) {
                    fn_804DC35C();
                    if (fn_804D1698()->IsOnline() == 1) {
                        fn_8050BDC8(fn_804D1698());
                    }
                    fn_804AF520(fn_804D16D0(), 13);
                } else if (fn_804D16D0()->GetUnkBC() == 12) {
                    fn_804AF520(fn_804D16D0(), 13);
                }
                mFrame = 0;
            }
        } else if (--mUnk99EC <= 0) {
            if ((fn_804D1698()->GetNetThread()->GetUnk328() == 8 ||
                 fn_804D1698()->GetNetThread()->GetUnk324() == 1) &&
                atn::Pad::GetInstance()->Press(atn::Pad::PORT_0, atn::Pad::KEY_5) && !fn_804D1698()->GetUnkC0()) {
                if (fn_804D1698()->GetUnk25C() == 1) {
                    fn_800F7F90()->fn_804DC454(0);
                }
                fn_8050CF94(fn_804D1698()->GetNetThread());
                if (fn_800F7F90()->fn_804EAA54() == 1) {
                    friends = true;
                } else {
                    fn_804AF520(fn_804D16D0(), 10);
                }
                fn_804D16D0()->fn_804D6018();
                atn::SE::Play("SE_UICOM_002", 1.0f, 0, -1);
                fn_804DBD0C(0);
                mState = STATE_MENU;
                leave = true;
            }
        }
        if (leave && fn_804D1698()->GetUnk25C() == 1) {
            if (friends) {
                fn_804BA350(fn_804D5FBC(), 1);
            } else {
                fn_804BA350(fn_804D5FBC(), 9);
            }
        }
        break;
    }
    case STATE_LOBBY: {
        PlayerInfo* player = fn_804EB874();
        if (player != 0) {
            if (mUnk548 != mMode540) {
                fn_804DC35C();
            }
            if (fn_804D1698()->GetUnk25C() == 1) {
                unsigned char hostId = fn_804D1698()->GetHostId();
                if (fn_800F7F90()->mUnk9978[1] != PLAYER_ID_NONE && !fn_804D1698()->IsOnline()) {
                    if (hostId != mUnk9978[1] || fn_804D1698()->IsHost(player->mId) == 1) {
                        fn_804FB474(160, 9);
                        break;
                    }
                }
                mUnk9978[1] = hostId;
            }
            if (mFrame % mLobbyUpdateTimer == 1 || fn_804D1698()->GetUnkC8() == 13) {
                if (player != 0) {
                    if (fn_804D1698()->IsHost(player->mId) == 1) {
                        fn_804D8250(player, 2);
                    } else {
                        fn_804FAA80(0, player);
                    }
                }
                for (unsigned int i = 0; i < mPlayers.size(); i++) {
                    PlayerInfo* host = &mPlayers[i];
                    if (host->mValid && fn_804D1698()->IsHost(host->mId)) {
                        mRule.mUnk59C = host->mId;
                        break;
                    }
                }
            }
            if (fn_804D1698()->GetUnkC8() == 13) {
                if (fn_804D5FC4() != 0) {
                    if (fn_804D5FC4()->fn_804D62E8()) {
                        mState = 14;
                        mUnk99A0 = 120;
                        fn_804DC454(3);
                        break;
                    }
                    fn_804D5FC4()->SetMapDecided(1);
                }
            } else if (fn_804D1698()->IsHost(player->mId) == 1) {
                int num = fn_804D1698()->GetMemberNum();
                if (num != mState.mUnk08) {
                    if (num <= 1) {
                        if (!fn_804D1698()->fn_804D634C() && fn_804D5FC4() != 0 && fn_804D5FC4()->GetState() >= 7) {
                            fn_804FB474(158, 9);
                        }
                        mState.mUnk0C = -1;
                    } else if (mState.mUnk08 < num) {
                        mState.mUnk0C = 3629;
                        mState.mUnk0E = 0;
                        fn_804FC0D8(0);
                    }
                    if (fn_804D1698()->IsOnline() == 1) {
                        fn_804DC454(1);
                    }
                }
                mState.mUnk08 = num;
            }
            if (fn_804D5FC4() != 0) {
                int time = mState.mUnk0C;
                if (time != -1) {
                    fn_804D5FC4()->fn_804C2268(time / 30);
                }
            }
            if (!fn_804D1698()->fn_804D6360() && ((fn_804D5FC4() != 0 && fn_804D5FC4()->fn_804C2F9C()) ||
                                                  (mState.mUnk0C >= 0 && mState.mUnk0C < 900))) {
                mUnk53C = 1;
            } else {
                mUnk53C = 0;
            }
            if (fn_804D1698()->IsHost(player->mId) == 1 && fn_804D1698()->GetUnk25C() == 1) {
                int screen = fn_804D5FC4() != 0 ? fn_804D5FC4()->GetState() : 0;
                if (screen != 8 && screen != 9 && fn_804D1698()->IsOnline() == 1) {
                    fn_804DC378(mUnk53C == 1 ? 5 : 1);
                }
            }
            int locked = mUnk53C;
            if (locked) {
                fn_804D1698()->SetUnkC(locked);
                fn_8050A638(fn_804D1698(), mUnk53C);
            } else {
                fn_804D1698()->SetUnkC(1);
                fn_8050A638(fn_804D1698(), 0);
            }
            if (mState.mUnk0C > 0) {
                lbl_8087F614 = 1;
                if (fn_800F7F90()->fn_804EB1B0() == 1 && !fn_804D1698()->fn_804D6360()) {
                    if (mState.mUnk0E > 0) {
                        mState.mUnk0E--;
                    } else {
                        fn_804FC0D8(0);
                        mState.mUnk0C--;
                    }
                }
                if (mState.mUnk0C < 900) {
                    int state = fn_804D5FDC()->GetState();
                    if (state != 4 && state != 5) {
                        fn_804D5FDC()->fn_804CDE1C(4);
                    }
                }
            } else if (mState.mUnk0C == 0) {
                if (fn_800F7F90()->fn_804EB1B0() && lbl_8087F614 == 1) {
                    if (fn_804D5FC4()->GetState() < 6) {
                        fn_804D5FC4()->fn_804BC628(6);
                    }
                    lbl_8087F614 = 0;
                }
                if (--mUnk975C <= 0) {
                    fn_804FB474(158, 9);
                }
            }
        }
        mUnk99E8 = 0;
        mUnk548 = mMode540;
        fn_804E9364();
        fn_804FB554();
        break;
    }
    case 14:
        if (fn_804D5FC4() != 0) {
            fn_804D5FC4()->GetFade()->SetHold(fn_804D5FC4()->GetFade()->GetHold() + 1);
        }
        fn_804DA2D4(1);
        fn_804E9364();
        fn_804D8614();
        mState = 15;
        if (GameBgm::GetInstance() != 0) {
            GameBgm::GetInstance()->ChangeBgm(7003, 1.0f, 10, 1, 0);
        }
        break;
    case 15:
        if (fn_804D5FC4() != 0) {
            fn_804D5FC4()->GetFade()->SetHold(fn_804D5FC4()->GetFade()->GetHold() + 1);
        }
        fn_804DA2D4(1);
        fn_804E9364();
        if (mUnk9A74[0] == 1) {
            fn_804D8914();
            mState = 16;
        } else {
            fn_804D87B4();
        }
        break;
    case 16:
        if (fn_804D5FC4() != 0) {
            fn_804D5FC4()->GetFade()->SetHold(fn_804D5FC4()->GetFade()->GetHold() + 1);
        }
        fn_804DA2D4(1);
        fn_804E9364();
        if (mUnk9A74[1] == 1) {
            fn_804D97F4();
            mState = 17;
        } else {
            fn_804D90E4();
        }
        break;
    case 17:
        if (fn_804D5FC4() != 0) {
            fn_804D5FC4()->GetFade()->SetHold(fn_804D5FC4()->GetFade()->GetHold() + 1);
        }
        fn_804DA2D4(1);
        fn_804E9364();
        if (mUnk9A74[2] == 1) {
            unsigned char id = fn_804D1698()->GetMyId();
            if (fn_804D1698()->IsHost(id)) {
                SetUnk99B8(300);
                fn_804E67A0();
            }
            mState = 13;
        } else {
            fn_804D9970();
        }
        break;
    case 13:
        if (fn_804D5FC4() != 0) {
            fn_804D5FC4()->GetFade()->SetHold(fn_804D5FC4()->GetFade()->GetHold() + 1);
        }
        if (fn_804DA2D4(0) == 1) {
            fn_8046ECDC(atn::Loader::GetInstance(), 0);
        }
        fn_804E9364();
        if (mRule.mUnk5AC != 0) {
            mState = 18;
            if (atn::EffectManager::GetInstance() != 0) {
                atn::EffectManager::GetInstance()->GroupClear(this, 0, 0);
                atn::EffectManager::GetInstance()->DeleteTask();
            }
        } else if (IsUnk99B8Over() == 1) {
            fn_804FB474(158, 9);
        }
        break;
    case 18: {
        fn_804E9364();
        PlayerInfo* player = fn_804EB874();
        if (fn_804DA2D4(0) == 1 && atn::EffectManager::GetInstance() == 0) {
            if (!fn_804DE888()) {
                fn_804FB474(159, 22);
                break;
            }
            if (mState.GetState() != STATE_ERROR) {
                mState = 19;
                fn_804AF520(fn_804D16D0(), 21);
                SetUnk99B8(1800);
            }
        }
        if (player->mSetting.mChara == -1) {
            fn_804FB474(158, 9);
        }
        break;
    }
    case 19:
        fn_8046ECDC(atn::Loader::GetInstance(), 0);
        fn_804E9364();
        if (!fn_804DF408()) {
            PlayerInfo* own = fn_804EB874();
            if (own != 0) {
                own->mChara = PlayerManager::GetInstance()->fn_8000DCF4();
                own->mChara->fn_804D63AC(1);
                own->mLoaded = 1;
            }
            mUnk608 = -1;
            for (unsigned int i = 0; i < mPlayers.size(); i++) {
                PlayerInfo* player = &mPlayers[i];
                if (player->mValid == 1) {
                    fn_804EAA88(player->mChara, 1, 0);
                    if (player->mEquip0.mUnk04_8000) {
                        if (GetMode() != GAME_MODE_RAID && player->mChara->GetParam() != 0) {
                            for (int j = 0; j < 4; j++) {
                                if (player->mChara->GetParam()->mUnkD8[j] > 0) {
                                    ArmsParam* arms = fn_80206B14(player->mChara->GetParam()->mUnkD4[j],
                                                                  player->mChara->GetParam()->mUnkD8[j]);
                                    player->mChara->fn_80266FA4()[j]->SetParam(arms);
                                }
                            }
                            for (int j = 0; j < 5; j++) {
                                if (player->mChara->GetParam()->mUnk108[j] >= 0 && player->mChara->GetUnk680(j) != 0) {
                                    EquipParam* equip = db::GetEquipParam(j, player->mChara->GetParam()->mUnk108[j]);
                                    player->mChara->GetUnk680(j)->SetParam(equip);
                                }
                            }
                        }
                        player->mChara->GetStatus()->SetUnk231(player->mEquip0.mUnk04_3FC0);
                    }
                }
            }
            if (mGameTask != 0) {
                fn_8037EF30(&mGameTask->GetCamera(), 1, 1, -1.0f);
            }
            if (GameBgm::GetInstance() != 0) {
                if (mMode540 != GAME_MODE_RAID) {
                    GameBgm::GetInstance()->ChangeBgm(102, 0.7f, 0, 1, 0);
                } else if (mRule.mUnk560 == 1) {
                    GameBgm::GetInstance()->ChangeBgm(201, 0.7f, 0, 1, 0);
                } else {
                    GameBgm::GetInstance()->ChangeBgm(2221, 0.7f, 0, 1, 0);
                }
            }
            if (fn_804D640C() != 0) {
                fn_804D640C()->SetTaskPause(0);
            }
            mState = 26;
            FuncPacketBase packet(0x1010);
            fn_804D1698();
            fn_8050E098(getCryptInstance(), -1, 0x1010, 0, 1);
        } else if (IsUnk99B8Over() == 1) {
            fn_804FB474(158, 9);
        } else if (mGameTask != 0 && mGameTask->IsQueriedTask()) {
            mGameTask->fn_80373118();
        }
        break;
    case 26:
        fn_8046ECDC(atn::Loader::GetInstance(), 0);
        fn_804AF520(fn_804D16D0(), 15);
        fn_804E9364();
        fn_804E651C();
        if (IsUnk99B8Over() == 1) {
            fn_804FB474(158, 9);
        } else if (fn_804EB5DC()) {
            PlayerInfo* player = fn_804EB874();
            if (!fn_804D1698()->IsHost(player->mId)) {
                fn_804D1698();
                fn_8050E098(getCryptInstance(), fn_804D1698()->GetHostId(), 0x1044, 0, 1);
                fn_804D1698();
                fn_8050DDE0(getCryptInstance(), fn_804D1698()->GetHostId(), 1);
            }
            SetUnk99B8(900);
            mState = 27;
        }
        break;
    case 27: {
        fn_8046ECDC(atn::Loader::GetInstance(), 0);
        fn_804E9364();
        if (IsUnk99B8Over() == 1) {
            fn_804FB474(158, 9);
            break;
        }
        PlayerInfo* player = fn_804EB874();
        if (fn_804D1698()->IsHost(player->mId) == 1) {
            int ready = 0;
            int num = 0;
            for (unsigned int i = 0; i < mPlayers.size(); i++) {
                if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId && !fn_804EB3D0(i)) {
                    num++;
                    if (mUnk9A34[mPlayers[i].mId] == 1) {
                        ready++;
                    }
                }
            }
            if (num == ready) {
                mState = 29;
                fn_804AF520(fn_804D16D0(), 16);
                fn_804D16D8()->SetTaskPause(0);
                fn_804B50C0(fn_804D16D8(), 1);
                fn_804B6204(fn_804D16D8(), mRule.mUnk564);
                fn_804D1698();
                fn_8050E098(getCryptInstance(), -1, 0x1045, 0, 1);
                fn_804D1698();
                fn_8050DDE0(getCryptInstance(), -1, 1);
            }
        }
        break;
    }
    case 29:
        fn_804E9364();
        if (mUnk558 >= 50) {
            mState = 28;
            mUnk558 = 0;
            fn_804DA350();
        } else {
            mUnk558++;
        }
        break;
    case 28: {
        fn_804E9364();
        for (int i = 0; i < sizeof(mLoadSequences) / sizeof(mLoadSequences[0]); i++) {
            mLoadSequences[i] = 0;
        }
        for (int i = 0; i < sizeof(mSyncFlags) / sizeof(mSyncFlags[0]); i++) {
            mSyncFlags[i] = 0;
        }
        mStartTime = fn_804CF194();
        mUnk534 = 0;
        mState = STATE_PLAY;
        mUnk544 = mMode540;
        fn_8050F8C8(fn_804D1698()->GetUserData(), 1);
        fn_804D1698()->GetUserData()->fn_8050EAEC();
        fn_804F7EF4(fn_804D1698()->GetUserData()->fn_804D6024(), FRIEND_LIST_SAVE_SIZE);
        fn_804D00B8(251, 2);
        fn_804E9C68();
        PlayerInfo* own = fn_804EB874();
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            PlayerInfo* player = &mPlayers[i];
            if (player->mValid == 1 && player->mChara != 0) {
                int power = fn_804D6424();
                player->mChara->GetStatus()->mUnk224 = power;
                if (mUnk604 != 0) {
                    int level = player->mChara->GetStatus()->mUnkE8.mUnk78;
                    switch (mMode540) {
                    case GAME_MODE_RAID:
                        player->mChara->GetStatus()->mGrowth.mUnk08 = 80 - level;
                        break;
                    case GAME_MODE_PLAYER:
                    case GAME_MODE_TEAM:
                        player->mChara->GetStatus()->mGrowth.mUnk08 = 60 - level;
                        break;
                    }
                    const atn::net::Manager::Player* console =
                        ((const ManagerMP*)fn_804D1698())->GetPlayer(player->mId);
                    if (console != 0 && !fn_804EB3D0(i)) {
                        player->mUnk004 = *player->mChara->GetIdTable();
                        player->mUnk004.mName = console->mName;
                        player->mUnk004.mShortName = console->mName;
                        player->mChara->SetIdTable(&player->mUnk004);
                    }
                    const CharaParam* own = player->mChara->GetParam();
                    if (own != 0 && own->mUnkC8 >= 0) {
                        char name[256];
                        sprintf(name, "%s", player->mChara->GetIdTable()->mParamName);
                        int length = strlen(name);
                        if (mMode540 == GAME_MODE_TEAM) {
                            name[length - 3] += 1;
                        } else if (mMode540 == GAME_MODE_PLAYER) {
                            name[length - 3] += 2;
                        }
                        const CharaParam* param = db::GetCharaParam(name);
                        if (param != 0) {
                            player->mChara->fn_8017A300(param);
                        }
                    }
                    for (int j = 0; j < 4; j++) {
                        player->mChara->GetStatus()->SetSkillPack(j, player->mChara->GetParam()->mUnkE8[j]);
                    }
                    player->mChara->GetStatus()->CalcNakedParam();
                    player->mChara->GetStatus()->CalcBaseParam();
                    player->mChara->GetStatus()->ResetHpMp();
                }
                player->mChara->GetAIData()->mUnkC0 = 1;
                player->mChara->GetAIData()->mUnkB4 = 0;
                ((BattleCharaTask*)player->mChara)->SetUnk14A8_04(0);
                player->mChara->SetUnkF14(player->mTeam);
                if (player->mSetting.mChara == 12 || player->mSetting.mChara == 21) {
                    GameScene* scene = mGameTask->GetScene();
                    if (scene != 0) {
                        const atn::SimpleArray<gs::AiArea>& entries = scene->GetUnkF4();
                        for (unsigned int j = 0; j < entries.size(); j++) {
                            const gs::AiArea& entry = entries[j];
                            if (entry.mUnk2C != 0 && ((player->mTeam == 1 && entry.mUnk24 > 50) ||
                                                      (player->mTeam == 2 && entry.mUnk24 < 50))) {
                                player->mChara->GetAIData()->mUnkB8 = entry.mUnk24;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (GetMode() == GAME_MODE_RAID && mGameTask != 0 && mGameTask->GetCurrentMap() != 0 &&
            mGameTask->GetCurrentMap()->GetMapSubId() == 6) {
            fn_804DA4A4(1);
        }
        if (GetMode() == GAME_MODE_RAID && mGameTask != 0 && mGameTask->GetCurrentMap() != 0 &&
            mGameTask->GetCurrentMap()->GetMapSubId() == 7) {
            fn_8050E61C(4);
        } else {
            fn_8050E61C(3);
        }
        if (own != 0 && own->mChara != 0) {
            own->mChara->fn_804D63AC(0);
        }
        for (int i = 0; i < (int)mEntries.size(); i++) {
            ListEntry* entry = &mEntries[i];
            if (entry->mChara != 0) {
                if (entry->mChara->GetParam()->mUnkC8 >= 0) {
                    int level = 56;
                    entry->mChara->GetStatus()->mGrowth.mUnk08 = level;
                }
                entry->mChara->GetStatus()->CalcNakedParam();
                entry->mChara->GetStatus()->CalcBaseParam();
                entry->mChara->GetStatus()->ResetHpMp();
                entry->mChara->GetAIData()->mUnkC0 = 1;
                entry->mChara->GetAIData()->mUnkB4 = 0;
                entry->mChara->ChangeArms(0, 0, 0);
                if (!entry->mChara->IsFreezeTask()) {
                    entry->mChara->fn_8016E4C4(1);
                }
            }
        }
        mUnk604 = 0;
        mRule.mUnk5AC = 0;
        mUnk9A77 = 0;
        fn_804E9364();
        if (fn_804D1698()->IsHost(own->mId) != 1) {
            FuncPacket<SequenceData> packet(0x1046);
            SequenceData* data = packet.GetData();
            data->mSequence = own->GetNextSequence();
            fn_804D1698();
            fn_8050E098(getCryptInstance(), fn_804D1698()->GetHostId(), 0x1046, data, 1);
            fn_800F7F90()->fn_804F5A9C(own->mId, 150, data->mSequence);
            mUnk9A78 = fn_804CF194();
            mUnk9A80 = data->mSequence;
        }
        break;
    }
    case STATE_PLAY: {
        fn_804E9364();
        PlayerInfo* player = fn_804EB874();
        // The clock of the host: half of the time until the answer came is subtracted.
        if (mUnk9A77 == 0 && player != 0 && fn_804D1698()->IsHost(player->mId) != 1) {
            int state = fn_800F7F90()->fn_804F5E3C(mUnk9A80);
            if (state == PendingMessage::UNKNOWN || state == PendingMessage::FAILED) {
                fn_800F7F90()->fn_804F5CA0(mUnk9A80);
            } else if (state == PendingMessage::ANSWERED) {
                s64 now = fn_804CF194();
                s64 delay = (now - mUnk9A78) / 2;
                mStartTime = now - (*(s64*)fn_804F5B0C(mUnk9A80) + delay);
                fn_800F7F90()->fn_804F5CA0(mUnk9A80);
                mUnk9A77 = 1;
            }
        }
        switch (GetUnk50C()) {
        case 0:
            if (mGameTask != 0) {
                mGameTask->SetLocalFlag(255, fn_804DB3B8() * 30);
            }
            if (GetMode() != GAME_MODE_RAID && IsLastMinute() && GameBgm::GetInstance() != 0 && mUnk9768 == 0) {
                GameBgm::GetInstance()->ChangeBgm(2232, 1.0f, 15, 1, 0);
                fn_804DA490(6);
                mUnk9768 = 1;
            }
            if (PlayerManager::GetInstance() != 0 && fn_804FB96C(PlayerManager::GetInstance()->fn_8000DCF4())) {
                mUnk99F3 = 1;
            }
            break;
        case 1:
            if (fn_8036635C() != 0 && !fn_8036635C()->IsFreezeTask()) {
                fn_8036635C()->FreezeTask();
            }
            if (!player->mPlayEnd) {
                fn_804EA8BC(0);
                fn_804D00B8(251, 3);
                mUnk99A0 = 900;
                SetUnk99B8(300);
            } else if (IsUnk99B8Over() == 1) {
                SetUnk50C(3);
            } else {
                int ready = 0;
                int num = 0;
                for (unsigned int i = 0; i < mPlayers.size(); i++) {
                    if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId && !fn_804EB3D0(i)) {
                        num++;
                        if (mLoadSequences[i] == 1) {
                            ready++;
                        }
                    }
                }
                if (num == ready) {
                    if (fn_804D1698()->IsHost(player->mId) != 1) {
                        fn_804D1698();
                        fn_8050E098(getCryptInstance(), fn_804D1698()->GetHostId(), 0x1042, 0, 1);
                        fn_804D1698();
                        fn_8050DDE0(getCryptInstance(), fn_804D1698()->GetHostId(), 1);
                    }
                    SetUnk50C(2);
                    SetUnk99B8(300);
                }
            }
            break;
        case 2:
            if (IsUnk99B8Over() == 1) {
                SetUnk50C(3);
            } else if (fn_804D1698()->IsHost(player->mId) == 1) {
                int ready = 0;
                int num = 0;
                for (unsigned int i = 0; i < mPlayers.size(); i++) {
                    if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId && !fn_804EB3D0(i)) {
                        num++;
                        if (mSyncFlags[i] == 1) {
                            ready++;
                        }
                    }
                }
                if (num == ready) {
                    FuncPacket<ScoreData> packet(0x1043);
                    ScoreData* data = packet.GetData();
                    for (int i = 0; i < 8; i++) {
                        PlayerInfo* other = GetPlayer(i);
                        if (other != 0 && other->mValid == 1) {
                            data->mScores[i] = other->mScore.GetScore();
                        } else {
                            data->mScores[i] = 0;
                        }
                    }
                    data->mResult = mResult.mUnk00;
                    fn_804D1698();
                    fn_8050E098(getCryptInstance(), -1, 0x1043, data, 1);
                    fn_804D1698();
                    fn_8050DDE0(getCryptInstance(), -1, 1);
                    SetUnk50C(3);
                }
            }
            break;
        case 3:
            fn_8050F8C8(fn_804D1698()->GetUserData(), 0);
            mUnk997C = 0;
            mUnk9980 = 0;
            if (mMode540 == GAME_MODE_PLAYER || mMode540 == GAME_MODE_TEAM) {
                mUnk997C = 1;
                SetUnk50C(4);
                fn_804D5FD4()->SetUnk104(1);
                mUnk99A0 = 900;
            } else if (mMode540 == GAME_MODE_RAID) {
                mUnk997C = 1;
                SetUnk50C(4);
                fn_804D5FD4()->SetUnk104(1);
                mUnk99A0 = 450;
                fn_804B50C0(fn_804D16D8(), 3);
            }
            fn_804DA39C();
            if (fn_804D5FCC() != 0 && !fn_804D5FCC()->fn_804D65B0()) {
                fn_804C35F0(fn_804D5FCC(), 3);
            }
            SetUnk99B8(150);
            break;
        case 4:
            if (IsUnk99B8Over() == 1) {
                if (mUnk9980 == 0) {
                    mUnk9980 = 1;
                    if (mUnk997C == 1) {
                        fn_804E4490();
                    } else {
                        fn_804D1698()->GetUserData()->fn_8050EAEC();
                        fn_804F7EF4(fn_804D1698()->GetUserData()->fn_804D6024(), FRIEND_LIST_SAVE_SIZE);
                    }
                    if (GameBgm::GetInstance() != 0) {
                        if (mResult.mUnk04 == 0 || mResult.mUnk04 == 3) {
                            GameBgm::GetInstance()->ChangeBgm(2251, 0.8f, 15, 1, 0);
                        } else if (mResult.mUnk04 == 1 || mResult.mUnk04 == 4) {
                            GameBgm::GetInstance()->ChangeBgm(1013, 0.8f, 15, 1, 0);
                        } else {
                            GameBgm::GetInstance()->ChangeBgm(502, 0.8f, 15, 1, 8700);
                        }
                    }
                    fn_804C5E1C(fn_804D5FD4());
                    fn_804C6888(fn_804D5FD4(), mUnk99A0 / 30 + 1);
                }
                SetUnk50C(5);
            }
            break;
        case 5:
            fn_800F7F90()->mUnk999C = 0;
            if (fn_804C8204(fn_804D5FD4()) == 1) {
                int screen = fn_804D5FD4()->GetUnkE4();
                mUnk99A0--;
                fn_804C6888(fn_804D5FD4(), mUnk99A0 / 30 + 1);
                if (mUnk99A0 < 750) {
                    if (screen != 7 && (screen == 5 || screen == 6)) {
                        fn_804D5FD4()->SetUnk104(0);
                        bool next = false;
                        if (atn::Pad::GetInstance()->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                            next = true;
                        } else if (mUnk99A0 < 450) {
                            next = true;
                        }
                        if (next == true) {
                            mUnk99A0 = 450;
                            fn_804C5E9C(fn_804D5FD4(), 7);
                            fn_804D5FD4()->SetUnk104(1);
                        }
                    } else if (mUnk99A0 < 360) {
                        if ((fn_804D5FCC() == 0 || fn_804D5FCC()->fn_804D65B0()) && screen != 6 && screen != 5 &&
                            (mUnk99A0 <= 0 ||
                             atn::Pad::GetInstance()->Press(atn::Pad::PORT_0, atn::Pad::KEY_4))) {
                            MatchResult* result = GetResult();
                            if (result->mUnk9688 != 0) {
                                SetUnk50C(6);
                                fn_804D9BF8(result->mUnk9680, result->mUnk968C, result->mUnk9690);
                                fn_804C5E9C(fn_804D5FD4(), 8);
                                fn_804C7C34(fn_804D5FD4(), result->mUnk9680, -1, 0);
                            } else {
                                SetUnk50C(7);
                                fn_804E49A8();
                                fn_804C5E9C(fn_804D5FD4(), 9);
                            }
                        }
                        fn_804D5FD4()->SetUnk104(0);
                    }
                }
            }
            break;
        case 6:
            if (fn_804D5FD4()->fn_804D65CC() == 1) {
                SetUnk50C(7);
                fn_804E49A8();
                fn_804C5E9C(fn_804D5FD4(), 9);
            }
            break;
        case 7:
            if (!fn_8050284C(mSaveLoad)) {
                int screen = fn_804D5FD4()->GetUnkE4();
                if (screen == 9) {
                    fn_804C5E9C(fn_804D5FD4(), 10);
                } else if (screen == 12) {
                    mState = 31;
                    mUnk99E8 = 1;
                    SetUnk50C(0);
                    if (fn_804D5FD4() != 0) {
                        fn_804D5FD4()->DeleteTask();
                    }
                }
            }
            break;
        }
        fn_804E5BC8();
        fn_804FB554();
        break;
    }
    case 31:
        mState = 33;
        fn_804B50C0(fn_804D16D8(), 4);
        fn_804B691C(fn_804D16D8());
        fn_804D16D8()->SetTaskPause(1);
        break;
    case 33:
        if (mUnk9974 != 0) {
            mUnk9974->DeleteTask();
            mUnk9974 = 0;
        }
        fn_80509C8C(fn_804D1698());
        if (mUnk99E8 == 0) {
            fn_804DF120(true);
        } else {
            fn_804DF120(false);
        }
        if (mMode540 == GAME_MODE_RAID) {
            fn_804EA60C(-1, 0);
        }
        fn_804D0164();
        if (mUnk99E8 == 0) {
            fn_804DBD0C(0);
        }
        mState = 34;
        break;
    case 34:
        if (atn::EffectManager::GetInstance() == 0 && !mUnk9968.IsLoading()) {
            fn_80239798(this, 576, 1152, 8, 384);
            atn::EffectManager::GetInstance()->fn_800F7FA8(this, 0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk9968, 0, 1);
            int nextState;
            if (mUnk99E8 == 0) {
                fn_804DC454(0);
                fn_804AF520(fn_804D16D0(), 9);
                fn_804D16D0()->fn_804D6018();
                fn_804D16D0()->fn_804D60F0(15);
                nextState = STATE_MENU;
            } else {
                nextState = STATE_LOBBY;
                SetUnk50C(0);
                fn_804DC35C();
                fn_804D16D0()->fn_804D6018();
                fn_804D16D0()->fn_804D60F0(15);
                for (int i = 0; i < sizeof(mUnk9A74) / sizeof(mUnk9A74[0]); i++) {
                    mUnk9A74[i] = 0;
                }
                for (int i = 0; i < sizeof(mLoadSequences) / sizeof(mLoadSequences[0]); i++) {
                    mLoadSequences[i] = -1;
                }
                for (int i = 0; i < sizeof(mSyncFlags) / sizeof(mSyncFlags[0]); i++) {
                    mSyncFlags[i] = -1;
                }
                for (int i = 0; i < sizeof(mUnk9A34) / sizeof(mUnk9A34[0]); i++) {
                    mUnk9A34[i] = -1;
                }
                for (int i = 0; i < (int)mPlayers.size(); i++) {
                    mPlayers[i].mReady = 0;
                    mPlayers[i].mUnkD53 = 0;
                    if (fn_804EB3D0(i) == 1) {
                        mPlayers[i].fn_804D1F70();
                    }
                    mPlayers[i].mUnk0D0_00000C00 = 2;
                    if (GetMode() == GAME_MODE_TEAM && !fn_804D1698()->GetUnk25C()) {
                        mPlayers[i].mTeam = 0;
                    }
                }
                PlayerInfo* player = fn_804EB874();
                player->mTeam = player->mPrevTeam;
                player->mSetting.mChara = player->mPrevChara;
                if (!fn_804EB1B0()) {
                    fn_804FA94C(player->mPrevChara, 0);
                    fn_804FAB44(player->mTeam, player, 0, 1);
                }
                memset(mSlotIds, 0, sizeof(mSlotIds));
                memset(mSlotCharas, PLAYER_ID_NONE, sizeof(mSlotCharas));
                fn_8050A3D4(fn_804D1698(), 0);
                fn_804AF520(fn_804D16D0(), 13);
            }
            mCamera.SetPosition(atn::Vector3(0.0f, -99500.0f, 0.0f));
            mCamera.SetTarget(atn::Vector3(0.0f, -99500.0f, 10.0f));
            mCamera.SetAngleOfView(atn::math::DegreeToRadian(60.0f));
            if (GameBgm::GetInstance() != 0) {
                GameBgm::GetInstance()->ChangeBgm(1352, 0.7f, 15, 1, 0);
            }
            if ((mUnk99F0 == 0 || mUnk99F1 == 0 || mUnk99F2 == 0) && fn_804EAFD4() > 1) {
                fn_804FB474(157, 22);
                if (fn_804D16D0() != 0) {
                    fn_804D16D0()->SetUnkE8(4);
                }
            } else if (mUnk99F3 != 0) {
                fn_804FB474(159, 22);
                if (fn_804D16D0() != 0) {
                    fn_804D16D0()->SetUnkE8(4);
                }
            } else {
                mState = nextState;
            }
        }
        fn_804E9364();
        break;
    case 35:
        if (fn_8050C844(fn_804D6684(), 3) == 1) {
            atn::net::Manager::UserData* list = fn_804D1698()->GetUserData();
            const atn::net::Manager::UserSetting* record = list->GetSetting();
            const wchar_t* name = list->GetName();
            fn_8050CCD4(fn_804D6684(), 0, record->mExp, name, 32);
        } else {
            fn_804D6684()->SetUnk00(5);
        }
        mState = 36;
        break;
    case 36:
        if (fn_804D6684()->GetUnk00() == 5) {
            mState = 37;
        }
        break;
    case 37:
        mState = 39;
        if (fn_804D16D0() != 0) {
            if (fn_804D16D0()->GetUnkC8() == 0) {
                mState = 39;
            } else if (fn_804D16D0()->GetUnkC8() == 2) {
                mState = 40;
            } else {
                mState = 38;
            }
        }
        break;
    case 38:
    case 39:
    case 40:
        if (mState == 38) {
            fn_8050C89C(fn_804D6684(), mUnk974C, 30, 0, fn_804F60E4);
        } else if (mState == 40) {
            fn_8050CB28(fn_804D6684(), mUnk974C, 65, 0, fn_804F60E4);
        } else {
            fn_8050C9D8(fn_804D6684(), mUnk974C, 30, 0, fn_804F60E4);
        }
        mState = 41;
        break;
    case 41:
        if (fn_804D6684()->GetUnk00() == 8) {
            mState = 42;
            fn_804AF520(fn_804D16D0(), 18);
        }
        break;
    }

    if (mUnk976C != 0 && !fn_804D6650()) {
        mUnk976C = 0;
        fn_804FB474(230, 22);
    }
    if (!mUnk2B70.fn_800CB58C()) {
        mUnk2B70.Stop(0, 0);
    }
    if (mFrame % 300 == 0 && GameBgm::GetInstance() != 0 && !GameBgm::GetInstance()->GetNumber()) {
        if ((mState.GetState() >= 7 && mState.GetState() <= 11) ||
            (mState.GetState() == STATE_LOBBY && (fn_804D5FC4() == 0 || fn_804D5FC4()->GetState() < 7)) ||
            (mState.GetState() >= 35 && mState.GetState() <= 42)) {
            GameBgm::GetInstance()->ChangeBgm(1352, 0.7f, 30, 1, 0);
        } else if (mState.GetState() == STATE_PLAY && GetMode() != GAME_MODE_RAID) {
            if (!GetUnk50C()) {
                if (mUnk9768 == 0) {
                    GameBgm::GetInstance()->ChangeBgm(102, 0.7f, 30, 1, 0);
                } else {
                    GameBgm::GetInstance()->ChangeBgm(2232, 1.0f, 30, 1, 0);
                }
            } else if (GetUnk50C() == 5) {
                if (mResult.mUnk04 == 0 || mResult.mUnk04 == 3) {
                    GameBgm::GetInstance()->ChangeBgm(2251, 0.8f, 30, 1, 0);
                } else if (mResult.mUnk04 == 1 || mResult.mUnk04 == 4) {
                    GameBgm::GetInstance()->ChangeBgm(1013, 0.8f, 30, 1, 0);
                } else {
                    GameBgm::GetInstance()->ChangeBgm(502, 0.8f, 30, 1, 8700);
                }
            }
        }
    }
    mFrame++;
}

void Manager2::fn_804D8614() {
    fn_8050DE38(getCryptInstance());
    PlayerInfo* player = fn_804EB874();
    if (fn_804EB1B0() == 1) {
        fn_804D8250(player, 1);
    } else {
        mUnk99B8 = 300;
    }
}

void Manager2::fn_804D87B4() {
    if (fn_804EB1B0() == 1) {
        mUnk9A74[0] = 1;
    } else if (mUnk99B8 <= 0) {
        fn_804FB474(158, 9);
    }
}

// Reads a piece of the equipment from the save file and sends it.
inline void SendEquip(SaveFile* save, EquipBase& equip, int chara, int slot, EquipData* data) {
    bool found = fn_803BD0FC(&save->mEquip, data, chara, slot);
    if (found) {
        found &= fn_803BAE54(&save->mItems, data, chara, slot);
    }
    if (found) {
        equip = data->mBase;
        fn_8050E098(getCryptInstance(), -1, 0x1009, data, 1);
    }
}

inline void SendWeapon(SaveFile* save, PlayerInfo* player, int chara, int slot, WeaponData* data) {
    if (fn_803BD22C(&save->mEquip, data, chara, slot)) {
        player->mWeapon[slot] = data->mWeapon;
        fn_8050E098(getCryptInstance(), -1, 0x100A, data, 1);
    }
}

void Manager2::fn_804D8914() {
    PlayerInfo* player = lbl_8087F610->fn_804EB874();
    if (lbl_8087F610->mSaveLoad != 0) {
        SaveFile* save = lbl_8087F610->mSaveLoad->mUnk48;
        if (save != 0) {
            int chara = 700000 + player->mSetting.mChara;
            FuncPacket<EquipData> equip(0x1009);
            EquipData* equipData = equip.GetData();
            SendEquip(save, player->mEquip0, chara, 0, equipData);
            SendEquip(save, player->mEquip1, chara, 1, equipData);
            SendEquip(save, player->mEquip2, chara, 2, equipData);
            SendEquip(save, player->mEquip3, chara, 3, equipData);
            FuncPacket<WeaponData> weapon(0x100A);
            WeaponData* weaponData = weapon.GetData();
            SendWeapon(save, player, chara, 0, weaponData);
            SendWeapon(save, player, chara, 1, weaponData);
        }
    }
    FuncPacket<SequenceData> packet(0x1041);
    SequenceData* data = packet.GetData();
    for (unsigned int i = 0; i < mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId) {
            data->mSequence = player->GetNextSequence();
            mLoadSequences[mPlayers[i].mId] = data->mSequence;
            fn_8050E098(getCryptInstance(), mPlayers[i].mId, 0x1041, data, 1);
            lbl_8087F610->fn_804F5A9C(mPlayers[i].mId, 300, mLoadSequences[mPlayers[i].mId]);
        }
    }
    fn_8050DDE0(getCryptInstance(), -1, 1);
}

void Manager2::fn_804D90E4() {
    int done = 0;
    int num = 0;
    PlayerInfo* player = fn_804EB874();
    for (unsigned int i = 0; i < mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId) {
            num++;
            unsigned char id = mPlayers[i].mId;
            if (mLoadSequences[id] >= 0) {
                int state = lbl_8087F610->fn_804F5E3C(mLoadSequences[id]);
                if (state == PendingMessage::UNKNOWN) {
                    mLoadSequences[id] = -3;
                    fn_804FB474(158, 9);
                } else if (state == PendingMessage::FAILED) {
                    lbl_8087F610->fn_804F5CA0(mLoadSequences[id]);
                    mLoadSequences[id] = -3;
                    fn_804FB474(158, 9);
                } else if (state == PendingMessage::ANSWERED) {
                    lbl_8087F610->fn_804F5CA0(mLoadSequences[id]);
                    mLoadSequences[id] = -2;
                }
            }
            if (mLoadSequences[id] == -2) {
                done++;
            }
        }
    }
    if (num == done) {
        mUnk9A74[1] = 1;
    }
}

void Manager2::fn_804D97F4() {
    if (fn_804EB1B0() == 1) {
        mUnk99B8 = 300;
    } else {
        fn_8050E098(getCryptInstance(), lbl_8087F628->GetHostId(), 0x1042, 0, 1);
        fn_8050DDE0(getCryptInstance(), lbl_8087F628->GetHostId(), 1);
    }
}

void Manager2::fn_804D9970() {
    PlayerInfo* player = fn_804EB874();
    if (fn_804EB1B0() == 1) {
        if (mUnk99B8 <= 0) {
            fn_804FB474(158, 9);
        } else {
            int done = 0;
            int num = 0;
            for (unsigned int i = 0; i < mPlayers.size(); i++) {
                if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId) {
                    num++;
                    if (mSyncFlags[mPlayers[i].mId] == 1) {
                        done++;
                    }
                }
            }
            if (num == done) {
                mUnk9A74[2] = 1;
            }
        }
    } else {
        mUnk9A74[2] = 1;
    }
}

int Manager2::fn_804D9BF8(int a, int b, int c) {
    mUnk348 = a;
    mUnk34C = b;
    mUnk350 = c;
    mUnk99A0 = 90;
    return 1;
}

unsigned int Manager2::fn_804D9C18(PlayerInfo* player, int) {
    for (unsigned int i = 0; i < mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1 && player->mId != mPlayers[i].mId) {
            unsigned char id = mPlayers[i].mId;
            if (mLobbySequences[id] >= 0) {
                int state = lbl_8087F610->fn_804F5E3C(mLobbySequences[id]);
                if (state == PendingMessage::UNKNOWN) {
                    mLobbySequences[id] = -3;
                    fn_804FB474(158, 9);
                } else if (state == PendingMessage::FAILED) {
                    lbl_8087F610->fn_804F5CA0(mLobbySequences[id]);
                    mLobbySequences[id] = -3;
                    fn_804FB474(158, 9);
                } else {
                    bool answered = false;
                    if (state == PendingMessage::ANSWERED) {
                        answered = true;
                    } else if (lbl_8087F628->GetMemberNum() <= 1) {
                        answered = true;
                    }
                    if (answered == true) {
                        lbl_8087F610->fn_804F5CA0(mLobbySequences[id]);
                        mLobbySequences[id] = -2;
                    }
                }
            }
        }
    }
    return 1;
}

bool Manager2::fn_804DA2D4(int a) {
    if (--mUnk99A0 < 0) {
        mUnk99A0 = 0;
        if (a == 0) {
            return 1;
        }
    }
    if (lbl_8087F5C4 != 0) {
        lbl_8087F5C4->fn_804C2260(mUnk99A0);
    }
    return mUnk99A0 == 0;
}

void Manager2::fn_804DA350() {
    if (mMode540 != GAME_MODE_RAID) {
        atn::SE::Play(lbl_808875AC, 1.0f, 0, -1);
    }
}

void Manager2::fn_804DA39C() {
    if (mMode540 != GAME_MODE_RAID) {
        if (GameVoice::instance_ != 0) {
            GameVoice::instance_->fn_803EBAC8(15, 0);
        }
        mUnk2B74.Stop(15, 0);
    }
}

void Manager2::fn_804DA3F8() {
    mUnk2B78.Stop(15, 0);
    mUnk2B78 = atn::SE::Play(lbl_807910A8[rand() & 1], 1.0f, 0, -1);
    mUnk2B78.FadeIn(45);
}

void fn_804DA47C() {
    if (lbl_8087F5A8 != 0) {
        fn_804B691C(lbl_8087F5A8);
    }
}

void Manager2::fn_804DA490(int no) {
    if (lbl_8087F5A8 != 0) {
        fn_804B67E4(lbl_8087F5A8, no);
    }
}

void Manager2::fn_804DA4A4(int a) {
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = &mPlayers[i];
        if (player->mValid && player->mChara != 0 && lbl_8087F610->fn_804EB4B0(player)) {
            CharaTask* chara = player->mChara;
            if (chara != fn_804DD3F4()) {
                if (a != 0) {
                    player->mChara->fn_8017ABD4(rand() % 2 == 0 ? 10213 : 10214);
                    AIManager::Instance()->fn_800183E0(player->mChara, player->mChara, 0, 0);
                } else {
                    chara->fn_8017ABD4(0);
                    AIManager::Instance()->fn_80018608(player->mChara, 0);
                }
            }
        }
    }
}

// Gives an item at the end of a match, a better one for a better place.
void Manager2::fn_804DA694() {
    if (GameUI::instance_ != 0 && Inventory::instance_ != 0) {
        if (fn_804EB874() == 0) {
            return;
        }
        fn_804DF4BC();
        int place = fn_804E4B48(fn_804EB874());
        int item = 0;
        int num = 0;
        if (!IsLastMinute()) {
            if (0 <= place && place < 2) {
                Inventory::instance_->fn_80444020(7801, 0, -1, 0, 1, &item, &num, 0);
            }
            if (2 <= place && place < 4) {
                Inventory::instance_->fn_80444020(7802, 0, -1, 0, 1, &item, &num, 0);
            } else if (place == 4) {
                Inventory::instance_->fn_80444020(7803, 0, -1, 0, 1, &item, &num, 0);
            } else if (place >= 5) {
                Inventory::instance_->fn_80444020(7804, 0, -1, 0, 1, &item, &num, 0);
            }
        } else {
            if (0 <= place && place < 2) {
                Inventory::instance_->fn_80444020(7805, 0, -1, 0, 1, &item, &num, 0);
            }
            if (2 <= place && place < 4) {
                Inventory::instance_->fn_80444020(7806, 0, -1, 0, 1, &item, &num, 0);
            } else if (place == 4) {
                Inventory::instance_->fn_80444020(7807, 0, -1, 0, 1, &item, &num, 0);
            } else if (place >= 5) {
                Inventory::instance_->fn_80444020(7808, 0, -1, 0, 1, &item, &num, 0);
            }
        }
        if (item > 0 && num > 0) {
            atn::SE::Play("SE_UICOM_008", 1.0f, 0, -1);
            fn_803E5E64(GameUI::instance_, item, num, 1);
        }
        if (mMode540 == GAME_MODE_TEAM) {
            if (GetTeamNum(GetMyTeam()) < GetTeamNum(GetOtherTeam())) {
                int score = GetTeamScore(GetMyTeam());
                if (GetTeamScore(GetOtherTeam()) - score >= 40) {
                    Inventory::instance_->fn_80444020(7203, 0, -1, 0, 0, 0, 0, 0);
                    Inventory::instance_->fn_80444020(7206, 0, -1, 0, 0, 0, 0, 0);
                }
            }
        }
    }
}

// Adds to the score of a character and shows it if it is the own one.
void Manager2::fn_804DB1C8(CharaTask* chara, int score) {
    if (mUnk50C != 0) {
        return;
    }
    PlayerInfo* player = fn_804EB7C8(chara);
    if (player != 0 && player->mChara != 0) {
        PlayerScore old = player->mScore;
        player->mScore.Add(score);
        if (mMode540 != GAME_MODE_RAID && player == fn_804EB874()) {
            PlayerScore now = player->mScore;
            if (old.mScore != now.mScore) {
                PopupTask* popup = lbl_8087F8A8;
                if (popup != 0) {
                    fn_8054D798(popup, 8, L"", player->mChara->vfunc20(), now.mScore - old.mScore, 0, 1, 0, 0, 0, 1, -1,
                                -1);
                }
            }
        }
    }
}

int Manager2::fn_804DB3B8() {
    return (OSGetTime() - mStartTime) / OS_TIME_SPEED;
}

int Manager2::fn_804DB40C() {
    if (mRule.mUnk564 >= 0) {
        return mRule.mUnk564 - fn_804DB3B8();
    }
    return -1;
}

// Starts the search for other players with the same rules.
int Manager2::fn_804DB478() {
    atn::net::Manager::UserData* list = lbl_8087F628->GetUserData();
    lbl_8087F628->ClearKeys();
    lbl_8087F628->SetKey(0, fn_8050F8B4(list, 0), mMode540, 0);
    lbl_8087F628->SetKey(1, fn_8050F8B4(list, 1), mMatchGroup, 0);
    lbl_8087F628->SetKey(2, fn_8050F8B4(list, 2), mUnk550, 1);
    lbl_8087F628->SetKey(3, fn_8050F8B4(list, 3), list->mUnk1E8, 1);
    int result = fn_80509B24(lbl_8087F628, 0, 0);
    SetState(STATE_MENU);
    return result;
}

int Manager2::fn_804DBD0C(int a) {
    if (a == 0 || a == 2) {
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            mPlayers[i].fn_804D1F70();
        }
        memset(mSlotIds, 0, sizeof(mSlotIds));
        memset(mSlotCharas, 0, sizeof(mSlotCharas));
        if (mState.mState > STATE_MENU) {
            SetState(STATE_MENU);
        }
    }
    if (a == 3) {
        return fn_80509DA4(lbl_8087F628);
    }
    if (a == 0 || a == 1) {
        return fn_80509CB0(lbl_8087F628);
    }
    return 1;
}

// Splits the status text of a friend.
int Manager2::fn_804DBE28(char* text, char** fields) {
    char* start = text;
    for (int i = 0; i < FIELD_NUM_OF; i++) {
        char* end;
        if (i == FIELD_NUM_OF - 1) {
            end = start + strlen(start);
        } else {
            end = strstr(text, ",");
            if (end == 0) {
                return 0;
            }
        }
        if (text == end) {
            fields[i] = 0;
        } else {
            fields[i] = text;
        }
        *end = 0;
        text = end + 1;
    }
    return 1;
}

int Manager2::fn_804DBECC(int no, char* text, char** fields, int* state) {
    atn::net::Manager::UserData list = *lbl_8087F628->GetUserData();
    if (fn_8050F85C(&list, no, text, state)) {
        return fn_804DBE28(text, fields);
    }
    return 0;
}

const char* GetStatusText(int status) {
    if (status < 0 || status >= sizeof(lbl_80791190) / sizeof(lbl_80791190[0])) {
        return 0;
    }
    return lbl_80791190[status];
}

const char* GetMatchModeText(int mode) {
    if (mode >= 3) {
        return 0;
    }
    if (mode < 0) {
        return "9";
    }
    return lbl_807911A8[mode];
}

inline const char* Manager2::GetModeText() {
    int mode = mMode540;
    switch (mode) {
    default:
        return 0;
    case GAME_MODE_PLAYER:
    case GAME_MODE_TEAM:
    case GAME_MODE_RAID:
        break;
    }
    if (lbl_8087F628->GetUnk25C() != 1) {
        mode = -1;
    }
    return GetMatchModeText(mode);
}

// Status of a friend, -1 if a match with him is not possible.
int Manager2::fn_804DC118(int no) {
    char text[256];
    char* fields[FIELD_NUM_OF];
    int state;
    if (!fn_804DBECC(no, text, fields, &state)) {
        return -1;
    }
    if (state == 0) {
        return -1;
    }
    const char* own = GetModeText();
    const char* mode = fields[FIELD_MODE];
    if (strcmp(mode, "9") == 0 || strcmp(own, "9") == 0) {
        return -1;
    }
    if (strcmp(mode, lbl_807911A8[GAME_MODE_RAID]) == 0) {
        if (strcmp(mode, own) != 0) {
            return -1;
        }
    } else if (strcmp(mode, lbl_807911A8[GAME_MODE_PLAYER]) == 0 || strcmp(mode, lbl_807911A8[GAME_MODE_TEAM]) == 0) {
        if (strcmp(own, lbl_807911A8[GAME_MODE_PLAYER]) != 0 && strcmp(own, lbl_807911A8[GAME_MODE_TEAM]) != 0) {
            return -1;
        }
    }
    const char* status = fields[FIELD_STATUS];
    if (strcmp(status, lbl_80791190[1]) == 0) {
        return 1;
    }
    if (strcmp(status, lbl_80791190[2]) == 0) {
        return 2;
    }
    if (strcmp(status, lbl_80791190[3]) == 0) {
        return 3;
    }
    if (strcmp(status, lbl_80791190[4]) == 0) {
        return 4;
    }
    return strcmp(status, lbl_80791190[5]) == 0 ? 5 : -1;
}

int Manager2::fn_804DC35C() {
    int status = 2;
    if (lbl_8087F628->IsOnline() == 1) {
        status = 1;
    }
    return fn_804DC454(status);
}

int Manager2::fn_804DC378(int status) {
    if (!lbl_8087F628->IsOnline()) {
        return 0;
    }
    char text[256];
    char* fields[FIELD_NUM_OF];
    fn_806ABEE0(text);
    if (!fn_804DBE28(text, fields)) {
        return 0;
    }
    if (status == 1) {
        if (strcmp(fields[FIELD_STATUS], lbl_80791190[1]) != 0) {
            fn_804DC454(1);
        }
    } else if (status == 5) {
        if (strcmp(fields[FIELD_STATUS], lbl_80791190[5]) != 0) {
            fn_804DC454(5);
        }
    }
    return 1;
}

// Sends the own status to the friends.
int Manager2::fn_804DC454(int status) {
    if (mState.mState == -1) {
        return 0;
    }
    const char* statusText = GetStatusText(status);
    const char* modeText = GetModeText();
    atn::net::Manager::UserData* list = lbl_8087F628->GetUserData();
    char name[17];
    char num[8];
    char max[8];
    char key[32];
    char text[256];
    fn_8006F420(atn::Font::instance_, name, list->mName, sizeof(name));
    fn_800DC97C(lbl_8087F628->GetMemberNum(), num, 10);
    fn_800DC97C(6, max, 10);
    fn_8006F420(atn::Font::instance_, key, fn_8050F468(list).c_str(), fn_8050F468(list).size() * sizeof(wchar_t));
    sprintf(text, "%s,%s,%s,%s,%s,%s", statusText != 0 ? statusText : "", modeText != 0 ? modeText : "", name, num, max,
            key);
    return fn_806ABE70(text);
}

bool Manager2::fn_804DC688() {
    if (mState.mState == -1) {
        return 0;
    }
    atn::net::Manager::UserData* list = lbl_8087F628->GetUserData();
    char name[17];
    char key[32];
    char text[256];
    if (mUnk9750 != 139) {
        fn_8006F420(atn::Font::instance_, name, list->mName, sizeof(name));
    } else {
        name[0] = 0;
    }
    fn_8006F420(atn::Font::instance_, key, fn_8050F468(list).c_str(), fn_8050F468(list).size() * sizeof(wchar_t));
    sprintf(text, "%s,%s,%s,%s,%s,%s", lbl_80791190[0], "9", name, "", "", key);
    return fn_806ABE70(text) != 0;
}

int Manager2::fn_804DC7C4(int no) {
    char text[256];
    char* fields[FIELD_NUM_OF];
    if (!fn_804DBECC(no, text, fields, 0) || fields[FIELD_NUM] == 0) {
        return 0;
    }
    return atoi(fields[FIELD_NUM]);
}

int Manager2::fn_804DC810(int no) {
    char text[256];
    char* fields[FIELD_NUM_OF];
    if (!fn_804DBECC(no, text, fields, 0) || fields[FIELD_MAX] == 0) {
        return 0;
    }
    return atoi(fields[FIELD_MAX]);
}

// Whether the status text of a friend has the key that we know.
inline bool Manager2::CheckFriendKey(int no) {
    char text[256];
    char* fields[FIELD_NUM_OF];
    if (!fn_804DBECC(no, text, fields, 0) || fields[FIELD_KEY] == 0) {
        return false;
    }
    u64 friendKey = fn_8050F768(lbl_8087F628->GetUserData(), no);
    char key[24];
    fn_8006F420(atn::Font::instance_, key, fn_8050F474(friendKey).c_str(),
                fn_8050F474(friendKey).size() * sizeof(wchar_t));
    return strcmp(key, fields[FIELD_KEY]) == 0;
}

// Takes over the names that the friends have now.
void Manager2::fn_804DC85C() {
    atn::net::Manager::UserData* list = lbl_8087F628->GetUserData();
    bool changed = false;
    for (int i = fn_8050F5AC(list, 0); i != -1; i = fn_8050F668(list, 0)) {
        if (CheckFriendKey(i) == true) {
            char text[256];
            char* fields[FIELD_NUM_OF];
            int state;
            if (fn_804DBECC(i, text, fields, &state)) {
                wchar_t name[256];
                atn::Font::instance_->ConvertUnicode(name, fields[FIELD_NAME], sizeof(name) / sizeof(name[0]));
                if (wcscmp(name, fn_8050F728(list, i)) != 0) {
                    fn_8050F738(list, i, name);
                    changed = true;
                }
            }
        }
    }
    if (changed) {
        lbl_8087F628->GetUserData()->fn_8050EAEC();
        if (lbl_8087F610->mSaveLoad != 0) {
            fn_80502874(lbl_8087F610->mSaveLoad, 1, list, 0x9F0);
        }
    }
}

int Manager2::fn_804DCA50() {
    return 0;
}

// Random number below num.
inline int GetRandom(int num) {
    return (int)(num * (rand() / 32767.0f));
}

// Number of players of each team.
inline void CountTeams(int* counts) {
    memset(counts, 0, 3 * sizeof(int));
    for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
        PlayerInfo* player = lbl_8087F610->GetPlayer(i);
        if (player->mValid == 1) {
            counts[player->mTeam]++;
        }
    }
}

// Adds the computer players and sends them to the others.
void Manager2::fn_804DCA58() {
    int consoleNum = lbl_8087F628->GetMemberNum();
    int num;
    switch (mMode540) {
    case GAME_MODE_RAID:
        num = 7;
        break;
    case GAME_MODE_TEAM:
        num = 8;
        break;
    case GAME_MODE_PLAYER:
        num = 6;
        break;
    }
    num -= consoleNum;
    if (num > mRule.mUnk5A4) {
        num = mRule.mUnk5A4;
    }
    memset(mSlotIds, 0, sizeof(mSlotIds));
    memset(mSlotCharas, PLAYER_ID_NONE, sizeof(mSlotCharas));
    memset(mSlotTeams, 0, sizeof(mSlotTeams));
    FuncPacket<SlotData> packet(0x1034);
    SlotData* data = packet.GetData();
    int healerNum1 = 0;
    int healerNum0 = 0;
    if (num > 0) {
        int teamNum[3];
        memset(teamNum, 0, sizeof(teamNum));
        for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
            PlayerInfo* player = lbl_8087F610->GetPlayer(i);
            if (player->mValid == 1) {
                teamNum[player->mTeam]++;
            }
        }
        for (int i = 0; i < num; i++) {
            bool second;
            if (teamNum[1] < teamNum[2]) {
                second = true;
            } else if (teamNum[1] > teamNum[2]) {
                second = false;
            } else {
                second = GetRandom(2) != 0;
            }
            unsigned int team;
            if (mMode540 == GAME_MODE_TEAM) {
                if (second == true) {
                    teamNum[1]++;
                    team = 2;
                    mSlotTeams[i] = 1;
                } else {
                    teamNum[2]++;
                    team = 1;
                    mSlotTeams[i] = 2;
                }
                if (lbl_8087F628->GetUnkC215() == 1 && lbl_8087F628->GetUnkC218() == 1) {
                    team = fn_804DD15C(0)->mTeam;
                }
            } else {
                team = 2;
                mSlotTeams[i] = 2;
            }
            bool found = false;
            for (int j = 0; j < consoleNum; j++) {
                unsigned char id = lbl_8087F628->GetMemberId(j);
                PlayerInfo* player = fn_804DD15C(id);
                if (player != 0 && player->mTeam == team) {
                    bool used = false;
                    for (int k = 0; k < 8; k++) {
                        if ((mSlotIds[k] & 0xF0) != 0 && (mSlotIds[k] & 0xF) == id) {
                            used = true;
                            break;
                        }
                    }
                    if (!used) {
                        found = true;
                        mSlotIds[i] = ((i + 1) << 4) | id;
                        break;
                    }
                }
            }
            if (!found) {
                unsigned char counts[8];
                memset(counts, 0, sizeof(counts));
                for (int j = 0; j < 8; j++) {
                    if ((mSlotIds[j] & 0xF0) != 0) {
                        int id = mSlotIds[j] & 0xF;
                        if (fn_804DD15C(id)->mTeam == team) {
                            counts[id]++;
                        }
                    }
                }
                int least = 255;
                int console = -1;
                for (int j = 0; j < 8; j++) {
                    if (counts[j] != 0 && least > counts[j]) {
                        least = counts[j];
                        console = j;
                    }
                }
                mSlotIds[i] = ((i + 1) << 4) | console;
            }
            int healer = 0;
            if (mMode540 != GAME_MODE_PLAYER) {
                if (second == true) {
                    if (healerNum1 == 0) {
                        healer = 1;
                        healerNum1++;
                    }
                } else if (healerNum0 == 0) {
                    healer = 1;
                    healerNum0++;
                }
            }
            if (mRule.mUnk5B0 == 0) {
                healer = 0;
            }
            mSlotCharas[i] = fn_804DD578(mSlotIds[i], healer);
        }
    }
    memcpy(data->mIds, mSlotIds, sizeof(mSlotIds));
    memcpy(data->mCharas, mSlotCharas, sizeof(mSlotCharas));
    fn_8050E098(getCryptInstance(), -1, 0x1034, data, 1);
}

PlayerInfo* Manager2::fn_804DD15C(unsigned int id) {
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1 && mPlayers[i].mId == id) {
            return &mPlayers[i];
        }
    }
    return 0;
}

// Number of the team as the menus show it.
int Manager2::fn_804DD1AC(int id) {
    PlayerInfo* player = fn_804DD15C(id & 0xF);
    if (mMode540 == GAME_MODE_TEAM) {
        if (lbl_8087F628->GetUnkC215() == 1 && lbl_8087F628->GetUnkC218() == 1) {
            for (int i = 0; i < 8; i++) {
                if (id == mSlotIds[i]) {
                    return mSlotTeams[i];
                }
            }
        } else {
            int number = 1;
            if (player->mTeam == 1) {
                number = 2;
            }
            return number;
        }
    }
    return 2;
}

int Manager2::fn_804DD284(int mode) {
    return mode == GAME_MODE_RAID ? 21 : 12;
}

// The next character in the order of the menu, -1 after the last one.
void Manager2::fn_804DD298(int, int* chara) {
    const int* table;
    int num;
    if (mMode540 == GAME_MODE_RAID) {
        table = lbl_80759C80;
        num = sizeof(lbl_80759C80) / sizeof(lbl_80759C80[0]);
    } else {
        table = lbl_80759BD4;
        num = sizeof(lbl_80759BD4) / sizeof(lbl_80759BD4[0]);
    }
    bool found = false;
    bool done = false;
    for (int i = 0; i < num; i++) {
        if (found == true) {
            done = true;
            *chara = table[i];
            break;
        }
        if (*chara == table[i]) {
            found = true;
        }
    }
    if (!done) {
        if (found) {
            *chara = -1;
        } else {
            *chara = table[0];
        }
    }
}

// The previous one.
void Manager2::fn_804DD340(int, int* chara) {
    int num;
    const int* table;
    if (mMode540 == GAME_MODE_RAID) {
        table = lbl_80759C80;
        num = sizeof(lbl_80759C80) / sizeof(lbl_80759C80[0]);
    } else {
        table = lbl_80759BD4;
        num = sizeof(lbl_80759BD4) / sizeof(lbl_80759BD4[0]);
    }
    bool found = false;
    bool done = false;
    for (int i = num - 1; i >= 0; i--) {
        if (found == true) {
            done = true;
            *chara = table[i];
            break;
        }
        if (*chara == table[i]) {
            found = true;
        }
    }
    if (!done) {
        if (found) {
            *chara = -1;
        } else {
            *chara = table[num - 1];
        }
    }
}

// Computer player on the side of this console that can heal.
CharaTask* Manager2::fn_804DD3F4() {
    PlayerInfo* own = fn_804EB874();
    if (own == 0 || own->mChara == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < mPlayers.size(); i++) {
        PlayerInfo* player = &mPlayers[i];
        if (player->mValid && player->mChara != 0 && fn_804EB484(player) &&
            player->mChara->fn_8016F3D0(own->mChara, 1)) {
            if (player->mSetting.mChara == 12 || player->mSetting.mChara == 21) {
                return player->mChara;
            }
        }
    }
    return 0;
}

// One of the characters of a table, if possible one that nobody has.
inline int GetRandomChara(const int* table, int num) {
    int counts[22];
    for (int i = 0; i < num; i++) {
        counts[i] = 0;
        for (int j = 0; j < lbl_8087F610->GetPlayerNum(); j++) {
            PlayerInfo* player = lbl_8087F610->GetPlayer(j);
            if (player->mValid == 1 && player->mSetting.mChara == table[i]) {
                counts[i]++;
            }
        }
        for (int j = 0; j < 8; j++) {
            if (table[i] == lbl_8087F610->mSlotCharas[j]) {
                counts[i]++;
            }
        }
    }
    int freeNum = 0;
    for (int i = 0; i < num; i++) {
        if (counts[i] == 0) {
            freeNum++;
        }
    }
    if (freeNum != 0) {
        int no = GetRandom(freeNum);
        int count = 0;
        for (int i = 0; i < num; i++) {
            if (counts[i] == 0) {
                if (no == count) {
                    return table[i];
                }
                count++;
            }
        }
        return -1;
    }
    return table[GetRandom(num)];
}

// Chooses the character of a computer player.
int Manager2::fn_804DD578(int id, int healer) {
    PlayerInfo* player = fn_804DD15C(id & 0xF);
    if (player == 0) {
        return -1;
    }
    int team = player->mTeam;
    if (team != 1 && team != 2) {
        return -1;
    }
    int computer = id & 0xF0;
    if (computer != 0) {
        fn_804DD1AC(id);
    }
    int chara;
    if (!healer) {
        const int* table;
        int num;
        if (computer != 0) {
            if (mMode540 == GAME_MODE_RAID) {
                if (mRule.mUnk5B4 & 4) {
                    table = lbl_80759CA0;
                    num = sizeof(lbl_80759CA0) / sizeof(lbl_80759CA0[0]);
                } else if (mRule.mUnk5B4 & 8) {
                    table = lbl_80759CB0;
                    num = sizeof(lbl_80759CB0) / sizeof(lbl_80759CB0[0]);
                } else {
                    table = lbl_80759C80;
                    num = sizeof(lbl_80759C80) / sizeof(lbl_80759C80[0]);
                }
            } else if (mRule.mUnk5B4 & 4) {
                table = lbl_80759C28;
                num = sizeof(lbl_80759C28) / sizeof(lbl_80759C28[0]);
            } else if (mRule.mUnk5B4 & 8) {
                table = lbl_80759C68;
                num = sizeof(lbl_80759C68) / sizeof(lbl_80759C68[0]);
            } else {
                table = lbl_80759BD4;
                num = sizeof(lbl_80759BD4) / sizeof(lbl_80759BD4[0]);
            }
        } else if (mMode540 == GAME_MODE_RAID) {
            table = lbl_80759C80;
            num = sizeof(lbl_80759C80) / sizeof(lbl_80759C80[0]);
        } else {
            table = lbl_80759BD4;
            num = sizeof(lbl_80759BD4) / sizeof(lbl_80759BD4[0]);
        }
        chara = GetRandomChara(table, num);
    } else if (mMode540 == GAME_MODE_RAID) {
        chara = 21;
    } else {
        chara = GetRandom(2) != 0 ? 12 : 21;
    }
    if (computer == 0) {
        player->mSetting.mChara = chara;
    }
    return chara;
}

int Manager2::fn_804DD9D0(PlayerInfo* player, int team) {
    if (player == 0) {
        return 0;
    }
    if (player->mTeam == team) {
        return 0;
    }
    player->mTeam = team;
    return team;
}

// Puts the players into the teams, in a random order.
void Manager2::fn_804DDA08() {
    atn::static_vector<int, 16> order;
    for (int i = 0; i < lbl_8087F628->GetMemberNum(); i++) {
        order.push_back(i);
    }
    for (int i = 0; i < (int)order.size(); i++) {
        int other = rand() % (i + 1);
        int no = order[i];
        order[i] = order[other];
        order[other] = no;
    }
    for (int i = 0; i < (int)order.size(); i++) {
        PlayerInfo* player = fn_804DD15C(lbl_8087F628->GetMemberId(order[i]));
        if (player != 0) {
            if (mMode540 == GAME_MODE_TEAM) {
                int teamNum[3];
                CountTeams(teamNum);
                if (player->mTeam == 0) {
                    bool first;
                    if (teamNum[2] < teamNum[1]) {
                        first = false;
                    } else if (teamNum[1] < teamNum[2]) {
                        first = true;
                    } else {
                        first = GetRandom(2) != 0;
                    }
                    if (first == true) {
                        teamNum[1]++;
                        player->mTeam = 1;
                    } else {
                        teamNum[2]++;
                        player->mTeam = 2;
                    }
                }
            } else {
                player->mTeam = 2;
            }
        }
    }
}

void Manager2::fn_804DDD54() {
    if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) {
        fn_8050E098(getCryptInstance(), -1, 0x1047, 0, 1);
        fn_8050DDE0(getCryptInstance(), -1, 1);
    }
}

int Manager2::fn_804DDE38(int) {
    if (fn_804EB1B0() == 1) {
        fn_804E9364();
        PlayerInfo* player = fn_804EB874();
        if (!fn_804DE564(0, 0)) {
            return 0;
        }
        player->mUnk0D0_00000C00 = 0;
        fn_804D8250(player, 2);
        fn_8050DDE0(getCryptInstance(), -1, 1);
    }
    return 1;
}

int Manager2::fn_804DE000() {
    if (fn_804EB1B0() == 1) {
        fn_804E9364();
        PlayerInfo* own = fn_804EB874();
        for (unsigned int i = 0; i < mPlayers.size(); i++) {
            mPlayers[i].mPrevFlags = mPlayers[i].mFlags;
            mPlayers[i].mPrevChara = mPlayers[i].mSetting.mChara;
        }
        fn_804DDA08();
        for (int i = 0; i < lbl_8087F628->GetMemberNum(); i++) {
            PlayerInfo* player = fn_804DD15C(lbl_8087F628->GetMemberId(i));
            if (player != 0 && player->mValid == 1 && player->mSetting.mChara == -1) {
                fn_804DD578(player->mId, 0);
            }
        }
        fn_804DCA58();
        fn_804D8250(own, 2);
        fn_8050DDE0(getCryptInstance(), -1, 1);
    }
    return 1;
}

inline bool HasBothTeams() {
    int teamNum[3];
    CountTeams(teamNum);
    if (teamNum[1] == 0 || teamNum[2] == 0) {
        return false;
    }
    return true;
}

int Manager2::fn_804DE2FC(int type) {
    if (fn_804EB1B0() == 1) {
        if (type != 2 && type != 3 && !HasBothTeams()) {
            return 0;
        }
        fn_804EB874();
        if (!fn_804DE564(0, 0)) {
            return 0;
        }
        fn_80509B50(lbl_8087F628, 0);
    }
    return 1;
}

// Whether all other players have answered, and how many.
int Manager2::fn_804DE564(int* num, unsigned char* found) {
    if (!lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) {
        return 0;
    }
    PlayerInfo* own = fn_804EB874();
    if (own == 0) {
        return 0;
    }
    bool any = false;
    bool result = true;
    int count = 0;
    int consoleNum = lbl_8087F628->GetMemberNum();
    for (int i = 0; i < consoleNum; i++) {
        int id = lbl_8087F628->GetMemberId(i);
        if (own->mId != id) {
            PlayerInfo* player = fn_804DD15C(id);
            if (player != 0) {
                any = true;
                int answered = own->mUnkD53 & (1 << player->mId);
                if (answered == 0) {
                    result = false;
                }
                if (answered != 0) {
                    count++;
                }
            }
        }
    }
    if (num != 0) {
        *num = count;
    }
    if (found != 0) {
        *found = any;
    }
    if (result == true && count + 1 != lbl_8087F628->GetMemberNum()) {
        result = false;
    }
    return result;
}

// Creates the game and the characters of the other players.
int Manager2::fn_804DE888() {
    mGameTask = GameTask::SetTask(this, lbl_807C8B10[mMode540][mRule.mUnk560]);
    mGameTask->fn_80374964(0);
    mGameTask->fn_8037624C(0);
    mGameTask->SetLocalFlag(252, mRule.mRandom % 10);
    mGameTask->SetLocalFlag(253, mRule.mRandom / 10 % 10);
    mGameTask->SetLocalFlag(254, mRule.mRandom / 100 % 10);
    mGameTask->SetLocalFlag(255, 0);
    SetConfig::instance_->mUnk7C = 0;
    mUnk60C = 0;
    ClearResult();
    fn_804C566C(this);
    lbl_8087F5E4->SetTaskPause(1);
    mHostId = lbl_8087F628->GetHostId();
    mUnk604 = 1;
    mUnk9764 = 1;
    mUnk9768 = 0;
    for (int i = 0; i < 8; i++) {
        if (mSlotIds[i] != 0 && fn_804DD15C(mSlotIds[i] & 0xF) != 0) {
            for (int j = 0; j < (int)mPlayers.size(); j++) {
                PlayerInfo* player = GetPlayer(j);
                if (!player->mValid) {
                    player->mValid = 1;
                    player->mId = mSlotIds[i];
                    player->mSetting.mChara = (signed char)mSlotCharas[i];
                    player->mTeam = lbl_8087F610->fn_804DD1AC(mSlotIds[i]);
                    player->mUnk0D0_003FC000 = mMode540 == GAME_MODE_RAID ? 80 : 60;
                    break;
                }
            }
        }
    }
    PlayerInfo* own = fn_804EB874();
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = GetPlayer(i);
        if (player->mValid == 1) {
            player->mScore.fn_8050128C(0);
            player->mUnkE0 = 0;
            player->mUnkE4 = 0;
            player->mReady = 0;
            player->mLoaded = 0;
            player->mPlayEnd = 0;
            player->mUnk0D0_00002000 = 0;
            player->mUnk0D0_00001000 = 0;
            if (player != own && player->mChara == 0) {
                mUnk5FC = player;
                player->mChara = Chara<EnemyTask>::SetTask(lbl_8087F610, 700000 + player->mSetting.mChara);
                if (player->mTeam == 0) {
                    return 0;
                }
                if (mMode540 == GAME_MODE_TEAM) {
                    if (player->mTeam == own->mTeam) {
                        player->mChara->fn_8016DF3C(3);
                    } else {
                        player->mChara->fn_8016DF3C(2);
                    }
                } else if (mMode540 == GAME_MODE_PLAYER) {
                    player->mChara->fn_8016DF3C(2);
                } else {
                    player->mChara->fn_8016DF3C(3);
                }
                if (player->mChara == 0) {
                    return 0;
                }
                if (fn_804EB3D0(i) == 1) {
                    ((BattleCharaTask*)player->mChara)->mUnk14A8_02 = 1;
                    if ((player->mId & 0xF) == lbl_8087F628->GetMyId()) {
                        player->mChara->SetControlMode(2);
                        player->mChara->mActionMode = 0;
                        player->mChara->fn_801546F4(0, lbl_807C7030, 0.0f);
                        player->mChara->fn_8015495C(0, 1, 1, 1);
                        player->mChara->mUnk12A7_04 = 0;
                    }
                }
            }
        }
    }
    mUnk5FC = fn_804EB874();
    Popup::SetTask(this);
    lbl_8087F840->SetTaskPause(1);
    mUnk96B4.LoadRequest(lbl_808875A4);
    mUnk96C0.LoadRequest(lbl_808875A8);
    int num1 = 0;
    int num102 = 0;
    int num2 = 0;
    int num3 = 0;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = GetPlayer(i);
        if (player->mValid == 1) {
            switch (player->mSetting.mChara) {
            case 11:
            case 12:
            case 13:
                num1++;
                break;
            case 14:
            case 15:
            case 16:
                num102++;
                break;
            case 19:
            case 20:
                num2++;
                break;
            case 23:
                num3++;
                break;
            }
        }
    }
    if (num1 > 0) {
        fn_800C3094("GROUP_MP_EM001");
    }
    if (num102 > 0) {
        fn_800C3094("GROUP_MP_EM102");
    }
    if (num2 > 0) {
        fn_800C3094("GROUP_MP_EM002");
    }
    if (num3 > 0) {
        fn_800C3094("GROUP_MP_EM003");
    }
    return 1;
}

// Deletes the game and the characters.
void Manager2::fn_804DF120(bool a) {
    if (mGameTask != 0) {
        mGameTask->DeleteTask();
        mGameTask = 0;
        mEntries.clear();
        PlayerInfo* own = fn_804EB874();
        if (own != 0) {
            own->mChara = 0;
        }
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            PlayerInfo* player = GetPlayer(i);
            if (player->mChara != 0) {
                player->mChara->DeleteTask();
                player->mChara = 0;
                if (fn_804EB3D0(i) == 1) {
                    player->mValid = 0;
                    player->mTeam = 0;
                }
            }
        }
    }
    if (lbl_8087F840 != 0) {
        lbl_8087F840->DeleteTask();
    }
    mUnk96B4.Destroy();
    mUnk96C0.Destroy();
    if (a == true) {
        fn_804DF314();
    }
    fn_800C3124("GROUP_MP_EM001");
    fn_800C3124("GROUP_MP_EM102");
    fn_800C3124("GROUP_MP_EM002");
    fn_800C3124("GROUP_MP_EM003");
}

void Manager2::fn_804DF314() {
    memset(mSlotIds, 0, sizeof(mSlotIds));
    memset(mSlotCharas, PLAYER_ID_NONE, sizeof(mSlotCharas));
    for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
        PlayerInfo* player = lbl_8087F610->GetPlayer(i);
        player->mSetting.mChara = 0;
        player->mId = PLAYER_ID_NONE;
        player->mValid = 0;
        player->mUnk0D0_20000000 = 0;
        player->mPlayEnd = 1;
        player->mTeam = 0;
        player->mUnk0D0_00000C00 = 2;
        player->mMapVote = 15;
        player->mUnk0D0_40000000 = 0;
        player->mUnkD50 = -1;
        player->mUnkD4C = 0;
        if (player->mChara != 0) {
            player->mChara->mStatus.mUnk224 = 0;
        }
    }
}

// Whether something is still loading.
int Manager2::fn_804DF408() {
    if (mGameTask->IsQueriedTask() && !mUnk96B4.IsLoading() && !mUnk96C0.IsLoading()) {
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            if (mPlayers[i].mChara != 0 && !mPlayers[i].mChara->IsQueriedTask()) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

struct CompareResult {
    bool operator()(const PlayerInfo& a, const PlayerInfo& b) const { return a.mUnkD58 > b.mUnkD58; }
};

// Makes the list of the result, the best player first.
void Manager2::fn_804DF4BC() {
    mResult.mPlayers.clear();
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = GetPlayer(i);
        if (player->mValid == 1) {
            mResult.mPlayers.push_back(*player);
        }
    }
    if (mMode540 != GAME_MODE_RAID) {
        for (int i = 0; i < (int)mResult.mPlayers.size(); i++) {
            mResult.mPlayers[i].mUnkD58 = mResult.mPlayers[i].mScore.mScore;
        }
        if (mMode540 == GAME_MODE_TEAM) {
            unsigned int team = fn_804E4C60();
            for (int i = 0; i < (int)mResult.mPlayers.size(); i++) {
                if (team == mResult.mPlayers[i].mTeam) {
                    mResult.mPlayers[i].mUnkD58 += 1000;
                }
            }
        }
        std::sort(mResult.mPlayers.begin(), mResult.mPlayers.end(), CompareResult());
    }
}

// Works out the experience and the item for the own player.
void Manager2::fn_804E4490() {
    fn_804DF4BC();
    PlayerInfo* player = fn_804EB874();
    int place = fn_804E4B48(player);
    if (place == fn_804E4C38() && mMode540 != GAME_MODE_RAID) {
        place = 5;
    }
    int result;
    if (mMode540 == GAME_MODE_PLAYER) {
        if (place == 0) {
            result = 0;
        } else if (fn_804E4C38() != 0) {
            result = 1;
        } else {
            result = 2;
        }
    } else if (mMode540 == GAME_MODE_TEAM) {
        if (fn_804E4C60() != 3) {
            if (player->mTeam == fn_804E4C60()) {
                result = 0;
            } else {
                result = 1;
            }
        } else {
            result = 2;
        }
    } else {
        result = place == 0 ? 3 : 4;
    }
    atn::net::Manager::UserData* list = lbl_8087F628->GetUserData();
    mResult.mUnk04 = result;
    mResult.mRank = place;
    mResult.mUnk9670 = fn_804E4A64(player);
    mResult.mUnk967C = fn_805076FC(&mLevelTable, mMode540, mRule.mStage, mResult.mUnk9670);
    mResult.mUnk9680 = list->mSetting.mExp + mResult.mUnk967C;
    mResult.mUnk9688 = fn_80507658(&mLevelTable, list->mSetting.mExp);
    if (mResult.mUnk9688 != 0) {
        const LevelTable::Level* level = fn_805075C8(&mLevelTable, mResult.mUnk9680);
        mResult.mUnk968C = level->mUnk0C;
        mResult.mUnk9690 = level->mUnk10;
    }
    mResult.mUnk9684 = fn_805075C8(&mLevelTable, mResult.mUnk9680);
    int max = fn_80507768(&mLevelTable, mResult.mUnk9680);
    if (mResult.mUnk9680 > max) {
        int over = mResult.mUnk9680 - max;
        mResult.mUnk9680 = max;
        mResult.mUnk967C -= over;
    }
    list->mSetting.mExp += mResult.mUnk967C;
    list->mExp = list->mSetting.mExp;
    lbl_8087F628->GetUserData()->fn_8050EAEC();
    if (lbl_8087F610->mSaveLoad != 0) {
        fn_80502874(lbl_8087F610->mSaveLoad, 1, list, 0x9F0);
    }
    mResult.mUnk9674 = fn_80506560(&mItemTable, mMode540, mRule.mUnk560, place);
    mResult.mUnk9678 = 1;
    if (db::IsWeaponItemId(mResult.mUnk9674) || db::IsArmorItemId(mResult.mUnk9674)) {
        // Ten of the same piece of equipment are enough.
        if (mSaveLoad->mUnk48 != 0 && fn_803BD49C(mSaveLoad->mUnk48->GetEquipStorage(), mResult.mUnk9674) >= 10) {
            switch (mResult.mUnk9674) {
            case 0x1890D:
                mResult.mUnk9674 = 691;
                break;
            case 0x1890C:
                mResult.mUnk9674 = 650;
                break;
            case 0x1890B:
                mResult.mUnk9674 = 651;
                break;
            case 0x1890A:
                mResult.mUnk9674 = 662;
                break;
            case 0x18909:
                mResult.mUnk9674 = 661;
                break;
            default:
                mResult.mUnk9674 = 661;
                break;
            }
        }
    }
    mUnk354.resize(PLAYER_MAX);
    for (int i = 0; i < mUnk354.size(); i++) {
        mUnk354[i] = lbl_8087F628->GetPlayerData(i);
    }
    FuncPacket<ResultItemData> packet(0x1012);
    ResultItemData* data = packet.GetData();
    data->mId = player->mId;
    data->mItem = mResult.mUnk9674;
    fn_8050E098(getCryptInstance(), -1, 0x1012, data, 1);
    fn_8050DDE0(getCryptInstance(), -1, 1);
}

// Gives the item of the result to the player.
void Manager2::fn_804E49A8() {
    if (mResult.mUnk9674 > 0 && db::GetItem(mResult.mUnk9674) != 0) {
        if (mSaveLoad->mUnk48 != 0) {
            if (fn_803BD2B0(mSaveLoad->mUnk48->GetEquipStorage(), mResult.mUnk9674, mResult.mUnk9678)) {
                fn_80502730(mSaveLoad);
            }
        }
    }
}

int Manager2::fn_804E4A24() {
    bool loaded = false;
    if (mSaveLoad != 0 && mSaveLoad->mUnk48 != 0) {
        loaded = true;
    }
    if (loaded) {
        return mSaveLoad->mUnk48->mUnk04;
    }
    return 0x19640;
}

int Manager2::fn_804E4A64(const PlayerInfo* player) {
    int result;
    if (mMode540 == GAME_MODE_PLAYER) {
        if (mResult.mUnk04 == 0) {
            result = 0;
        } else if (mResult.mUnk04 == 1 && mResult.mRank == 5 && fn_804E4C38() != 0) {
            result = 2;
        } else {
            result = 1;
        }
    } else if (mMode540 == GAME_MODE_TEAM) {
        if (mResult.mUnk04 == 0) {
            result = 0;
        } else if (mResult.mUnk04 == 1) {
            result = 2;
        } else {
            result = 1;
        }
    } else {
        result = mResult.mUnk04 == 3 ? 0 : 2;
    }
    return result;
}

int Manager2::fn_804E4B48(const PlayerInfo* player) {
    int result = 0;
    if (mMode540 != GAME_MODE_RAID) {
        if (mMode540 != GAME_MODE_TEAM || fn_804E4C60() != 3) {
            int place = 0;
            int same = 0;
            for (int i = 0; i < (int)mResult.mPlayers.size(); i++) {
                const PlayerInfo& other = mResult.mPlayers[i];
                if (i > 0 && other.mUnkD58 != mResult.mPlayers[i - 1].mUnkD58) {
                    place += same;
                    same = 0;
                }
                if (other.mChara == player->mChara) {
                    result = place;
                }
                same++;
            }
        }
    } else {
        result = mResult.mUnk00 != 3;
    }
    return result;
}

// Place of the last player.
int Manager2::fn_804E4C38() {
    if (mResult.mPlayers.size() != 0) {
        return fn_804E4B48(&mResult.mPlayers[mResult.mPlayers.size() - 1]);
    }
    return -1;
}

int Manager2::fn_804E4C60() {
    if (mMode540 != GAME_MODE_PLAYER) {
        if (mMode540 == GAME_MODE_TEAM) {
            int scores[3];
            for (int i = 0; i < 3; i++) {
                int sums[3];
                memset(sums, 0, sizeof(sums));
                for (unsigned int j = 0; j < mResult.mPlayers.size(); j++) {
                    sums[mResult.mPlayers[j].mTeam] += mResult.mPlayers[j].mScore.mScore;
                }
                scores[i] = sums[i];
            }
            int best = -1;
            int team = 3;
            for (int i = 1; i < 3; i++) {
                if (scores[i] > best) {
                    team = i;
                    best = scores[i];
                }
            }
            if (team != 3 && scores[1] != scores[2]) {
                return team;
            }
        } else {
            return mResult.mUnk00 == 3 ? 2 : 1;
        }
    }
    return 3;
}

// Experience that a player gets.
int Manager2::fn_804E4D74(const PlayerInfo* player) {
    if (player != 0 && player->mUnk0D0_40000000) {
        return mResult.mUnk967C;
    }
    return fn_805076FC(&mLevelTable, mMode540, mRule.mStage, fn_804E4A64(player));
}

int Manager2::fn_804E4DD8(int, bool a) {
    if (lbl_8087F628->GetUnkC215() == 1 && lbl_8087F628->GetUnkC218() == 1) {
        return 0;
    }
    if (!fn_8050C844(lbl_8087F5A4, 3)) {
        return 0;
    }
    fn_8050C1DC(lbl_8087F5A4, lbl_8087F628->GetUserData());
    SetState(a == true ? 35 : 37);
    return 1;
}

void Manager2::fn_804E4E78() {
    fn_8050C7F4(lbl_8087F5A4);
    SetState(STATE_MENU);
}

// Shows an explanation, at most two times for each player.
inline void ShowHelp(int helpFlag, int index) {
    const unsigned int once = 1 << (index * 2);
    const unsigned int twice = 2 << (index * 2);
    atn::net::Manager::UserData* list = lbl_8087F628->GetUserData();
    if ((list->mSetting.mHelpFlags & once) == once && (list->mSetting.mHelpFlags & twice) == twice) {
        return;
    }
    if ((list->mSetting.mHelpFlags & once) != once) {
        list->mSetting.mHelpFlags |= once;
    } else if ((list->mSetting.mHelpFlags & twice) != twice) {
        list->mSetting.mHelpFlags |= twice;
    }
    if (GameTask::instance_ != 0) {
        SetConfig::instance_->mUnk7C = 1;
        GameTask::instance_->fn_803750E4(helpFlag);
        SetConfig::instance_->mUnk7C = 0;
    }
}

inline void SendProtection(const PlayerInfo* player, int on) {
    if (player != 0) {
        FuncPacket<PlayerFlagData> packet(0x103A);
        PlayerFlagData* data = packet.GetData();
        data->mId = player->mId;
        data->mOn = on;
        fn_8050E098(getCryptInstance(), -1, 0x103A, data, 1);
        fn_8050DDE0(getCryptInstance(), -1, 1);
    }
}

// Characters that have been defeated come back after some time.
void Manager2::fn_804E4EB4() {
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = GetPlayer(i);
        if (!player->mValid) {
            continue;
        }
        if (player != fn_804EB874() && lbl_8087F610->fn_804EB4B0(&mPlayers[i]) != 1) {
            continue;
        }
        if (!player->mChara->mStatus.fn_8013A16C(0x20) || player->mUnkD48 <= 0) {
            continue;
        }
        int touched = 0;
        if (player->mUnkD48 == lbl_8087F610->GetRespawnTime()) {
            if (mMode540 != GAME_MODE_RAID && player->mChara != 0 && !GetUnk5A8()) {
                player->mChara->mStatus.mUnk224 = player->mChara->mStatus.mUnkE8.mUnk98;
            }
            FuncPacket<PlayerLifeData> packet(0x103B);
            packet.GetData()->mId = player->mId;
            packet.GetData()->mDead = 1;
            packet.GetData()->mUnk02 = player->mChara == 0 ? 0 : player->mChara->mStatus.mUnk224;
            fn_8050E098(getCryptInstance(), -1, 0x103B, packet.GetData(), 1);
            player->mUnkE4++;
            int score = -5;
            if (lbl_8087F610->IsLastMinute()) {
                score = -10;
            }
            fn_804DB1C8(player->mChara, score);
            if (mMode540 == GAME_MODE_RAID && mRule.mUnk564 < 0 && player == fn_804EB874() && player->mChara != 0 &&
                player->mChara->mStatus.mUnk224 <= 0) {
                fn_804EA60C(fn_804DB3B8() + 120, 1);
                if (GameBgm::instance_ != 0) {
                    GameBgm::instance_->ChangeBgm(1341, 0.7f, 15, 1, 0);
                }
                ShowHelp(432, 0);
            }
        } else if (mMode540 == GAME_MODE_RAID) {
            for (int j = 0; j < (int)mPlayers.size(); j++) {
                PlayerInfo* other = GetPlayer(j);
                if (other->mValid && other != player && other->mChara != 0 &&
                    player->mChara->fn_8016F3D0(other->mChara, 1) &&
                    atn::fn_80051C78(player->mChara->mColliCapsule.mShape, other->mChara->mColliCapsule.mShape)) {
                    player->mUnkD48 = 0;
                    touched = 1;
                    break;
                }
            }
        }
        if (--player->mUnkD48 <= 0) {
            if (!GetUnk5A8() || player->mChara->mStatus.mUnk224 > 0) {
                player->mUnkD50 = 150;
                if (player != 0 && player->mChara != 0) {
                    player->mUnkD4C |= 0xC00;
                    CharaTask* chara = player->mChara;
                    if (chara != 0) {
                        player->mChara->fn_80178668(db::GetSkill(20417), 0, 9999, chara, 0);
                    }
                }
                SendProtection(player, 1);
                const db::Skill* skill = db::GetSkill(10001);
                DamageResult result;
                fn_8003EA3C(&result, skill, player->mChara, player->mChara, 0, &lbl_807C6B90, 0, 0);
                player->mChara->fn_8015EFAC(10);
                fn_804EAA88(player->mChara, 0, touched);
                FuncPacket<PlayerLifeData> packet(0x103B);
                packet.GetData()->mId = player->mId;
                packet.GetData()->mDead = 0;
                fn_8050E098(getCryptInstance(), -1, 0x103B, packet.GetData(), 1);
            } else if (player->mChara->mType == 0) {
                const db::Skill* skill = db::GetSkill(10001);
                DamageResult result;
                EventHookList::Instance().SetEnabled(0);
                fn_8003EA3C(&result, skill, player->mChara, player->mChara, 0, &lbl_807C6B90, 0, 0);
                EventHookList::Instance().SetEnabled(1);
                player->mChara->fn_8015EFAC(10);
                player->mChara->AddUnk54C(4);
                player->mChara->fn_8014EEC4(0);
                player->mChara->mAIData.mUnkC0 = 0;
                player->mChara->SetUnkJ(1);
                mGameTask->fn_803748E0(1);
                mGameTask->SetGlobalFlag(31, 1, 0);
                mGameTask->SetGlobalFlag(37, 1, 0);
                mGameTask->SetGlobalFlag(100, 7, 0);
                player->mChara->fn_8017C7F8(1);
                Inventory::instance_->fn_804439FC(114, 99, 0, 0, 0, 1, 1);
                Inventory::instance_->fn_804439FC(112, 99, 0, 0, 0, 1, 1);
                if (lbl_8087F610->mUnk50C == 0) {
                    ShowHelp(447, 2);
                }
            }
        }
        if (!GetUnk5A8() || player->mChara->mStatus.mUnk224 > 0) {
            fn_804EB874();
        }
    }
}

// Players that can still fight.
inline void CountLivingTeams(int* counts) {
    memset(counts, 0, 3 * sizeof(int));
    for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
        PlayerInfo* player = lbl_8087F610->GetPlayer(i);
        if (player->mValid == 1 && player->mChara != 0 && player->mChara->mStatus.mUnk224 > 0) {
            counts[player->mTeam]++;
        }
    }
}

inline int CountLivingPlayers() {
    int num = 0;
    for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
        PlayerInfo* player = lbl_8087F610->GetPlayer(i);
        if (player->mValid == 1 && player->mChara != 0 && player->mChara->mStatus.mUnk224 > 0) {
            num++;
        }
    }
    return num;
}

// Update during a match: looks for the end and shows the score.
void Manager2::fn_804E5BC8() {
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = GetPlayer(i);
        if (player != 0 && player->mUnkD50 > 0) {
            if (--player->mUnkD50 == 0) {
                if (player != 0 && player->mChara != 0) {
                    player->mUnkD4C &= ~0xC00;
                    CharaTask* chara = player->mChara;
                    if (chara != 0) {
                        player->mChara->fn_80178864(db::GetSkill(20417), chara);
                    }
                }
                if (player->mValid == 1) {
                    SendProtection(player, 0);
                }
                player->mUnkD50 = -1;
            }
        }
    }
    PlayerInfo* own = fn_804EB874();
    if (own == 0) {
        return;
    }
    if (mState.mState == STATE_PLAY && mUnk50C == 0 && mRule.mScoreLimit != -1) {
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            PlayerInfo* player = GetPlayer(i);
            if (player->mValid == 1 && player->mScore.mScore >= mRule.mScoreLimit) {
                mResult.mUnk00 = 1;
                mUnk50C = 1;
            }
        }
    }
    int time = -1;
    if (mState.mState == STATE_PLAY && mUnk50C == 0) {
        if (mRule.mUnk564 != -1) {
            time = fn_804DB40C();
            if (time <= 0) {
                time = 0;
                if (!own->mPlayEnd) {
                    mResult.mUnk00 = 1;
                    mUnk50C = 1;
                    mUnk534 = 1;
                }
            }
        }
        if (mMode540 == GAME_MODE_TEAM) {
            int teamNum[3];
            CountLivingTeams(teamNum);
            if (teamNum[2] == 0 || teamNum[1] == 0) {
                mResult.mUnk00 = 1;
                mUnk50C = 1;
            }
        } else if (mMode540 == GAME_MODE_PLAYER) {
            if (CountLivingPlayers() <= 1) {
                mResult.mUnk00 = 1;
                mUnk50C = 1;
            }
        } else if (mMode540 == GAME_MODE_RAID) {
            int lost = 1;
            int won = 1;
            for (int i = 0; i < (int)mPlayers.size(); i++) {
                PlayerInfo* player = &mPlayers[i];
                if (player->mValid && !fn_804EB484(player)) {
                    CharaTask* chara = player->mChara;
                    if (chara != 0 && !chara->mUnk12AB_02) {
                        if (!chara->mStatus.fn_8013A16C(0x20) || !chara->fn_8015EB2C() ||
                            chara->mStatus.mUnk224 > 0) {
                            lost = 0;
                            break;
                        }
                    }
                }
            }
            int phase = GameTask::instance_ != 0 ? GameTask::instance_->GetLocalFlag(251) : 0;
            if (phase == 2) {
                for (int i = 0; i < (int)mEntries.size(); i++) {
                    CharaTask* chara = mEntries[i].mChara;
                    if (chara != 0 && !chara->IsFreezeTask() && chara->mUnk12A5_40 == 1) {
                        if (!chara->mStatus.fn_8013A16C(0x20) ||
                            (!chara->mUnk12A6_80 && (!chara->mUnk12A5_01 || chara->mStatus.mUnk224 > 0))) {
                            won = 0;
                            break;
                        }
                    }
                }
            }
            if (lost) {
                mResult.mUnk00 = 1;
                mUnk50C = 1;
            } else if (won) {
                mResult.mUnk00 = 3;
                mUnk50C = 1;
            }
        }
    }
    if (mGameInfo != 0) {
        fn_804B6204(lbl_8087F5A8, time);
        if (mMode540 != GAME_MODE_RAID && mUnk50C == 0 && mState.mState != 31) {
            int score2 = 0;
            int score1 = 0;
            for (int i = 0; i < (int)mPlayers.size(); i++) {
                PlayerInfo* player = GetPlayer(i);
                if (player->mValid == 1) {
                    if (player->mTeam == 2) {
                        score2 += player->mScore.mScore;
                    } else if (player->mTeam == 1) {
                        score1 += player->mScore.mScore;
                    }
                }
            }
            fn_804B671C(lbl_8087F5A8, score2, 0);
            fn_804B671C(lbl_8087F5A8, score1, 1);
        }
    }
    fn_804E4EB4();
    fn_804E651C();
    if (mMode540 != GAME_MODE_RAID && mUnk50C == 0 && GameVoice::instance_ != 0 &&
        GameVoice::instance_->fn_803EBA54() && !mUnk2B74.fn_800CB58C() && rand() % 90 == 0) {
        GameVoice* voice = GameVoice::instance_;
        mUnk2B74 = voice->fn_803E9608(lbl_80791018[rand() % 36u], 0, 1, 1.0f);
    }
    if (mState.mState == STATE_PLAY && mUnk50C == 0) {
        fn_804DF4BC();
    }
    if (mMode540 == GAME_MODE_RAID && mUnk50C == 0 && mUnk9764 != 0) {
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            PlayerInfo* player = &mPlayers[i];
            if (player->mValid && player->mUnk0D0_40000000 != 1 && !fn_804EB484(player) &&
                player->mChara->mStatus.fn_8013A16C(0x20)) {
                ShowHelp(446, 1);
                mUnk9764 = 0;
                break;
            }
        }
    }
}

// Sends what is due in this frame and lets the player speak with the cross pad.
void Manager2::fn_804E651C() {
    PlayerInfo* player = fn_804EB874();
    int phase = GameTask::instance_ != 0 ? GameTask::instance_->GetLocalFlag(251) : 0;
    player->mUnk0D0_00001000 = phase == 3;
    int schedule = lbl_80790F78[mFrame % 30u];
    if ((schedule & 2) == 2) {
        fn_804E7AC4();
    }
    if ((schedule & 4) == 4) {
        fn_804E762C();
    }
    if ((schedule & 8) == 8) {
        fn_804E6DD4();
    }
    if (lbl_8087F5D4 != 0 && lbl_8087F5D4->mUnk94 == 4) {
        CharaTask* chara = player->mChara;
        if (chara != 0 && !chara->mUnk12A7_40) {
            bool hidden = chara->mUnk12A4_80 && chara->mUnkC48 != 0;
            if (!hidden) {
                int key = -1;
                if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
                    if (SetConfig::instance_->mUnk30 == 0) {
                        key = 0;
                    }
                } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
                    if (SetConfig::instance_->mUnk30 == 1) {
                        key = 0;
                    }
                } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
                    key = 1;
                } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
                    key = 2;
                }
                if (key >= 0 && key < 5) {
                    fn_804E82C8(lbl_8087F628->GetUserData()->mSetting.mUnkB8[key]);
                }
            }
        }
    }
}

typedef atn::static_vector<int, 10> NumberList;

inline int TakeNumber(NumberList& list) {
    if (list.size() != 0) {
        int number = list.back();
        list.pop_back();
        return number;
    }
    return 0;
}

// The host chooses the stage, the start positions and the items and sends them.
void Manager2::fn_804E67A0() {
    mRule.mUnk5AC = 1;
    if (mRule.mStage >= fn_804EA5E0(mMode540)) {
        mRule.mUnk560 = rand() % fn_804EA5E0(mMode540);
    } else {
        mRule.mUnk560 = mRule.mStage;
    }
    NumberList rest;
    NumberList places2;
    NumberList places1;
    unsigned int num = 5;
    if (mMode540 != GAME_MODE_TEAM) {
        num = 6;
    }
    for (unsigned int i = 0; i < num; i++) {
        rest.push_back(i);
    }
    for (unsigned int i = 0; i < num; i++) {
        unsigned int no = rand() % rest.size();
        places2.push_back(rest[no]);
        rest.erase(rest.begin() + no);
    }
    for (unsigned int i = 0; i < num; i++) {
        rest.push_back(i);
    }
    for (unsigned int i = 0; i < num; i++) {
        unsigned int no = rand() % rest.size();
        places1.push_back(rest[no]);
        rest.erase(rest.begin() + no);
    }
    for (int i = 0; i < 3; i++) {
        mRule.mUnk58C[i] = 0;
        const ItemTableEntry* entry = fn_80506530(&mItemTable, i);
        if (entry != 0) {
            int sum = 0;
            for (int j = 0; j < 32; j++) {
                if (entry->mIds[j] == 0) {
                    break;
                }
                sum += entry->mWeights[j];
            }
            if (sum > 0) {
                int number = rand() % sum;
                for (int j = 0; j < 32; j++) {
                    if (entry->mIds[j] == 0) {
                        break;
                    }
                    if (number < entry->mWeights[j]) {
                        mRule.mUnk58C[i] = j;
                        break;
                    }
                    number -= entry->mWeights[j];
                }
            }
        }
    }
    mRule.mRandom = rand();
    int slot = 0;
    for (unsigned int i = 0; i < mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1) {
            if (mPlayers[i].mTeam == 2) {
                mRule.mUnk56C[i] = TakeNumber(places2);
            } else {
                mRule.mUnk56C[i] = TakeNumber(places1);
            }
        } else if (mSlotIds[slot] != 0) {
            if (fn_804DD1AC(mSlotIds[slot]) == 0 || fn_804DD1AC(mSlotIds[slot]) == 2) {
                mRule.mUnk56C[i] = TakeNumber(places2);
            } else {
                mRule.mUnk56C[i] = TakeNumber(places1);
            }
            slot++;
        }
    }
    FuncPacket<RuleData> packet(0x1004);
    RuleData* data = packet.GetData();
    data->mStage = mRule.mUnk560;
    data->mTimeLimit = mRule.mUnk564;
    data->mScoreLimit = mRule.mScoreLimit;
    memcpy(data->mUnk0C, mRule.mUnk56C, sizeof(mRule.mUnk56C));
    memcpy(data->mUnk2C, mRule.mUnk58C, sizeof(mRule.mUnk58C));
    data->mRandom = mRule.mRandom;
    fn_8050E098(getCryptInstance(), -1, 0x1004, data, 1);
}

// Sends the points of life and the score.
void Manager2::fn_804E6DD4() {
    PlayerInfo* own = fn_804EB874();
    PlayerTask* chara = PlayerManager::GetInstance()->fn_8000DCF4();
    {
        FuncPacket<StatusData> packet(0x1015);
        StatusData* data = packet.GetData();
        data->mId = lbl_8087F628->GetMyId();
        data->mHP = chara->mStatus.mHP;
        data->mScore = own->mScore.mScore;
        data->mUnk06 = own->mUnkE0;
        data->mUnk07 = own->mUnkE4;
        data->mAlive = !chara->mStatus.fn_8013A16C(0x20);
        data->mUnk08_40 = own->mUnk0D0_00002000;
        data->mUnk08_20 = own->mUnk0D0_00001000;
        fn_8050E098(getCryptInstance(), -1, 0x1015, data, 0);
    }
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (fn_804EB3D0(i)) {
            PlayerInfo* player = GetPlayer(i);
            if (player->mValid && (player->mId & 0xF) == lbl_8087F628->GetMyId() && player->mChara != 0 &&
                !player->mChara->IsFreezeTask()) {
                FuncPacket<StatusData> packet(0x101C);
                StatusData* data = packet.GetData();
                data->mId = player->mId;
                data->mHP = player->mChara->mStatus.mHP;
                data->mScore = player->mScore.mScore;
                data->mUnk06 = player->mUnkE0;
                data->mUnk07 = player->mUnkE4;
                data->mAlive = !player->mChara->mStatus.fn_8013A16C(0x20);
                data->mIsEntry = 0;
                fn_8050E098(getCryptInstance(), -1, 0x101C, data, 0);
            }
        }
    }
    for (int i = 0; i < (int)mEntries.size(); i++) {
        ListEntry entry = mEntries[i];
        if (entry.mValid && entry.mChara != 0 && (!entry.mChara->IsFreezeTask() || entry.mChara->fn_804E6510())) {
            FuncPacket<StatusData> packet(0x101C);
            StatusData* data = packet.GetData();
            data->mId = i;
            data->mHP = entry.mChara->mStatus.mHP;
            data->mAlive = !entry.mChara->mStatus.fn_8013A16C(0x20);
            data->mIsEntry = 1;
            fn_8050E098(getCryptInstance(), -1, 0x101C, data, 0);
        }
    }
}

// Sends the state of the characters.
void Manager2::fn_804E762C() {
    fn_804EB874();
    PlayerTask* chara = PlayerManager::GetInstance()->fn_8000DCF4();
    {
        FuncPacket<CharaData> packet(0x1014);
        CharaData* data = packet.GetData();
        data->mId = lbl_8087F628->GetMyId();
        fn_804CF468(&data->mChara, chara);
        fn_8050E098(getCryptInstance(), -1, 0x1014, data, 0);
    }
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (fn_804EB3D0(i)) {
            PlayerInfo* player = GetPlayer(i);
            if (player->mValid && (player->mId & 0xF) == lbl_8087F628->GetMyId() && player->mChara != 0 &&
                !player->mChara->IsFreezeTask()) {
                FuncPacket<CharaData> packet(0x101A);
                CharaData* data = packet.GetData();
                data->mId = player->mId;
                fn_804CF468(&data->mChara, player->mChara);
                data->mChara.mUnk12_02 = 0;
                fn_8050E098(getCryptInstance(), -1, 0x101A, data, 0);
            }
        }
    }
    for (int i = 0; i < (int)mEntries.size(); i++) {
        ListEntry* entry = &mEntries[i];
        BattleCharaTask* chara = (BattleCharaTask*)entry->mChara;
        if (!entry->mValid || chara == 0) {
            continue;
        }
        if (chara->IsFreezeTask() && !chara->fn_804E6510()) {
            continue;
        }
        switch (chara->mUnk146C) {
        case SpecialEnemyBase::TYPE_EM203_RED_MP:
        case SpecialEnemyBase::TYPE_EM204_BIG:
        case SpecialEnemyBase::TYPE_EM204_MP:
        case SpecialEnemyBase::TYPE_EM205:
        case SpecialEnemyBase::TYPE_EM206_MP:
        case SpecialEnemyBase::TYPE_EM302_MP:
        case SpecialEnemyBase::TYPE_EM303_MP:
        case SpecialEnemyBase::TYPE_EM305_MP:
        case SpecialEnemyBase::TYPE_EM306:
        case SpecialEnemyBase::TYPE_EM309_SIMPLE: {
            FuncPacket<EnemyData> packet(0x101B);
            EnemyData* data = packet.GetData();
            data->mId = i;
            fn_804CF468(&data->mChara, entry->mChara);
            data->mChara.mUnk12_02 = 1;
            ((SpecialEnemyBase*)chara)->GetSyncState((SpecialEnemyBase::SyncState*)data->mSync);
            fn_8050E098(getCryptInstance(), -1, 0x101B, data, 0);
            break;
        }
        default: {
            FuncPacket<CharaData> packet(0x101A);
            CharaData* data = packet.GetData();
            data->mId = i;
            fn_804CF468(&data->mChara, entry->mChara);
            data->mChara.mUnk12_02 = 1;
            fn_8050E098(getCryptInstance(), -1, 0x101A, data, 0);
            break;
        }
        }
    }
}

inline short FloatToHalf(float value) {
    unsigned int bits = *(unsigned int*)&value;
    if (bits == 0) {
        return 0;
    }
    int exponent = ((bits >> 23) & 0xFF) - 0x70;
    if (exponent <= 0) {
        return 0;
    }
    if (exponent > 31) {
        exponent = 31;
    }
    return ((bits >> 16) & 0x8000) | (exponent << 10) | ((bits >> 13) & 0x3FF);
}

inline void fn_804E80CC(HalfVector* half, const atn::Vector3& vector) {
    half->x = FloatToHalf(vector.x);
    half->y = FloatToHalf(vector.y);
    half->z = FloatToHalf(vector.z);
}

// Sends the positions and the motions.
void Manager2::fn_804E7AC4() {
    fn_804EB874();
    PlayerTask* chara = PlayerManager::GetInstance()->fn_8000DCF4();
    int set = fn_804CF424(chara->GetModel());
    if (chara->GetModel()->GetMotionNo(set) >= 0) {
        FuncPacket<PlayerMoveData> packet(0x1017);
        PlayerMoveData* data = packet.GetData();
        data->mPosition = chara->GetPosition();
        data->mMove = chara->GetUnk13B8(0) - chara->GetUnk13B8(1);
        if (chara->GetUnk12A4_80() && chara->GetUnkC4C() < 3) {
            data->mMove *= 0.1f;
        }
        data->mAngle = chara->GetDirection().y;
        data->mTurn = atn::NormalizeAngle(chara->GetUnk13D0(0) - chara->GetUnk13D0(1));
        atn::Vector3 position = chara->GetModel()->mMotionBuffers[chara->GetUnk524()].mTranslation;
        position.z -= chara->GetUnk588();
        fn_804E80CC(&data->mUnk18, position);
        fn_804E80CC(&data->mUnk1E, chara->GetUnkFA4());
        fn_804CF374(&data->mMotion, chara->GetModel(), set);
        fn_8050E098(getCryptInstance(), -1, 0x1017, data, 0);
    }
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (!fn_804EB3D0(i)) {
            continue;
        }
        PlayerInfo* player = GetPlayer(i);
        if (!player->mValid || (player->mId & 0xF) != lbl_8087F628->GetMyId() || player->mChara == 0 ||
            player->mChara->IsFreezeTask()) {
            continue;
        }
        int set = fn_804CF424(player->mChara->GetModel());
        if (player->mChara->GetModel()->GetMotionNo(set) < 0) {
            continue;
        }
        FuncPacket<CharaMoveData> packet(0x101E);
        CharaMoveData* data = packet.GetData();
        data->mPosition = player->mChara->GetPosition();
        data->mMove = player->mChara->GetUnk13B8(0) - player->mChara->GetUnk13B8(1);
        if (player->mChara->GetUnk12A4_80() && player->mChara->GetUnkC4C() < 3) {
            data->mMove *= 0.1f;
        }
        data->mAngle = player->mChara->GetDirection().y;
        data->mTurn = atn::NormalizeAngle(player->mChara->GetUnk13D0(0) - player->mChara->GetUnk13D0(1));
        atn::Vector3 position =
            player->mChara->GetModel()->mMotionBuffers[player->mChara->GetUnk524()].mTranslation;
        position.z -= player->mChara->GetUnk588();
        fn_804E80CC(&data->mUnk18, position);
        fn_804E80CC(&data->mUnk1E, player->mChara->GetUnkFA4());
        fn_804CF374(&data->mMotion, player->mChara->GetModel(), set);
        data->mId = player->mId;
        data->mIsEntry = 0;
        fn_8050E098(getCryptInstance(), -1, 0x101E, data, 0);
    }
    for (int i = 0; i < (int)mEntries.size(); i++) {
        ListEntry entry = mEntries[i];
        if (!entry.mValid || entry.mChara == 0) {
            continue;
        }
        if (entry.mChara->IsFreezeTask() && !entry.mChara->fn_804E6510()) {
            continue;
        }
        int set = fn_804CF424(entry.mChara->GetModel());
        if (entry.mChara->GetModel()->GetMotionNo(set) < 0) {
            continue;
        }
        FuncPacket<CharaMoveData> packet(0x101E);
        CharaMoveData* data = packet.GetData();
        data->mPosition = entry.mChara->GetPosition();
        data->mMove = entry.mChara->GetUnk13B8(0) - entry.mChara->GetUnk13B8(1);
        if (entry.mChara->GetUnk12A4_80() && entry.mChara->GetUnkC4C() < 3) {
            data->mMove *= 0.1f;
        }
        data->mAngle = entry.mChara->GetDirection().y;
        data->mTurn = atn::NormalizeAngle(entry.mChara->GetUnk13D0(0) - entry.mChara->GetUnk13D0(1));
        atn::Vector3 position = entry.mChara->GetModel()->mMotionBuffers[entry.mChara->GetUnk524()].mTranslation;
        position.z -= entry.mChara->GetUnk588();
        fn_804E80CC(&data->mUnk18, position);
        fn_804E80CC(&data->mUnk1E, entry.mChara->GetUnkFA4());
        fn_804CF374(&data->mMotion, entry.mChara->GetModel(), set);
        data->mId = i;
        data->mIsEntry = 1;
        fn_8050E098(getCryptInstance(), -1, 0x101E, data, 0);
    }
}

// Says one of the sentences that the player has chosen.
int Manager2::fn_804E82C8(int no) {
    if (no < 0 || 10 <= no) {
        return 0;
    }
    if (atn::AudioDevice::GetInstance() == 0 || GameVoice::instance_ == 0) {
        return 0;
    }
    if (mUnk2B70.fn_800CB58C()) {
        return 0;
    }
    if (!GameVoice::instance_->fn_803EBA54()) {
        return 0;
    }
    const atn::net::Manager::MessageSlot* voice =
        &lbl_8087F628->GetUserData()->mSetting.mMessages[lbl_8087F5D8 * 10 + no];
    int chara = voice->mCategory;
    int textNo = voice->mIndex;
    PlayMessage* text = mMessages.Get(chara, textNo);
    if (chara == 20) {
        // The same sentence of the own character.
        // Voices of the characters, by the number of the character.
        const int table[26] = {0, 2, 3, 4, 6, 5, 1, 8, 7, 9, 14, 17, 17, 17, 16, 16, 16, 11, 12, 18, 18, 0, 13, 19, 0, 0};
        PlayerInfo* player = fn_804EB874();
        if (player != 0) {
            PlayMessage* found = 0;
            chara = table[player->mSetting.mChara];
            for (unsigned int i = 0; i < mMessages.GetCount(chara); i++) {
                PlayMessage* other = mMessages.Get(chara, i);
                if (other != 0 && other->mUnk04 == text->mUnk04) {
                    found = other;
                    textNo = i;
                    break;
                }
            }
            text = found;
        }
    }
    if (text == 0) {
        return 0;
    }
    mUnk2B70 = GameVoice::instance_->fn_803E9B7C(text->mSound, 0, 1, 1.0f);
    PlayerInfo* own = fn_804EB874();
    if (own == 0) {
        return 1;
    }
    {
        FuncPacket<VoiceData> packet(0x1030);
        VoiceData* data = packet.GetData();
        data->mVoice = text->mSound;
        data->mUnk04 = 0;
        fn_8050E098(getCryptInstance(), -1, 0x1030, data, 0);
    }
    fn_804F50E0(fn_804DD15C(lbl_8087F628->GetMyId()), chara, textNo);
    FuncPacket<VoiceNoData> packet(0x103E);
    VoiceNoData* data = packet.GetData();
    data->mChara = chara;
    data->mNo = textNo;
    fn_8050E098(getCryptInstance(), -1, 0x103E, data, 0);
    return 1;
}

// Says one of the texts of the menu.
int Manager2::fn_804E8A84(int no) {
    if (!fn_804F50E0(fn_804EB874(), 0xFFFF, no)) {
        return 0;
    }
    FuncPacket<VoiceNoData> packet(0x103E);
    VoiceNoData* data = packet.GetData();
    data->mChara = 0xFFFF;
    data->mNo = no;
    fn_8050E098(getCryptInstance(), -1, 0x103E, data, 0);
    return 1;
}

// Tells all players who has defeated whom.
int Manager2::fn_804E8BF8(const CharaTask* attacker, const CharaTask* target) {
    unsigned short type = 0;
    unsigned short no = 0;
    if (fn_804EB7C8(attacker) != 0) {
        PlayerInfo* player = fn_804EB7C8(attacker);
        if (fn_804EB7C8(target) != 0) {
            PlayerInfo* other = fn_804EB7C8(target);
            if (other->mUnk0D0_40000000 == 1 || fn_804EB4B0(other)) {
                type = 22;
                no = player->mId << 8 | other->mId;
            }
        } else if (fn_804EB818(target) != 0) {
            if (fn_804EB818(target)->mValid == 1) {
                type = 23;
                no = player->mId << 8 | GetEntryIndex(target);
            }
        }
    } else if (fn_804EB818(attacker) != 0) {
        fn_804EB818(attacker);
        if (fn_804EB7C8(target) != 0) {
            PlayerInfo* other = fn_804EB7C8(target);
            if (other->mUnk0D0_40000000 == 1 || fn_804EB4B0(other)) {
                type = 24;
                no = GetEntryIndex(attacker) << 8 | other->mId;
            }
        } else {
            fn_804EB818(target);
        }
    }
    if (type != 0) {
        fn_804F50E0(fn_804EB874(), type, no);
        FuncPacket<VoiceNoData> packet(0x103E);
        VoiceNoData* data = packet.GetData();
        data->mChara = type;
        data->mNo = no;
        fn_8050E098(getCryptInstance(), -1, 0x103E, data, 0);
        return 1;
    }
    return 0;
}

// Drops the players whose console has left, and takes back the balls and the items they held.
void Manager2::fn_804E9364() {
    bool left = false;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = &mPlayers[i];
        unsigned char id = fn_804EB484(player) == 1 ? player->mId & 0xF : player->mId;
        const atn::net::Manager::Player* console = ((const ManagerMP*)lbl_8087F628)->GetPlayer(id);
        if (console == 0 || ((console->mUnk0C >> 31) & 1) == 0) {
            if (player->mValid == 1) {
                player->fn_804D1F70();
                player->mUnk0D0_00000C00 = 2;
                left = true;
            }
            if (player->mChara != 0 && player->mChara->IsQueriedTask()) {
                if (!player->mChara->IsFreezeTask()) {
                    player->mChara->fn_801765D8();
                }
                if (fn_804EB1B0()) {
                    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0;
                         gimmick = gimmick->GetNext()) {
                        if (gimmick->mKind == 7) {
                            gmk::Cannonball* ball = (gmk::Cannonball*)gimmick;
                            if (i == ball->GetUnk520()) {
                                gmk::ScriptParam param;
                                param.mState = 3;
                                param.mUnk10 = player->mChara;
                                param.mUnk08 = 0;
                                param.mUnk14 = ball->mPosition;
                                param.mUnk14.y += 2.0f;
                                ball->SetUnk520(0xFF);
                                int enabled = EventHookList::Instance().GetEnabled();
                                EventHookList::Instance().SetEnabled(1);
                                ball->ScriptTrigger(&param);
                                EventHookList::Instance().SetEnabled(enabled);
                            }
                        } else if (gimmick->mKind == 8) {
                            gmk::Item* item = (gmk::Item*)gimmick;
                            if (item->GetDropItem() != 0 && i == item->GetDropItem()->mUnk29C) {
                                int enabled = EventHookList::Instance().GetEnabled();
                                EventHookList::Instance().SetEnabled(1);
                                gmk::ScriptParam dropParam(6);
                                item->GetDropItem()->ScriptTrigger(&dropParam);
                                item->GetDropItem()->mUnk29C = 0xFF;
                                gmk::ScriptParam param(1);
                                item->ScriptTrigger(&param);
                                item->fn_803FC65C();
                                EventHookList::Instance().SetEnabled(enabled);
                            }
                        }
                    }
                }
            }
        } else {
            player->mValid = 1;
        }
    }
    if (mState.mState == STATE_PLAY && mUnk50C == 0) {
        unsigned char host = lbl_8087F628->GetHostId();
        if (host != mHostId) {
            for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0;
                 gimmick = gimmick->GetNext()) {
                if (gimmick->mKind == 7) {
                    gmk::Cannonball* ball = (gmk::Cannonball*)gimmick;
                    if (ball->GetUnk520() != 0xFF && (ball->mState == 1 || ball->mState == 4)) {
                        gmk::ScriptParam param;
                        param.mState = 3;
                        param.mUnk0C = 1;
                        param.mUnk14 = ball->mPosition;
                        param.mUnk14.y += 2.0f;
                        ball->SetUnk520(0xFF);
                        int enabled = EventHookList::Instance().GetEnabled();
                        EventHookList::Instance().SetEnabled(1);
                        ball->ScriptTrigger(&param);
                        EventHookList::Instance().SetEnabled(enabled);
                    }
                } else if (gimmick->mKind == 8) {
                    gmk::Item* item = (gmk::Item*)gimmick;
                    item->fn_803FC65C();
                    if (item->GetDropItem() != 0 && item->GetDropItem()->mUnk29C != 0xFF && item->mState == 2 &&
                        item->GetDropItem()->mState >= 5) {
                        int enabled = EventHookList::Instance().GetEnabled();
                        EventHookList::Instance().SetEnabled(1);
                        gmk::ScriptParam dropParam(6);
                        item->GetDropItem()->ScriptTrigger(&dropParam);
                        item->GetDropItem()->mUnk29C = 0xFF;
                        gmk::ScriptParam param(1);
                        item->ScriptTrigger(&param);
                        EventHookList::Instance().SetEnabled(enabled);
                    }
                }
            }
            mHostId = host;
        }
    }
    if (left) {
        if (mState.mState == STATE_LOBBY && mMode540 == GAME_MODE_TEAM && lbl_8087F628->GetUnk25C() == 0 &&
            lbl_8087F5C4 != 0 && lbl_8087F5C4->GetState() < 7) {
            for (int i = 0; i < (int)mPlayers.size(); i++) {
                PlayerInfo* player = &mPlayers[i];
                if (player->mValid) {
                    player->mTeam = 0;
                }
            }
        }
        if (mState.mState == STATE_PLAY && mUnk50C == 0) {
            fn_804E9C68();
        }
    }
}

// Shares the enemies out among the consoles: each console moves every n-th enemy.
void Manager2::fn_804E9C68() {
    int own = lbl_8087F628->GetMemberIndex(lbl_8087F628->GetMyId());
    int consoles = lbl_8087F628->GetMemberNum();
    int num = 0;
    mEntries.clear();
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (fn_804EB7C8(enemy) != 0) {
            continue;
        }
        // The characters of the players.
        if (enemy->mCharaId >= 700000 && enemy->mCharaId < 700026) {
            continue;
        }
        int mine = num++ % consoles == own;
        ListEntry entry;
        entry.mChara = enemy;
        entry.mValid = mine != 0;
        mEntries.push_back(entry);
        if (enemy->IsUnkI() && enemy->mUnk12A5_40 == 1) {
            continue;
        }
        if (mine && enemy->GetUnk12A7_04()) {
            enemy->mUnk12A7_04 = 0;
            enemy->mUnk1454 = 1;
            if (enemy->IsUnkD()) {
                enemy->SetControlMode(2);
                enemy->fn_8015495C(0, 1, 1, 1);
                if (enemy->GetUnk12A4_80()) {
                    enemy->fn_801539E0();
                }
                if (enemy->GetUnk12A7_20()) {
                    enemy->SetUnk12A7_20(0);
                }
                if (enemy->GetUnk12A7_40()) {
                    enemy->fn_80155DAC(0);
                }
                switch (enemy->mUnk146C) {
                case SpecialEnemyBase::TYPE_NONE:
                case SpecialEnemyBase::TYPE_EM002:
                    enemy->mActionMode = 0;
                    break;
                case SpecialEnemyBase::TYPE_EM203_RED_MP:
                case SpecialEnemyBase::TYPE_EM204_BIG:
                case SpecialEnemyBase::TYPE_EM204_MP:
                case SpecialEnemyBase::TYPE_EM205:
                case SpecialEnemyBase::TYPE_EM206_MP:
                case SpecialEnemyBase::TYPE_EM302_MP:
                case SpecialEnemyBase::TYPE_EM303_MP:
                case SpecialEnemyBase::TYPE_EM305_MP:
                case SpecialEnemyBase::TYPE_EM306:
                case SpecialEnemyBase::TYPE_EM309_SIMPLE:
                    ((SpecialEnemyBase*)enemy)->vfunc61();
                    break;
                }
            }
        } else if (!mine) {
            enemy->mUnk12A7_04 = 1;
            enemy->mUnk1454 = 3;
        }
    }
}

int Manager2::fn_804EA524() {
    return mState.mState == STATE_PLAY;
}

void Manager2::fn_804EA538(int stage, int send) {
    if (send) {
        FuncPacket<NumberData> packet(0x1001);
        packet.GetData()->mValue = stage;
        fn_8050E098(getCryptInstance(), -1, 0x1001, packet.GetData(), 0);
    }
    mRule.mStage = stage;
}

int Manager2::fn_804EA5E0(int mode) {
    switch (mode) {
    case GAME_MODE_PLAYER:
    case GAME_MODE_TEAM:
        return 9;
    case GAME_MODE_RAID:
        return 5;
    }
    return 10;
}

void Manager2::fn_804EA60C(int seconds, int send) {
    if (send) {
        FuncPacket<NumberData> packet(0x1002);
        packet.GetData()->mValue = seconds;
        fn_8050E098(getCryptInstance(), -1, 0x1002, packet.GetData(), 1);
    }
    mRule.mUnk564 = seconds;
}

void Manager2::fn_804EA6B4(signed char a, int send) {
    if (send) {
        FuncPacket<ByteData> packet(0x1033);
        packet.GetData()->mValue = a;
        fn_8050E098(getCryptInstance(), -1, 0x1033, packet.GetData(), 0);
    }
    mRule.mUnk5A0 = a;
}

void Manager2::fn_804EA760(int score, int send) {
    if (send && mRule.mScoreLimit != score) {
        FuncPacket<NumberData> packet(0x1003);
        packet.GetData()->mValue = score;
        fn_8050E098(getCryptInstance(), -1, 0x1003, packet.GetData(), 0);
    }
    mRule.mScoreLimit = score;
}

void Manager2::fn_804EA814(int a, int send) {
    if (send) {
        FuncPacket<ByteData> packet(0x103C);
        packet.GetData()->mValue = a;
        fn_8050E098(getCryptInstance(), -1, 0x103C, packet.GetData(), 0);
    }
    mRule.mUnk5A8 = a;
}

// Ends the match for the characters of this console.
void Manager2::fn_804EA8BC(int pause) {
    fn_8050E098(getCryptInstance(), -1, 0x1013, 0, 1);
    fn_8050DDE0(getCryptInstance(), -1, 1);
    PlayerInfo* own = fn_804EB874();
    own->mPlayEnd = 1;
    if (own->mChara != 0) {
        own->mChara->SetTaskPause(pause);
    }
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        PlayerInfo* player = &mPlayers[i];
        if (fn_804EB484(player) && (player->mId & 0xF) == own->mId) {
            player->mPlayEnd = 1;
            if (player->mChara != 0) {
                player->mChara->SetTaskPause(pause);
            }
        }
    }
}

int Manager2::fn_804EAA54() {
    return lbl_8087F628->GetUnk25C();
}

void Manager2::fn_804EAA60(int value) {
    lbl_8087F628->SetUnk25C(value);
}

void Manager2::fn_804EAA6C(int num) {
    lbl_8087F628->SetUnk264(num < PLAYER_MAX ? num : PLAYER_MAX);
}

// Up to 2.5 in both directions.
inline float GetRandomOffset() {
    return 5.0f * ((rand() % 1001) / 1000.0f) - 2.5f;
}

// Collects the start positions of the scene for the mode and the team. The game has it behind the weak functions at the
// end of the file, where the instances of templates are.
template <typename Points>
int Manager2::fn_804FC7E4(Points& points, int team) {
    if (mGameTask == 0 || mGameTask->GetScene() == 0 || !mGameTask->GetScene()->IsQueriedTask()) {
        return 0;
    }
    GameScene* scene = mGameTask->GetScene();
    for (int i = 0; i < scene->mPoints.size(); i++) {
        const gs::WarpPoint* point = &scene->mPoints[i];
        if (mMode540 == GAME_MODE_PLAYER) {
            if (point->mId < 100 || point->mId > 120) {
                continue;
            }
        } else {
            if (point->mId >= 100) {
                continue;
            }
            if (mMode540 == GAME_MODE_TEAM) {
                if (team == 2 && point->mId >= 50) {
                    continue;
                }
                if (team == 1 && point->mId < 50) {
                    continue;
                }
            }
            if (mMode540 == GAME_MODE_RAID && point->mId >= 10) {
                continue;
            }
        }
        points.push_back(point);
    }
    return 1;
}

void Manager2::fn_804EAA88(CharaTask* chara, int fixed, int random) {
    PlayerInfo* player = 0;
    int index = -1;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1 && mPlayers[i].mChara == chara) {
            player = &mPlayers[i];
            index = i;
            break;
        }
    }
    if (chara == 0 || player == 0 || index < 0) {
        return;
    }
    atn::Vector3 position = chara->mPosition;
    atn::Vector3 rotation(0.0f, chara->mRotation.y, 0.0f);
    StartPoints points;
    if (fn_804FC7E4(points, player->mTeam)) {
        int no = -1;
        if (fixed) {
            no = mRule.mUnk56C[index];
        } else if (mMode540 != GAME_MODE_RAID && (mMode540 == GAME_MODE_PLAYER || !random)) {
            if (mUnk608 >= 0 && points.size() > 2) {
                no = (mUnk608 + rand() % (points.size() - 2) + 1) % points.size();
                const gs::WarpPoint* point = points[no];
                bool free = true;
                for (int i = 0; i < (int)mPlayers.size(); i++) {
                    PlayerInfo* other = &mPlayers[i];
                    if (other->mValid && other->mChara != 0 && !other->mChara->fn_8016F3D0(player->mChara, 1)) {
                        if ((point->mPosition - other->mChara->mPosition).GetSquareLength() < 2500.0f) {
                            free = false;
                            break;
                        }
                    }
                }
                if (!free) {
                    no = (no + 1) % points.size();
                }
            } else {
                no = rand() % points.size();
            }
        }
        if (no >= 0 && no < (int)points.size()) {
            const gs::WarpPoint* point = points[no];
            position = point->mPosition;
            if (!fixed) {
                position += atn::Vector3(GetRandomOffset(), GetRandomOffset(), GetRandomOffset());
            }
            rotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
            if (player->mUnk0D0_40000000 == 1) {
                mUnk608 = no;
            }
        }
    }
    chara->mPosition = position;
    chara->mRotation = rotation;
    chara->fn_8015495C(1, 1, 1, 1);
}

TargetId Manager2::fn_804EAEE4(const CharaTask* chara) {
    TargetId target;
    target.mType = 0;
    target.mId = 0;
    if (chara == 0) {
        target.mType = TargetId::NONE;
        return target;
    }
    PlayerInfo* player = fn_804EB7C8(chara);
    if (player != 0) {
        target.mType = TargetId::PLAYER;
        target.mId = player->mId;
        return target;
    }
    for (int i = 0; i < (int)mEntries.size(); i++) {
        if (mEntries[i].mChara == chara) {
            target.mType = TargetId::ENTRY;
            target.mId = i;
            return target;
        }
    }
    return target;
}

// Number of players.
int Manager2::fn_804EAFD4() {
    int num = 0;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (mPlayers[i].mValid) {
            num++;
        }
    }
    return num;
}

// Whether a character is on the side of the player of this console.
int Manager2::fn_804EB014(const CharaTask* chara) {
    PlayerInfo* player = fn_804EB874();
    if (player == 0) {
        return 0;
    }
    PlayerInfo* other = fn_804EB7C8(chara);
    fn_804EB818(chara);
    if (mMode540 == GAME_MODE_PLAYER) {
        return player->mChara == chara;
    }
    if (other != 0) {
        return player->mTeam == other->mTeam;
    }
    return 0;
}

// Whether this console is the host.
int Manager2::fn_804EB1B0() {
    return lbl_8087F628->IsHost(lbl_8087F628->GetMyId());
}

// Whether all players are ready, and how many.
int Manager2::fn_804EB270(int* num) {
    int result = 1;
    int count = 0;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1) {
            if (!mPlayers[i].mReady) {
                result = 0;
            }
            if (mPlayers[i].mReady) {
                count++;
            }
        }
    }
    if (num != 0) {
        *num = count;
    }
    return result;
}

// Whether both teams have players.
int Manager2::fn_804EB2DC() {
    if (mMode540 != GAME_MODE_TEAM) {
        return 1;
    }
    PlayerInfo* first = 0;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1) {
            first = &mPlayers[i];
            break;
        }
    }
    if (first == 0) {
        return 1;
    }
    if (first->mValid == 1 && first->mTeam == 0) {
        return 1;
    }
    unsigned int team = first->mTeam;
    unsigned int num = 0;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1) {
            num++;
            if (team != mPlayers[i].mTeam) {
                return 1;
            }
        }
    }
    return num <= 1;
}

int Manager2::fn_804EB3D0(int index) {
    return fn_804EB484(&mPlayers[index]);
}

int Manager2::fn_804EB404(const CharaTask* chara) {
    PlayerInfo* player = fn_804EB7C8(chara);
    if (player != 0) {
        return fn_804EB484(player);
    }
    return 0;
}

// Whether a player is moved by the computer.
int Manager2::fn_804EB484(const PlayerInfo* player) {
    if (player != 0 && player->mId != PLAYER_ID_NONE && (player->mId & 0xF0) != 0) {
        return 1;
    }
    return 0;
}

// Whether a player is moved by this console.
int Manager2::fn_804EB4B0(const PlayerInfo* player) {
    PlayerInfo* own = lbl_8087F610->fn_804EB874();
    if (own == 0 || player == 0 || !fn_804EB484(player)) {
        return 0;
    }
    return own->mId == (player->mId & 0xF);
}

// Whether all players have loaded the match.
int Manager2::fn_804EB5DC() {
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (fn_804EB3D0(i) != 1 && mPlayers[i].mValid == 1 && !mPlayers[i].mLoaded) {
            return 0;
        }
    }
    return 1;
}

Equip* Manager2::fn_804EB654(const CharaTask* chara, int slot) {
    PlayerInfo* player = fn_804EB7C8(chara);
    if (player == 0) {
        player = mUnk5FC;
        if (player == 0) {
            return 0;
        }
    }
    switch (slot) {
    case 0:
        if (player->mEquip0.mNumber != -1) {
            return &player->mEquip0;
        }
        return 0;
    case 1:
        if (player->mEquip1.mNumber != -1) {
            return &player->mEquip1;
        }
        return 0;
    case 2:
        if (player->mEquip2.mNumber != -1) {
            return &player->mEquip2;
        }
        return 0;
    case 3:
        if (player->mEquip3.mNumber != -1) {
            return &player->mEquip3;
        }
        return 0;
    }
    return 0;
}

int Manager2::fn_804EB754(const CharaTask* chara, int slot) {
    PlayerInfo* player = fn_804EB7C8(chara);
    if (player == 0) {
        player = mUnk5FC;
        if (player == 0) {
            return -1;
        }
    }
    return player->mWeapon[slot];
}

PlayerInfo* Manager2::fn_804EB7C8(const CharaTask* chara) {
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        if (mPlayers[i].mValid == 1 && mPlayers[i].mChara == chara) {
            return &mPlayers[i];
        }
    }
    return 0;
}

ListEntry* Manager2::fn_804EB818(const CharaTask* chara) {
    int index = GetEntryIndex(chara);
    if (index >= 0) {
        return &mEntries[index];
    }
    return 0;
}

PlayerInfo* Manager2::fn_804EB874() {
    return fn_804DD15C(lbl_8087F628->GetMyId());
}

struct BulletData : atn::net::FuncMessagePayload {
    int mSkill;               // +0x00
    atn::Vector3 mPosition;   // +0x04
    atn::Vector3 mDirection;  // +0x10
    float mSpeed;             // +0x1C
    unsigned int mFlags;      // +0x20
    TargetId mOwner;          // +0x24
};

struct HomingBulletData : BulletData {
    TargetId mTarget;  // +0x26
    float mUnk28;      // +0x28, the members of the HomingParam
    float mSpeed;      // +0x2C
    float mUnk30;      // +0x30
    float mUnk34;      // +0x34
    float mUnk38;      // +0x38
    float mUnk3C;      // +0x3C
    int mUnk40;        // +0x40
};

struct SkillEffectData : atn::net::FuncMessagePayload {
    int mSkill;                 // +0x00
    atn::Vector3 mPosition;     // +0x04
    atn::Vector3 mDirection;    // +0x10
    unsigned short mUnk1C_8000 : 1;  // +0x1C
    TargetId mChara;            // +0x1D
};

// Message 0x1020: a character is hurt without a hit.
struct DamageData : atn::net::FuncMessagePayload {
    atn::Vector3 mUnk00;      // +0x00
    atn::Vector3 mUnk0C;      // +0x0C
    unsigned int mFlags;      // +0x18
    int mUnk1C;               // +0x1C
    int mUnk20;               // +0x20
    TargetId mTarget;         // +0x24
};

// Message 0x1023: an enemy is hit.
struct EnemyHitData : atn::net::FuncMessagePayload {
    int mSkill;                // +0x00
    int mUnk04;                // +0x04
    unsigned int mUnk08_F0000000 : 4;  // +0x08
    unsigned int mUnk08_0F000000 : 4;
    unsigned int mUnk08_00FF0000 : 8;
    unsigned int mUnk08_00008000 : 1;
    TargetId mAttacker;        // +0x0B
    TargetId mTarget;          // +0x0D
};

// What the functions of EventHookList get for the events 5 to 15 besides the gimmicks. Descriptive names.
struct DefeatEvent {
    CharaTask* mAttacker;   // +0x00
    CharaTask* mTarget;     // +0x04
    int mSkill;             // +0x08
    unsigned int mFlags;    // +0x0C
    int mDefeated;          // +0x10
    float mUnk14;           // +0x14
};
struct ConditionEvent {
    CharaTask* mChara;  // +0x00
};
struct BulletEvent {
    CharaTask* mOwner;         // +0x00
    int mSkill;                // +0x04
    atn::Vector3 mPosition;    // +0x08
    atn::Vector3 mDirection;   // +0x14
    unsigned int mFlags;       // +0x20
    const HomingParam* mHoming;  // +0x24
};
struct DamageEvent {
    int mUnk00;            // +0x00
    atn::Vector3 mUnk04;   // +0x04
    atn::Vector3 mUnk10;   // +0x10
    int mUnk1C;            // +0x1C
    unsigned int mFlags;   // +0x20
};
struct SkillEffectEvent {
    int mSkill;               // +0x00
    atn::Vector3 mPosition;   // +0x04
    atn::Vector3 mDirection;  // +0x10
    int mUnk1C;               // +0x1C
};

// Messages 0x1021 and 0x1022: a character is hit by a skill.
struct HitData : atn::net::FuncMessagePayload {
    HitData() : mTarget(), mAttacker() {}

    int mSkill;              // +0x00
    unsigned int mFlags;     // +0x04
    float mUnk08;            // +0x08
    int mUnk0C;              // +0x0C, CharaTask::mUnkFE4 of the target
    boost::array<db::wp::SP, 6> mSPs;  // +0x10
    TargetId mAttacker;      // +0x88
    TargetId mTarget;        // +0x8A
};

// Message 0x1027: a gimmick changes its state.
struct GimmickData : atn::net::FuncMessagePayload {
    unsigned int mGimmick;             // +0x00
    int mUnk04;               // +0x04
    int mUnk08;               // +0x08
    unsigned short mNo;       // +0x0C
    unsigned short mState;    // +0x0E
    atn::Vector3 mUnk10;      // +0x10
    TargetId mChara;          // +0x1C
    unsigned char mSequence;  // +0x1E
};

// Answers of the host.
struct AnswerData : atn::net::FuncMessagePayload {
    unsigned char mSequence;  // +0x00
    int mValues[2];           // +0x01, the team or the time
} __attribute__((packed));

struct DamagedData : atn::net::FuncMessagePayload {
    unsigned char mAttacker;  // +0x00
    unsigned char mTarget;    // +0x01
};

// Message 0x1031.
struct ReviveData : atn::net::FuncMessagePayload {
    CharaTask* mUnk00;         // +0x00
    unsigned char mUnk04_80 : 1;  // +0x04
};

// Called when something happens in the game; tells it to the other players.
void Manager2::fn_804EB938(int type, GimmickCommon* gimmick, gmk::ScriptParam* param) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    switch (type) {
    case 5: {
        PlayerInfo* player = lbl_8087F610->fn_804EB7C8((const CharaTask*)gimmick);
        if (player == 0) {
            break;
        }
        if (player == lbl_8087F610->fn_804EB874() || lbl_8087F610->fn_804EB4B0(player) == 1) {
            player->mUnkD48 = lbl_8087F610->GetRespawnTime();
            if (player == lbl_8087F610->fn_804EB874()) {
                lbl_8087F610->fn_804E82C8(lbl_8087F628->GetUserData()->mSetting.mUnkB8[4]);
            }
        }
        if (lbl_8087F610->mMode540 != GAME_MODE_RAID) {
            if (GameVoice::instance_ != 0 && GameVoice::instance_->fn_803EBA54() &&
                !lbl_8087F610->mUnk2B74.fn_800CB58C()) {
                lbl_8087F610->mUnk2B74 =
                    GameVoice::instance_->fn_803E9608(lbl_80790FF0[rand() % 10u], 0, 1, 1.0f);
            }
            lbl_8087F610->mUnk2B78.Stop(15, 0);
            lbl_8087F610->mUnk2B78 = atn::SE::Play(lbl_807910A8[rand() & 1], 1.0f, 0, -1);
            lbl_8087F610->mUnk2B78.FadeIn(10);
        }
        break;
    }
    case 6:
    case 7: {
        const DefeatEvent* event = (const DefeatEvent*)param;
        if (event->mDefeated != 0) {
            PlayerInfo* own = lbl_8087F610->fn_804EB874();
            for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
                PlayerInfo* attacker = lbl_8087F610->GetPlayer(i);
                if (attacker->mChara != 0 &&
                    (attacker->mUnk0D0_40000000 == 1 || lbl_8087F610->fn_804EB4B0(&lbl_8087F610->mPlayers[i])) &&
                    attacker->mChara == event->mAttacker && event->mAttacker != 0 &&
                    !event->mAttacker->fn_8016F3D0(event->mTarget, 1)) {
                    int score = 10;
                    if (lbl_8087F610->fn_804EB404(event->mTarget)) {
                        score >>= 1;
                    }
                    if (lbl_8087F610->IsLastMinute()) {
                        score *= 2;
                    }
                    score += lbl_8087F610->GetTeamDifference(event->mAttacker, event->mTarget) * 5;
                    PlayerScore old = attacker->mScore;
                    lbl_8087F610->fn_804DB1C8(attacker->mChara, score);
                    if (old.mScore < attacker->mScore.mScore) {
                        attacker->mUnkE0++;
                    }
                    if (attacker == own) {
                        lbl_8087F610->fn_804E82C8(lbl_8087F628->GetUserData()->mSetting.mUnkB8[3]);
                    }
                    break;
                }
            }
            for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
                PlayerInfo* player = lbl_8087F610->GetPlayer(i);
                if (player->mValid && player->mChara != 0 &&
                    (player->mUnk0D0_40000000 == 1 || lbl_8087F610->fn_804EB4B0(&lbl_8087F610->mPlayers[i])) &&
                    (player->mChara == event->mAttacker || player->mChara == event->mTarget) &&
                    event->mAttacker != 0 && !event->mAttacker->fn_8016F3D0(event->mTarget, 1)) {
                    lbl_8087F610->fn_804E8BF8(event->mAttacker, event->mTarget);
                    break;
                }
            }
        }
        if (BattleTask::instance_ != 0 && fn_8021A684(db::GetSkill(event->mSkill))) {
            BattleTask::instance_->fn_80102EAC(event->mTarget, event->mAttacker, 90, -1);
            BattleTask::instance_->fn_801031D0(event->mAttacker, event->mTarget, 0);
        }
        lbl_8087F610->fn_804EB874();
        FuncPacket<HitData> packet(0);
        if (type == 7) {
            type = 0x1022;
        } else if (type == 6) {
            type = 0x1021;
        }
        packet.mId = type;
        HitData* data = packet.GetData();
        data->mSkill = event->mSkill;
        data->mFlags = event->mFlags | 0x10000000;
        data->mUnk08 = event->mUnk14;
        data->mUnk0C = event->mTarget != 0 ? event->mTarget->mUnkFE4 : 1;
        if (event->mAttacker != 0) {
            for (unsigned int i = 0; i < event->mAttacker->mStatus.mUnk304.size(); i++) {
                data->mSPs[i] = event->mAttacker->mStatus.mUnk304[i];
            }
        }
        data->mAttacker = lbl_8087F610->fn_804EAEE4(event->mAttacker);
        data->mTarget = lbl_8087F610->fn_804EAEE4(event->mTarget);
        fn_8050E098(getCryptInstance(), -1, type, data, 1);
        break;
    }
    case 8: {
        const AttackInfo* info = (const AttackInfo*)param;
        TargetId attacker = lbl_8087F610->fn_804EAEE4(info->mAttacker);
        TargetId target = lbl_8087F610->fn_804EAEE4(info->mTarget);
        FuncPacket<EnemyHitData> packet(0x1023);
        EnemyHitData* data = packet.GetData();
        data->mSkill = info->mSkill->mId;
        data->mUnk04 = info->mUnk94 | 0x10000000;
        data->mUnk08_F0000000 = info->mUnk44;
        data->mUnk08_0F000000 = info->mUnk3C;
        data->mUnk08_00FF0000 = info->mUnk40;
        data->mUnk08_00008000 = info->mUnk48;
        data->mAttacker = attacker;
        data->mTarget = target;
        fn_8050E098(getCryptInstance(), -1, 0x1023, data, 1);
        break;
    }
    case 9: {
        const ConditionEvent* event = (const ConditionEvent*)param;
        FuncPacket<ReviveData> packet(0x1031);
        ReviveData* data = packet.GetData();
        data->mUnk00 = event != 0 ? event->mChara : 0;
        data->mUnk04_80 = event != 0;
        fn_8050E098(getCryptInstance(), -1, 0x1031, data, 1);
        break;
    }
    case 10: {
        FuncPacket<NumberData> packet(0x103F);
        NumberData* data = packet.GetData();
        data->mValue = -1;
        for (unsigned int i = 0; i < lbl_8087F610->mEntries.size(); i++) {
            if (lbl_8087F610->mEntries[i].mChara == (CharaTask*)param) {
                data->mValue = i;
                break;
            }
        }
        if (data->mValue >= 0) {
            fn_8050E098(getCryptInstance(), -1, 0x103F, data, 1);
        }
        break;
    }
    case 12: {
        const BulletEvent* event = (const BulletEvent*)param;
        if (event->mHoming == 0) {
            FuncPacket<BulletData> packet(0x1024);
            BulletData* data = packet.GetData();
            data->mOwner = lbl_8087F610->fn_804EAEE4(event->mOwner);
            data->mSkill = event->mSkill;
            data->mPosition = event->mPosition;
            data->mDirection = event->mDirection;
            data->mFlags = event->mFlags;
            fn_8050E098(getCryptInstance(), -1, 0x1024, data, 0);
        } else {
            FuncPacket<HomingBulletData> packet(0x1025);
            HomingBulletData* data = packet.GetData();
            data->mOwner = lbl_8087F610->fn_804EAEE4(event->mOwner);
            data->mSkill = event->mSkill;
            data->mPosition = event->mPosition;
            data->mDirection = event->mDirection;
            data->mFlags = event->mFlags;
            data->mTarget = lbl_8087F610->fn_804EAEE4(event->mHoming->mTarget);
            data->mUnk28 = event->mHoming->mUnk04;
            data->mSpeed = event->mHoming->mSpeed;
            data->mUnk30 = event->mHoming->mUnk0C;
            data->mUnk34 = event->mHoming->mUnk10;
            data->mUnk38 = event->mHoming->mUnk14;
            data->mUnk3C = event->mHoming->mUnk18;
            data->mUnk40 = event->mHoming->mUnk1C;
            fn_8050E098(getCryptInstance(), -1, 0x1025, data, 0);
        }
        break;
    }
    case 14: {
        const DamageEvent* event = (const DamageEvent*)param;
        FuncPacket<DamageData> packet(0x102E);
        DamageData* data = packet.GetData();
        data->mTarget = lbl_8087F610->fn_804EAEE4((const CharaTask*)gimmick);
        data->mUnk1C = event->mUnk00;
        data->mUnk00 = event->mUnk04;
        data->mUnk0C = event->mUnk10;
        data->mUnk20 = event->mUnk1C;
        data->mFlags = event->mFlags | 0x10000000;
        fn_8050E098(getCryptInstance(), -1, 0x102E, data, 0);
        break;
    }
    case 15: {
        const SkillEffectEvent* event = (const SkillEffectEvent*)param;
        int reliable = 0;
        const db::Skill* skill = db::GetSkill(event->mSkill);
        if (skill != 0) {
            // A skill that heals or helps has to arrive.
            if ((skill->mType != 1 && skill->mType != 0) || skill->mUnk6C > 0 || skill->mUnk70 > 0) {
                reliable = 1;
            }
        }
        int messageId = 0x102F;
        if (reliable == 1) {
            messageId = 0x1049;
        }
        FuncPacket<SkillEffectData> packet(messageId);
        SkillEffectData* data = packet.GetData();
        data->mChara = lbl_8087F610->fn_804EAEE4((const CharaTask*)gimmick);
        data->mSkill = event->mSkill;
        data->mPosition = event->mPosition;
        data->mDirection = event->mDirection;
        data->mUnk1C_8000 = event->mUnk1C;
        fn_8050E098(getCryptInstance(), -1, messageId, data, reliable);
        break;
    }
    case 11: {
        FuncPacket<GimmickData> packet(0x1027);
        GimmickData* data = packet.GetData();
        data->mGimmick = gimmick->mId;
        data->mNo = gimmick->mNo;
        data->mState = param->mState;
        data->mUnk04 = param->mUnk04;
        data->mUnk08 = param->mUnk08;
        data->mUnk10 = param->mUnk14;
        data->mChara = lbl_8087F610->fn_804EAEE4((const CharaTask*)param->mUnk10);
        if (gimmick->mKind == 18 && param->mState == 5) {
            gmk::DropItem* item = (gmk::DropItem*)gimmick;
            if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) {
                item->mUnk2A0 = -2;
                fn_8050E098(getCryptInstance(), -1, 0x1027, data, 1);
            } else {
                data->mSequence = lbl_8087F610->fn_804EB874()->GetNextSequence();
                if (lbl_8087F610->fn_804F5A9C(lbl_8087F628->GetHostId(), 150, data->mSequence) == 1) {
                    item->mUnk2A0 = data->mSequence;
                    fn_8050E098(getCryptInstance(), -1, 0x1027, data, 1);
                    fn_8050DDE0(getCryptInstance(), lbl_8087F628->GetHostId(), 1);
                }
            }
        } else if (gimmick->mKind == 7) {
            gmk::Cannonball* ball = (gmk::Cannonball*)gimmick;
            if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId()) == 1) {
                ball->SetUnk524(-2);
                if (param->mState == 3 && param->mUnk08 == -1 && ball->GetUnk520() == lbl_8087F628->GetMyId()) {
                    ball->SetUnk520(PLAYER_ID_NONE);
                }
                fn_8050E098(getCryptInstance(), -1, 0x1027, data, 1);
            } else {
                data->mSequence = lbl_8087F610->fn_804EB874()->GetNextSequence();
                if (lbl_8087F610->fn_804F5A9C(lbl_8087F628->GetHostId(), 150, data->mSequence) == 1) {
                    ball->SetUnk524(data->mSequence);
                    fn_8050E098(getCryptInstance(), -1, 0x1027, data, 1);
                    fn_8050DDE0(getCryptInstance(), lbl_8087F628->GetHostId(), 1);
                }
            }
        } else {
            fn_8050E098(getCryptInstance(), -1, 0x1027, data, 1);
        }
        break;
    }
    }
}

const wchar_t* Manager2::fn_804FA7CC(int mode, int no) {
    if (mode == GAME_MODE_PLAYER || mode == GAME_MODE_TEAM) {
        if (0 <= no && no < 9) {
            return lbl_8087F86C->GetText(no + 43);
        }
        if (no == 9) {
            return lbl_8087F86C->GetText(42);
        }
    } else if (mode == GAME_MODE_RAID) {
        if (0 <= no && no < 5) {
            return lbl_8087F86C->GetText(no + 56);
        }
        if (no == 5) {
            return lbl_8087F86C->GetText(42);
        }
    }
    return L"UNSUPPORTED";
}

const wchar_t* Manager2::fn_804FA890(int exp) {
    const LevelTable::Level* level = fn_805075C8(&mLevelTable, exp);
    if (level != 0) {
        return lbl_8087F86C->GetText(level->mUnk00);
    }
    return L"UNSUPPORTED";
}

const wchar_t* Manager2::fn_804FA8EC(int exp) {
    const LevelTable::Level* level = fn_805075C8(&mLevelTable, exp);
    if (level != 0) {
        return lbl_8087F86C->GetText(level->mUnk00 + 21);
    }
    return L"UNSUPPORTED";
}

// Asks the host for a character.
void Manager2::fn_804FA94C(int chara, bool now) {
    FuncPacket<SequenceData> packet(0x1039);
    SequenceData* data = packet.GetData();
    data->mSequence = chara;
    fn_8050E098(getCryptInstance(), lbl_8087F628->GetHostId(), 0x1039, data, 1);
    if (now == true) {
        fn_8050DDE0(getCryptInstance(), lbl_8087F628->GetHostId(), 1);
    }
}

// Sends the state of the own player in the lobby.
void Manager2::fn_804FAA80(bool now, PlayerInfo* player) {
    FuncPacket<PlayerStateData> packet(0x1008);
    PlayerStateData* data = packet.GetData();
    data->mFlags.mValue = player->mFlags;
    fn_8050E098(getCryptInstance(), -1, 0x1008, data, 1);
    if (now == true) {
        fn_8050DDE0(getCryptInstance(), -1, 1);
    }
}

// Asks the host for a team; false if too many messages wait for their answer.
bool Manager2::fn_804FAB44(int team, PlayerInfo* player, int* sequence, bool now) {
    FuncPacket<TeamData> packet(0x1036);
    TeamData* data = packet.GetData();
    data->mSequence = player->GetNextSequence();
    data->mTeam = team;
    if (sequence != 0) {
        if (!lbl_8087F610->fn_804F5A9C(lbl_8087F628->GetHostId(), 150, data->mSequence)) {
            return false;
        }
        *sequence = data->mSequence;
    }
    fn_8050E098(getCryptInstance(), lbl_8087F628->GetHostId(), 0x1036, data, 1);
    if (now == true) {
        fn_8050DDE0(getCryptInstance(), lbl_8087F628->GetHostId(), 1);
    }
    return true;
}

// Shows a message; -1 for the last error of the network.
void Manager2::fn_804FAD4C(int message) {
    if (lbl_8087F628 == 0 || lbl_8087F588 == 0) {
        return;
    }
    if (lbl_8087F588 != 0) {
        const wchar_t* text = 0;
        wchar_t buffer[512];
        if (message != -1) {
            text = lbl_8087F86C->GetText(message);
        } else if (fn_80624D40()) {
            text = lbl_8087F86C->GetText(141);
        } else if (fn_8050C16C(lbl_8087F628)) {
            int code = lbl_8087F628->GetUnkBEC4();
            const wchar_t* format = lbl_8087F1E4->GetText(374);
            const wchar_t* reason = fn_804FAF4C(&code, 0);
            atn::swprintf(buffer, format, code, reason);
            text = buffer;
        } else if (lbl_8087F628->GetUnkBE80()) {
            int type;
            int code = fn_8050C12C(lbl_8087F628, &type);
            const wchar_t* reason = fn_804FAF4C(&code, type);
            if (code >= 10000) {
                atn::swprintf(buffer, lbl_8087F1E4->GetText(374), code, reason);
            } else {
                atn::swprintf(buffer, L"%s", reason);
            }
            text = buffer;
        }
        if (text == 0) {
            text = lbl_8087F86C->GetText(154);
        }
        if (text != 0) {
            fn_804AC83C(lbl_8087F588, 0, 2, 1.0f);
            fn_804ACE68(lbl_8087F588);
            fn_804ACD10(lbl_8087F588);
            fn_804AD1EC(lbl_8087F588, text);
        }
    }
    if (lbl_8087F5A4->mUnk00 == 2) {
        fn_8050C7F4(lbl_8087F5A4);
    }
}

// Text for an error code of the network. Codes below 10000 are errors of the service.
const wchar_t* Manager2::fn_804FAF4C(int* code, int type) {
    bool known = false;
    int error = fn_8050C0B8(lbl_8087F628);
    mUnk9750 = -1;
    if (*code < 10000) {
        if (*code == 5) {
            *code = -fn_80698828(type);
        } else if (*code == 7) {
            mUnk9750 = 139;
        } else if (*code == 15) {
            mUnk9750 = 161;
        } else if (*code == 13) {
            mUnk9750 = 162;
        } else {
            mUnk9750 = 153;
        }
        known = true;
    }
    switch (*code) {
    case 20102 ... 20109:
        mUnk9750 = 144;
        break;
    case 20111 ... 20999:
        mUnk9750 = 144;
        break;
    case 20101:
    case 23000 ... 23999:
        mUnk9750 = 145;
        break;
    case 20110:
        mUnk9750 = 146;
        break;
    case 29000:
        mUnk9750 = 147;
        break;
    case 29001:
        mUnk9750 = 148;
        break;
    case 20100:
    case 50000 ... 59999:
        mUnk9750 = 149;
        break;
    case 80430:
        mUnk9750 = 150;
        break;
    case 80431:
        mUnk9750 = 151;
        break;
    case 80432:
        mUnk9750 = 152;
        break;
    case 60000 ... 69999:
        mUnk9750 = 153;
        break;
    case 24000 ... 25999:
    case 70000 ... 80429:
    case 80433 ... 99999:
        mUnk9750 = 153;
        if (error == 4) {
            mUnk9750 = 156;
        } else if (error <= 1) {
            mUnk9750 = 154;
        }
        break;
    case 31000 ... 31999:
        mUnk9750 = 153;
        break;
    default:
        if (!known) {
            mUnk9750 = 153;
        }
        break;
    }
    if (mUnk9750 == -1) {
        return L"";
    }
    return lbl_8087F86C->GetText(mUnk9750);
}

void StateMachine::fn_804FB224(int state) {
    if (state == STATE_LOBBY && mPrevState != STATE_LOBBY) {
        lbl_8087F610->mState.mUnk08 = -1;
        lbl_8087F610->mState.mUnk0C = 3629;
        lbl_8087F610->mState.mUnk0E = 0;
        lbl_8087F610->fn_804FC0D8(0);
        lbl_8087F610->mUnk975C = 300;
        lbl_8087F610->mUnk99F0 = 0;
        lbl_8087F610->mUnk99F1 = 0;
        lbl_8087F610->mUnk99F2 = 0;
        lbl_8087F610->mUnk99F3 = 0;
        lbl_8087F610->mUnk999C = 0;
        lbl_8087F610->mUnk999D = 0;
        fn_8050A5F0(lbl_8087F628);
    }
    if (state == 11) {
        lbl_8087F610->mUnk99EC = mPrevState != 11 ? 60 : 0;
    }
    if (mPrevState != state) {
        mPrevState = state;
    }
    mState = state;
}

// Shows an error and goes to another state afterwards.
void Manager2::fn_804FB474(int message, int nextState) {
    if (lbl_8087F628->GetUnk25C() == 1 && lbl_8087F5B8 != 0 && lbl_8087F5B8->mUnk88 == 8) {
        fn_804BA350(lbl_8087F5B8, 9);
    }
    mUnk9750 = -1;
    if (message == -2) {
        fn_804FAD4C(-1);
    }
    if (mUnk9750 >= 161 && mUnk9750 <= 162) {
        nextState = 9;
    }
    SetState(STATE_ERROR);
    mErrorMessage = message;
    mErrorNextState = nextState;
}

void Manager2::fn_804FB534() {
    if (lbl_8087F628->GetUnkC8() >= 8) {
        mUnk976C = 1;
    }
}

void Manager2::fn_804FB554() {
    if (mUnk99F0 == 0) {
        if (atn::Pad::instance_->fn_800A5920(atn::Pad::PORT_0, 0) || atn::Pad::instance_->fn_800A59F0(atn::Pad::PORT_0)) {
            mUnk99F0 = 1;
        }
    }
    if (mUnk99F1 == 0) {
        if (atn::Pad::instance_->fn_800A59F0(atn::Pad::PORT_0)) {
            mUnk99F1 = 1;
        }
    }
    if (mUnk99F2 == 0) {
        if (atn::Pad::instance_->fn_800A5AA4(atn::Pad::PORT_0)) {
            mUnk99F2 = 1;
        }
    }
}

// Largest number of computer players.
int Manager2::fn_804FB624(int mode) {
    if (mode == -1) {
        mode = lbl_8087F610 != 0 ? lbl_8087F610->mMode540 : 0;
    }
    int num;
    if (mode == GAME_MODE_RAID) {
        num = 7;
    } else {
        num = 6;
        if (mode == GAME_MODE_TEAM) {
            num = 8;
        }
    }
    return num - 2;
}

void Manager2::fn_804FB66C() {
    mRule.mUnk5A4 = 0;
}

// Prepares the picture and the music of the menus after a match.
void Manager2::fn_804FB678() {
    fn_804D0164();
    mCamera.SetPosition(atn::Vector3(0.0f, -99500.0f, 0.0f));
    mCamera.SetTarget(atn::Vector3(0.0f, -99500.0f, 10.0f));
    mCamera.SetAngleOfView(1.0471976f);
    if (atn::EffectManager::GetInstance() == 0) {
        fn_80239798(this, 576, 1152, 8, 384);
    }
    atn::EffectManager::GetInstance()->GroupClear(this, 0, 1);
    atn::eff::nbEffGroup(this, 0);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk9968, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(0.0f, 0.0f, 0.0f),
                                               1.0f);
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->ChangeBgm(1352, 0.7f, 15, 1, 0);
    }
}

// Are the values of the own player too good.
bool Manager2::fn_804FB96C(PlayerTask* player) {
    const CharaStatus& status = player->mStatus;
    bool cheat;
    if (mMode540 == GAME_MODE_RAID) {
        if (mGameTask->GetGlobalFlag(37) == 1) {
            return false;
        }
        cheat = status.mUnk28.mUnk84 > 10000;
        cheat = cheat || status.mUnk28.mUnk00 > 2000.0f;
        cheat = cheat || status.mUnk28.mUnk04 > 7000.0f;
        cheat = cheat || status.mUnk28.mUnk08 > 2000.0f;
        cheat = cheat || status.mUnk28.mUnk0C > 800.0f;
        cheat = cheat || status.mUnk28.mUnk94 > 200;
        cheat = cheat || status.mUnk28.mUnk34 > 1;
        cheat = cheat || status.mUnk28.mUnk98 > 5;
        cheat = cheat || status.mGrowth.mUnk08 > 80.0f;
    } else {
        if (mMode540 == GAME_MODE_TEAM) {
            cheat = status.mUnk28.mUnk84 > 5500;
        } else {
            cheat = status.mUnk28.mUnk84 > 4000;
        }
        cheat = cheat || status.mUnk28.mUnk00 > 2000.0f;
        cheat = cheat || status.mUnk28.mUnk04 > 5000.0f;
        cheat = cheat || status.mUnk28.mUnk08 > 1500.0f;
        cheat = cheat || status.mUnk28.mUnk0C > 800.0f;
        cheat = cheat || status.mUnk28.mUnk94 > 250;
        cheat = cheat || status.mUnk28.mUnk34 > 3;
        cheat = cheat || status.mGrowth.mUnk08 > 60.0f;
    }
    cheat = cheat || status.mUnkE8.mUnk28 > 50.0f;
    cheat = cheat || player->mMoveSpeed > 1.5f;
    cheat = cheat || status.mUnk28.mUnk18 > 0.2f;
    cheat = cheat || status.mUnk28.mUnk8C > 0.01f;
    cheat = cheat || status.mUnk28.fn_801404E0(0x400);
    cheat = cheat || status.mUnk28.fn_801404E0(0x800);
    cheat = cheat || status.mUnk28.fn_801404E0(0x2000);
    cheat = cheat || status.mUnk28.fn_801404E0(0x8000);
    cheat = cheat || status.mUnk28.fn_801404E0(0x40000);
    cheat = cheat || status.mUnk28.fn_801404E0(0x10000);
    cheat = cheat || status.HasUnk18(0x1);
    cheat = cheat || status.HasUnk18(0x4);
    cheat = cheat || status.HasUnk18(0x10);
    cheat = cheat || status.HasUnk18(0x20);
    cheat = cheat || status.HasUnk18(0x40);
    cheat = cheat || status.HasUnk18(0x80);
    cheat = cheat || status.HasUnk18(0x4000);
    cheat = cheat || status.HasUnk18(0x8000);
    cheat = cheat || status.HasUnk18(0x80000);
    cheat = cheat || status.HasUnk18(0x400000);
    cheat = cheat || status.HasUnk18(0x1000000);
    cheat = cheat || status.HasUnk18(0x2000000);
    cheat = cheat || status.HasUnk18(0x4000000);
    cheat = cheat || status.fn_8013A16C(0x1000);
    cheat = cheat || status.fn_8013A16C(0x200000);
    cheat = cheat || player->fn_8013C404(4);
    cheat = cheat || player->mUnk12AB_02;
    cheat = cheat || status.mGrowth.mUnk0C > 0.1f;
    cheat = cheat || status.mGrowth.mUnk10 > 0.1f;
    cheat = cheat || status.mGrowth.mUnk14 > 0.1f;
    cheat = cheat || status.mGrowth.mUnk18 > 0.1f;
    cheat = cheat || status.mGrowth.mUnk1C > 0.1f;
    cheat = cheat || status.mGrowth.mUnk20 > 0;
    return cheat;
}

int Manager2::fn_804FC014() {
    PlayerInfo* host = fn_804DD15C(lbl_8087F628->GetHostId());
    if (host != 0) {
        return host->mUnk0D0_00000002;
    }
    return 0;
}

// Written by the host only.
void Manager2::fn_804FC0D8(int a) {
    if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) {
        PlayerInfo* host = fn_804DD15C(lbl_8087F628->GetHostId());
        if (host != 0) {
            host->mUnk0D0_00000002 = a;
        }
    }
}

// The data of this program for the friend service, sizeof 0xC0. Descriptive names.
struct ProfileData {
    struct Item {
        Item() : mType(-1), mValue(0) {}

        short mType;   // +0x00
        short mValue;  // +0x02
    };

    ProfileData() : mId(lbl_8087F604), mVersion(5), mUnk08(0), mUnk0C(0) { memset(mUnk10, 0, sizeof(mUnk10)); }

    int mId;                     // +0x00
    int mVersion;                // +0x04
    int mUnk08;                  // +0x08
    int mUnk0C;                  // +0x0C
    unsigned char mUnk10[8];     // +0x10
    Item mItems[40];             // +0x18
    unsigned char mUnkB8[8];     // +0xB8
};

inline int IsValid(const ProfileData* data) {
    if (data == 0) {
        return 0;
    }
    if (data->mId != lbl_8087F604 || data->mVersion != 5) {
        return 0;
    }
    return 1;
}

// Writes the data or checks what was read.
int fn_804ED76C(ProfileData* data, int write) {
    int valid = IsValid(data);
    if (write == 0) {
        return valid;
    }
    ProfileData profile;
    const int items[10] = {0, 14, 15, 12, 17, 24, 29, 27, 16, 23};
    const int others[10] = {24, 25, 26, 27, 28, 30, 41, 42, 16, 23};
    for (int i = 0; i < 10; i++) {
        profile.mItems[i].mType = 20;
        profile.mItems[i].mValue = items[i];
    }
    for (int i = 0; i < 10; i++) {
        profile.mItems[i + 10].mType = 20;
        profile.mItems[i + 10].mValue = others[i];
    }
    for (int i = 20; i < 40; i++) {
        profile.mItems[i].mType = -1;
        profile.mItems[i].mValue = 0;
    }
    profile.mUnkB8[0] = 0;
    profile.mUnkB8[2] = 1;
    profile.mUnkB8[1] = 2;
    profile.mUnkB8[3] = 8;
    profile.mUnkB8[4] = 9;
    memcpy(data, &profile, sizeof(profile));
    return 1;
}

// How well a match of the matchmaking service fits, -1 if it does not.
int fn_804EDB10(const GameServer* server) {
    int result = 128 << 16;
    const atn::net::Manager::UserData* list = lbl_8087F628->GetUserData();
    int version = fn_806B3AE0(server, "lw_debug", 66666);
    if (version == 66666 || version != lbl_8087E160) {
        return -1;
    }
    for (int i = 0; i < 8; i++) {
        const atn::net::Manager::UnkD8& key = lbl_8087F628->GetKey(i);
        if (key.mUnk0C == 1) {
            if ((key.mUnk20 & 1) != 1) {
                const char* value = fn_806B3B80(server, key.mUnk00.c_str(), "notexiststring");
                if (strcmp("notexiststring", value) == 0 || strcmp(key.mUnk10.c_str(), value) != 0) {
                    return -1;
                }
            }
        } else if (key.mUnk0C == 2) {
            if ((key.mUnk20 & 1) != 1) {
                int value = fn_806B3AE0(server, key.mUnk00.c_str(), 66666);
                if (value == 66666 || value != key.mUnk1C) {
                    return -1;
                }
            }
        } else {
            break;
        }
    }
    if (lbl_8087F628->GetUnk25C() != 1) {
        int value = fn_806B3AE0(server, fn_8050F8B4(list, 3), 66666);
        if (value == 66666) {
            return -1;
        }
        result = (128 - abs(list->mUnk1E8 - value)) << 16;
    }
    return result;
}

// Whether another console may join.
int fn_804EDCD0(const unsigned char* data) {
    if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId()) == 1) {
        if (lbl_8087F628->GetUnk25C() == 1 && lbl_8087F610->mState.mState != STATE_LOBBY) {
            return 0;
        }
        if (data != 0) {
            if (data[0] != lbl_8087F628->GetUnk25C()) {
                return 0;
            }
            if (lbl_8087F628->GetUnk25C() == 1 && data[1] != lbl_8087F610->mMode540 &&
                (data[1] == GAME_MODE_RAID || lbl_8087F610->mMode540 == GAME_MODE_RAID)) {
                return 0;
            }
        }
    }
    if (lbl_8087F610->mUnk53C == 1) {
        return 0;
    }
    lbl_8087F628->SetUnk4(5400);
    if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId()) == 1) {
        lbl_8087F610->fn_804EE03C(450);
        lbl_8087F610->fn_804FC0D8(1);
    }
    return 1;
}

int Manager2::fn_804EE034() const {
    return mState.mState;
}

void Manager2::fn_804EE03C(short frames) {
    mState.mUnk0E = frames;
}

// The messages.
void fn_804EE838(PlayerInfo* player);
void fn_804EE908(PlayerInfo* player);
void fn_804EE9F4(PlayerInfo* player);
void fn_804EEB38();
void fn_804EED80();
void fn_804EF0F4(unsigned int id);
void fn_804EF9B8();
void fn_804EFC98();
void fn_804EFE9C(PlayerInfo* player);
void fn_804EFF78(PlayerInfo* player, unsigned char type);
void fn_804F106C();
void fn_804F1128();
void fn_804F12A4();
void fn_804F1360();
void fn_804F147C(PlayerInfo* player);
void fn_804F148C(PlayerInfo* player);
void fn_804F149C(PlayerInfo* player);
void fn_804F1568(PlayerInfo* player, unsigned char message);
void fn_804F1954(PlayerInfo* player);
void fn_804F1CA4(PlayerInfo* player);
void fn_804F1D74(PlayerInfo* player);
void fn_804F1F28(PlayerInfo* player);
void fn_804F1F38(PlayerInfo* player);
void fn_804F2044(unsigned char message);
void fn_804F225C();
void fn_804F2454(unsigned char message);
void fn_804F2998();
void fn_804F2C48(PlayerInfo* player);
void fn_804F2CE8();
void fn_804F2CEC(unsigned int id);
void fn_804F2DB0(unsigned int id);
void fn_804F2E40(unsigned int id);
void fn_804F2ED0(unsigned int id);
void fn_804F2F94(unsigned int id);
void fn_804F3024(unsigned int id);
void fn_804F30B4();
void fn_804F3174();
void fn_804F325C();
void fn_804F34B8(PlayerInfo* player, unsigned int id);
void fn_804F36F8(PlayerInfo* player, unsigned int id);
void fn_804F36FC(PlayerInfo* player);
void fn_804F3884();
void fn_804F39D8();
void fn_804F3AF4();
void fn_804F3BB0();
void fn_804F3D84(PlayerInfo* player);
void fn_804F3E54();
void fn_804F3EF0();
void fn_804F472C();
void fn_804F4800(PlayerInfo* player, unsigned int id);
void fn_804F4CBC(unsigned int id);
void fn_804F4E20(unsigned int id);
void fn_804F4E44();
void fn_804F4F44(unsigned int id);
void fn_804F4F68();
void fn_804F4FC8(unsigned int id);
void fn_804F50C8(unsigned int id);

inline void fn_804EE4E4(PacketPackMP* pack, unsigned int id, unsigned short size) {
}
inline const unsigned char* fn_804EE4E8(const unsigned char* data) {
    return data;
}
inline void fn_804EE4EC(PacketPackMP* pack, unsigned int id, unsigned short size) {
}
inline void fn_804EE4F0(PacketPackMP* pack, const unsigned char* data, unsigned short size) {
}

// The network thread has received data.
int fn_804EE044(unsigned int id, const unsigned char* data, unsigned int size) {
    fn_804D1698();
    fn_804EE4E4(getCryptInstance(), id, size);
    PlayerInfo* player = fn_800F7F90()->fn_804DD15C(id);
    if (player == 0 && fn_800F7F90()->fn_804EE034() <= STATE_LOBBY && id < fn_800F7F90()->mPlayers.size()) {
        player = &fn_800F7F90()->mPlayers[id];
        player->mId = id;
        player->mValid = 1;
        player->mUnk0D0_40000000 = 0;
        player->mReady = 0;
        if (fn_800F7F90()->fn_804EB1B0() == 1) {
            fn_800F7F90()->fn_804EE03C(90);
            fn_800F7F90()->fn_804FC0D8(1);
        }
    }
    const unsigned char* received = fn_804EE4E8(data);
    fn_804D1698();
    const unsigned char* cursor = fn_8050E534(getCryptInstance(), received, size);
    if (cursor == 0) {
        fn_804D1698();
        fn_804EE4EC(getCryptInstance(), id, size);
        return 0;
    }
    fn_804D1698();
    fn_804EE4F0(getCryptInstance(), cursor, size);
    const unsigned char* start = cursor;
    unsigned char message = 0;
    fn_800F7F90()->mUnk99B0 = message;
    for (;;) {
        fn_804D1698();
        message = fn_8050E414(getCryptInstance(), &cursor, 1);
        if (message == 0) {
            break;
        }
        if (!fn_804D1698()->fn_804D634C() && message != 8 && message != 64 && message != 10 && message != 30) {
            fn_804D1698();
            if (fn_8050E59C(getCryptInstance(), id, start) == 1) {
                continue;
            }
        }
        if (player == 0) {
            continue;
        }
        switch (message) {
        case 1:
            fn_804D1698();
            fn_8050E630(getCryptInstance(), 0, "update loc\n");
            break;
        case 2:
            fn_804EE908(player);
            break;
        case 3:
            fn_804EE9F4(player);
            break;
        case 4:
            fn_804EE838(player);
            break;
        case 5:
            fn_804EEB38();
            break;
        case 58:
            fn_804EED80();
            break;
        case 6:
            fn_804EF0F4(id);
            break;
        case 7:
            fn_804EF9B8();
            break;
        case 8:
        case 64:
            fn_804EFC98();
            break;
        case 9:
            fn_804EFE9C(player);
            break;
        case 10:
        case 11:
            fn_804EFF78(player, message);
            break;
        case 12:
            fn_804F106C();
            break;
        case 13:
            fn_804F1128();
            break;
        case 14:
            fn_804F12A4();
            break;
        case 15:
            fn_804F1360();
            break;
        case 16:
            fn_804F147C(player);
            break;
        case 17:
            fn_804F148C(player);
            break;
        case 18:
            fn_804F149C(player);
            break;
        case 19:
        case 44:
            fn_804F1568(player, message);
            break;
        case 20:
            fn_804F1954(player);
            break;
        case 21:
            fn_804F1CA4(player);
            break;
        case 22:
            fn_804F1D74(player);
            break;
        case 23:
            fn_804F1F28(player);
            break;
        case 24:
            fn_804F1F38(player);
            break;
        case 25:
        case 26:
            fn_804F2044(message);
            break;
        case 27:
            fn_804F225C();
            break;
        case 28:
        case 29:
            fn_804F2454(message);
            break;
        case 30:
            fn_804F2998();
            break;
        case 31:
            fn_804F2C48(player);
            break;
        case 32:
            fn_804F2CE8();
            break;
        case 33:
            fn_804F2CEC(id);
            break;
        case 34:
            fn_804F2DB0(id);
            break;
        case 35:
            fn_804F2E40(id);
            break;
        case 36:
            fn_804F2ED0(id);
            break;
        case 37:
            fn_804F2F94(id);
            break;
        case 38:
            fn_804F3024(id);
            break;
        case 39:
            fn_804F30B4();
            break;
        case 40:
            fn_804F3174();
            break;
        case 41:
            fn_804F325C();
            break;
        case 42:
            fn_804F34B8(player, id);
            break;
        case 43:
            fn_804F36F8(player, id);
            break;
        case 45:
            fn_804F36FC(player);
            break;
        case 46:
            fn_804F3884();
            break;
        case 47:
            fn_804F39D8();
            break;
        case 48:
            fn_804F3AF4();
            break;
        case 49:
            fn_804F3BB0();
            break;
        case 50:
            fn_804F3D84(player);
            break;
        case 51:
            fn_804F3E54();
            break;
        case 52:
            fn_804F3EF0();
            break;
        case 53:
            fn_804F472C();
            break;
        case 54:
        case 63:
            fn_804F4800(player, id);
            break;
        case 55:
            fn_804F4CBC(id);
            break;
        case 56:
            fn_804F4E20(id);
            break;
        case 57:
            fn_804F4E44();
            break;
        case 59:
            fn_804F4F44(id);
            break;
        case 60:
            fn_804F4F68();
            break;
        case 61:
            fn_804F4FC8(id);
            break;
        case 62:
            fn_804F50C8(id);
            break;
        }
    }
    if (fn_800F7F90()->mUnk99B0 == 1) {
        fn_804D1698();
        fn_8050DDE0(getCryptInstance(), fn_800F7F90()->mUnk99B1, fn_800F7F90()->mUnk99B4);
    }
    return 0;
}

struct LobbySequenceData {
    unsigned int mId;  // +0x00
    int mResult;       // +0x04
};

struct TimeAnswerData : atn::net::FuncMessagePayload {
    unsigned char mSequence;  // +0x00
    s64 mTime;                // +0x01
} __attribute__((packed));

// Message 0x102C: the state of a player and the characters of all.
struct LobbyStateData : PlayerStateData {
    unsigned char mTeams[8];  // +0x20
    signed char mCharas[8];   // +0x28
};

inline float HalfToFloat(short half) {
    if (half == 0) {
        return 0.0f;
    }
    unsigned int bits = ((half & 0x8000) << 16) | ((half & 0x3FF) << 13) |
                        (unsigned char)(((half >> 10) & 0x1F) + 0x70) << 23;
    return *(float*)&bits;
}

// Takes over a position that the console of the character has sent.
bool fn_804EE4F4(PlayerInfo* player, const MoveData* data) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return false;
    }
    CharaTask* chara = player->mChara;
    if (chara == 0) {
        return false;
    }
    if (!chara->IsQueriedTask()) {
        return false;
    }
    if (chara->IsLoadingArms()) {
        return false;
    }
    if (!chara->mUnk12A7_04) {
        return false;
    }
    chara->mPosition = data->mPosition;
    atn::Vector3 move = data->mMove;
    if (move.GetSquareLength() > 900.0f) {
        chara->mUnk13D8 = lbl_807C7030;
    } else {
        chara->mUnk13D8 = move;
    }
    chara->mRotation = atn::Vector3(0.0f, data->mAngle, 0.0f);
    chara->mUnk13E4 = data->mTurn;
    chara->mUnk13E8 = atn::Vector3(HalfToFloat(data->mUnk18.x), HalfToFloat(data->mUnk18.y), HalfToFloat(data->mUnk18.z));
    atn::Vector3 direction(HalfToFloat(data->mUnk1E.x), HalfToFloat(data->mUnk1E.y), HalfToFloat(data->mUnk1E.z));
    if (direction.fn_801A03E8(chara->mUnkFA4) > 0.707107f) {
        direction = chara->mUnkFA4 + (direction - chara->mUnkFA4) * 0.5f;
    }
    chara->mUnkFA4 = direction;
    chara->mUnk12A7_02 = 1;
    return true;
}

// Message 0x1017.
void fn_804EE838(PlayerInfo* player) {
    if (fn_804EE4F4(player, (const PlayerMoveData*)getCryptInstance()->GetBuffer()) == true) {
        const PlayerMoveData* data = (const PlayerMoveData*)getCryptInstance()->GetBuffer();
        if (player->mChara != 0) {
            fn_804CF198(&data->mMotion, player->mChara->GetModel(), 0);
            player->mChara->GetModel()->SetUnk34C(1);
        }
    }
}

// Message 0x1014.
void fn_804EE908(PlayerInfo* player) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const CharaData* data = (const CharaData*)getCryptInstance()->GetBuffer();
    if (data->mId != lbl_8087F628->GetMyId() && player->mChara != 0) {
        fn_804CF640(&data->mChara, player->mChara);
    }
}

// Message 0x1015.
void fn_804EE9F4(PlayerInfo* player) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const StatusData* data = (const StatusData*)getCryptInstance()->GetBuffer();
    if (data->mId == lbl_8087F628->GetMyId()) {
        return;
    }
    if (player->mChara != 0) {
        player->mChara->mStatus.mHP = data->mHP;
    }
    player->mScore.fn_8050128C((short)data->mScore);
    player->mUnkE0 = data->mUnk06;
    player->mUnkE4 = data->mUnk07;
    player->mUnk0D0_00002000 = data->mUnk08_40;
    player->mUnk0D0_00001000 = data->mUnk08_20;
}

// A character fires a bullet.
void fn_804EEB38() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const BulletData* data = (const BulletData*)getCryptInstance()->GetBuffer();
    CharaTask* owner = lbl_8087F610->GetTarget(data->mOwner);
    if (owner == 0) {
        return;
    }
    const db::Skill* skill = db::GetSkill(data->mSkill);
    if (skill == 0) {
        return;
    }
    BulletParam param;
    param.mEff = fn_800EFD04(skill->mUnkB0);
    param.mSkill = skill;
    Bullet* bullet = BattleTask::instance_->fn_801010A0();
    if (bullet == 0) {
        return;
    }
    EventHookList::Instance().SetEnabled(0);
    bullet->fn_8010EE78(param, data->mPosition, data->mDirection, owner, -1, data->mFlags | 0x80, -1.0f);
    EventHookList::Instance().SetEnabled(1);
}

// The same with a target.
void fn_804EED80() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const HomingBulletData* data = (const HomingBulletData*)getCryptInstance()->GetBuffer();
    CharaTask* owner = lbl_8087F610->GetTarget(data->mOwner);
    EventHookList::Instance().SetEnabled(0);
    const db::Skill* skill = db::GetSkill(data->mSkill);
    if (skill == 0) {
        return;
    }
    BulletParam param;
    param.mEff = fn_800EFD04(skill->mUnkB0);
    param.mSkill = skill;
    HomingParam homing;
    homing.mTarget = lbl_8087F610->GetTarget(data->mTarget);
    homing.mUnk04 = data->mUnk28;
    homing.mSpeed = data->mSpeed;
    homing.mUnk0C = data->mUnk30;
    homing.mUnk10 = data->mUnk34;
    homing.mUnk14 = data->mUnk38;
    homing.mUnk1C = data->mUnk40;
    HomingBullet* bullet = BattleTask::instance_->fn_801010E8();
    if (bullet != 0) {
        bullet->vfunc8(param, data->mPosition, data->mDirection, owner, homing, data->mFlags | 0x80);
        EventHookList::Instance().SetEnabled(1);
    }
}

// Message 0x1027.
void fn_804EF0F4(unsigned int id) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const GimmickData* data = (const GimmickData*)getCryptInstance()->GetBuffer();
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->GetNext()) {
        if (data->mGimmick != gimmick->mId || data->mNo != gimmick->mNo) {
            continue;
        }
        gimmick->MeltTask();
        EventHookList::Instance().SetEnabled(0);
        gmk::ScriptParam param(data->mState);
        param.mUnk04 = data->mUnk04;
        param.mUnk08 = data->mUnk08;
        param.mUnk14 = data->mUnk10;
        param.mUnk10 = lbl_8087F610->GetTarget(data->mChara);
        // The host decides who gets the ball.
        int request = 0;
        if (gimmick->mKind == 7) {
            int start = 1;
            if (param.mUnk08 <= 0) {
                gmk::Cannonball* ball = dynamic_cast<gmk::Cannonball*>(gimmick);
                if (data->mState == 2) {
                    request = 1;
                    start = param.mUnk08 != -1;
                    if (lbl_8087F628->IsHost(id) && ball != 0) {
                        ball->SetUnk520(id);
                    }
                } else if (data->mState == 3) {
                    if (param.mUnk08 == -1) {
                        start = 0;
                        if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) {
                            CharaTask* chara = (CharaTask*)param.mUnk10;
                            if (chara != 0 && chara->mUnk1208 != 0) {
                                chara->mUnk1208 = 0;
                            }
                            if (ball != 0 && id == ball->GetUnk520()) {
                                ball->SetUnk520(0xFF);
                                param.mUnk08 = 0;
                                EventHookList::Instance().SetEnabled(1);
                                gimmick->ScriptTrigger(&param);
                                EventHookList::Instance().SetEnabled(0);
                                param.mUnk08 = -1;
                            }
                        }
                    } else {
                        CharaTask* chara = (CharaTask*)param.mUnk10;
                        if (chara != 0) {
                            chara->mUnk1208 = 0;
                        }
                        if (ball != 0) {
                            ball->SetUnk520(0xFF);
                        }
                    }
                } else if (data->mState == 5) {
                    CharaTask* chara = (CharaTask*)param.mUnk10;
                    if (chara != 0) {
                        chara->mUnk1208 = 0;
                    }
                    if (ball != 0) {
                        ball->SetUnk520(0xFF);
                    }
                }
            }
            if (!(request && lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) && start) {
                gimmick->ScriptTrigger(&param);
            }
        } else {
            gimmick->ScriptTrigger(&param);
        }
        if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId()) == 1) {
            if (request == 1) {
                gmk::Cannonball* ball = dynamic_cast<gmk::Cannonball*>(gimmick);
                if (ball != 0) {
                    FuncPacket<AnswerData> packet(0x1035);
                    AnswerData* answer = packet.GetData();
                    answer->mSequence = data->mSequence;
                    if (ball->GetUnk520() == 0xFF) {
                        answer->mValues[0] = data->mGimmick;
                        answer->mValues[1] = data->mNo;
                        ball->SetUnk520(id);
                        gimmick->ScriptTrigger(&param);
                    } else {
                        answer->mValues[0] = -1;
                        answer->mValues[1] = -1;
                    }
                    fn_8050E098(getCryptInstance(), id, 0x1035, answer, 1);
                    lbl_8087F610->mUnk99B0 = 1;
                    lbl_8087F610->mUnk99B1 = id;
                    lbl_8087F610->mUnk99B4 = 1;
                }
            } else if (gimmick->mKind == 18 && data->mState == 5) {
                gmk::DropItem* item = dynamic_cast<gmk::DropItem*>(gimmick);
                if (item != 0) {
                    FuncPacket<AnswerData> packet(0x1035);
                    AnswerData* answer = packet.GetData();
                    answer->mSequence = data->mSequence;
                    if (item->mUnk29C == 0xFF) {
                        answer->mValues[0] = data->mGimmick;
                        answer->mValues[1] = data->mNo;
                        item->mUnk29C = id;
                    } else {
                        answer->mValues[0] = -1;
                        answer->mValues[1] = -1;
                    }
                    fn_8050E098(getCryptInstance(), id, 0x1035, answer, 1);
                    lbl_8087F610->mUnk99B0 = 1;
                    lbl_8087F610->mUnk99B1 = id;
                    lbl_8087F610->mUnk99B4 = 1;
                }
            }
        }
        EventHookList::Instance().SetEnabled(1);
        break;
    }
}

void fn_804EF9B8() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const DamageData* data = (const DamageData*)getCryptInstance()->GetBuffer();
    CharaTask* chara = lbl_8087F610->GetTarget(data->mTarget);
    if (chara == 0) {
        return;
    }
    unsigned int flags = data->mFlags;
    gmk::Cannonball* ball = chara->mUnk1208;
    if (chara != 0 && chara->mType == 0) {
        if ((flags & 8) != 8 && chara->mUnk12A7_20) {
            bool guard = chara->mStatus.fn_8013A16C(0x80000) || chara->mStatus.fn_8013A16C(0x1000000);
            if (!guard && (flags & 0x400000) != 0x400000) {
                flags |= 8;
            }
        }
        if ((flags & 0x400) != 0x400 && chara->mCtrlMode == 6 && (chara->mUnk560 == 1 || chara->mUnk560 == 2)) {
            flags |= 0x400;
        }
    }
    EventHookList::Instance().SetEnabled(0);
    chara->fn_8015076C(data->mUnk1C, data->mUnk00, data->mUnk0C, data->mUnk20, flags, 0);
    EventHookList::Instance().SetEnabled(1);
    if (ball != 0 && chara->mUnk1208 == 0) {
        gmk::ScriptParam param;
        param.mState = 3;
        param.mUnk10 = chara;
        ball->ScriptTrigger(&param);
    }
}

void fn_804EFC98() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const SkillEffectData* data = (const SkillEffectData*)getCryptInstance()->GetBuffer();
    CharaTask* chara = lbl_8087F610->GetTarget(data->mChara);
    if (BattleTask::instance_ == 0) {
        return;
    }
    const db::Skill* skill = db::GetSkill(data->mSkill);
    if (skill == 0) {
        return;
    }
    EventHookList::Instance().SetEnabled(0);
    BattleTask::GetInstance()->fn_800FB1BC(chara, skill, data->mPosition, data->mDirection, 0, data->mUnk1C_8000, 1.0f);
    EventHookList::Instance().SetEnabled(1);
}

// Message 0x1030.
void fn_804EFE9C(PlayerInfo* player) {
    if (lbl_8087F628 != 0 && getCryptInstance() != 0 && getCryptInstance()->GetBuffer() != 0) {
        const VoiceData* data = (const VoiceData*)getCryptInstance()->GetBuffer();
        if (GameVoice::instance_ != 0) {
            GameVoice::instance_->fn_803E9B7C(data->mVoice, data->mUnk04, 1, 1.0f);
        }
    }
}

// The middle of a character as the hits see it. Inlined twice in 0x804EFF78, the name is descriptive.
inline atn::Vector3 GetHitCenter(CharaTask* chara) {
    atn::Vector3 center;
    if (chara->mUnk12A8_20) {
        atn::Vector3 start = chara->mColliCapsule.GetStart();
        atn::Vector3 end = chara->mColliCapsule.GetEnd();
        float height = 0.5f * (end.y - start.y);
        center = chara->mColliCapsule.GetStart();
        center.y += height;
    } else {
        center = chara->fn_80148B0C(0)->mPosition;
    }
    return center;
}

// Messages 0x1021 and 0x1022.
void fn_804EFF78(PlayerInfo* player, unsigned char type) {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 10) {
        return;
    }
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const HitData* data = (const HitData*)getCryptInstance()->GetBuffer();
    CharaTask* attacker = lbl_8087F610->GetTarget(data->mAttacker);
    CharaTask* target = lbl_8087F610->GetTarget(data->mTarget);
    if (target == 0) {
        return;
    }
    if (BattleTask::instance_ != 0 && fn_8021A684(db::GetSkill(data->mSkill))) {
        BattleTask::instance_->fn_80102EAC(target, attacker, 90, -1);
        BattleTask::instance_->fn_801031D0(attacker, target, 0);
    }
    EventHookList::Instance().SetEnabled(0);
    if (attacker != 0) {
        attacker->mStatus.mUnk304.clear();
        for (unsigned int i = 0; i < data->mSPs.size(); i++) {
            if (data->mSPs[i].mUnk00 != 0) {
                attacker->mStatus.AddUnk304(data->mSPs[i]);
                BattleTask::instance_->fn_80109864(&data->mSPs[i], attacker);
            }
        }
    }
    DamageResult result;
    if (type == 10) {
        const db::Skill* skill = db::GetSkill(data->mSkill);
        if (skill != 0) {
            unsigned int flags = data->mFlags;
            if (target != 0 && target->mType == 0) {
                if ((flags & 8) != 8 && target->mUnk12A7_20) {
                    bool guard = target->mStatus.fn_8013A16C(0x80000) || target->mStatus.fn_8013A16C(0x1000000);
                    if (!guard && (flags & 0x400000) != 0x400000) {
                        flags |= 8;
                    }
                }
                if ((flags & 0x400) != 0x400 && target->mCtrlMode == 6 &&
                    (target->mUnk560 == 2 || target->mUnk560 == 1)) {
                    flags |= 0x400;
                }
            }
            if ((skill->mUnkAC & 0x8000) == 0x8000 && (target->mUnk54C & 0x1000000) != 0x1000000) {
                if (target->mUnk1208 != 0) {
                    EventHookList::Instance().SetEnabled(1);
                    target->fn_801750FC();
                    EventHookList::Instance().SetEnabled(0);
                }
                target->fn_8016D0A0(1);
            }
            int damage = 1;
            if (skill->mId != 327) {
                if (attacker != 0) {
                    target->fn_80150460(attacker, data->mUnk0C);
                }
                result.mUnk10 = target->mUnkFE4;
                SkillOption option;
                option.mUnk00 = target->mUnkFE4;
                option.mUnk04 = data->mUnk08;
                if (target->mStatus.fn_8013A16C(0x20) && skill->mId != 10001) {
                    damage = 0;
                }
                if ((target->mStatus.mUnk14 & 1) == 1 &&
                    (fn_8021A8D0(skill) || skill->mId == 322 || skill->mId == 305)) {
                    damage = 0;
                }
                if (damage) {
                    fn_8003EA3C(&result, skill, attacker, target, flags, &option, 0, 0);
                    if (lbl_8087F610->mMode540 == GAME_MODE_RAID && attacker != 0 &&
                        attacker->mStatus.fn_80133EE8(35) != 0 && !target->mStatus.fn_8013A16C(0x20)) {
                        DamageResult extra;
                        extra.mKind = 1;
                        int percent = attacker->mStatus.fn_80133F18(35, -1);
                        float rate = percent > 0 ? percent / 100.0f : 2.0f;
                        extra.mAmount -= (int)(result.mAmount * rate);
                        target->mStatus.fn_8012DF7C(extra.mAmount, 0, 0);
                        atn::Vector3 position = target->mPosition;
                        position += atn::Vector3(0.0f, 10.0f, 0.0f);
                        BattleTask::instance_->fn_80108C10(extra, position, target, target, 0, 0);
                    }
                }
                if (attacker != 0 && fn_8021A77C(skill)) {
                    AttackInfo info;
                    atn::Vector3 direction = attacker->mPosition - GetHitCenter(target);
                    if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                        direction.fn_800F7FF0();
                        direction *= target->mUnk5B0;
                    } else {
                        direction.x = 0.0f;
                        direction.y = 0.0f;
                        direction.z = target->mUnk5B0;
                        direction.fn_80011410(atn::EulerMatrix(target->mRotation));
                    }
                    info.mUnk1C = direction + GetHitCenter(target);
                    info.mUnk28 = -direction.GetNormalize();
                    info.mAttacker = attacker;
                    info.mTarget = target;
                    info.mSkill = skill;
                    info.mUnk44 = 0;
                    info.mUnk0C = flags;
                    info.mUnk94 = flags;
                    if ((flags & 8) == 8) {
                        info.mUnk84 = 1;
                    } else {
                        info.mUnk84 = 0;
                    }
                    if (BattleTask::instance_ != 0) {
                        BattleTask::instance_->fn_801018E4(info);
                        BattleTask::instance_->fn_80101CDC(info);
                    }
                    if (result.mAmount > 0) {
                        target->mUnkC4C = 0;
                    }
                }
            }
            if ((skill->mUnk90 & 0x4000) == 0x4000 && target->mStatus.fn_8013A16C(0x4000)) {
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(atn::RotMatrixY(target->mRotation.y));
                target->fn_801681B0(-direction, 0, (skill->mUnkAC >> 9) & 1);
            }
            if (damage) {
                BattleTask* battle = BattleTask::instance_;
                if (battle != 0 && (skill->mUnkAC & 0x80000) != 0x80000 && skill->mType != 6 && skill->mType != 5 &&
                    skill->mType != 3 && skill->mId != 6004 && skill->mId != 20428) {
                    battle->fn_80108C10(result, target->vfunc41(), attacker, 0, flags, 0);
                }
            }
        }
    } else if (type == 11) {
        const db::Item* item = db::GetItem(data->mSkill);
        if (item != 0) {
            fn_8003F1E4(&result, item, attacker, target, data->mFlags);
        }
    }
    EventHookList::Instance().SetEnabled(1);
    if (target->mStatus.fn_8013A16C(0x20)) {
        if (!(target->mCtrlMode == 6 && (target->mUnk560 == 23 || target->mUnk560 == 59))) {
            target->fn_8015E7A0(atn::Vector3(0.0f, 0.1f, 0.0f), -1, 0);
        }
        target->SetDead();
    }
    PlayerInfo* targetPlayer = lbl_8087F610->fn_804EB7C8(target);
    ListEntry* entry = lbl_8087F610->fn_804EB818(target);
    // The console that moves the target counts the defeat.
    if ((targetPlayer != 0 && (targetPlayer->mUnk0D0_40000000 == 1 || lbl_8087F610->fn_804EB4B0(targetPlayer))) ||
        (entry != 0 && entry->mValid == 1)) {
        if (result.mUnk1C_80) {
            lbl_8087F610->fn_804E8BF8(attacker, target);
            if (lbl_8087F610->fn_804EB7C8(attacker) != 0 && lbl_8087F610->fn_804EB7C8(target) != 0) {
                FuncPacket<DamagedData> packet(0x1011);
                DamagedData* defeat = packet.GetData();
                defeat->mAttacker = data->mAttacker.mId;
                defeat->mTarget = data->mTarget.mId;
                fn_8050E098(getCryptInstance(), data->mAttacker.mId & 0xF, 0x1011, defeat, 1);
            }
        }
    }
}

// Message 0x1001.
void fn_804F106C() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const int* data = (const int*)getCryptInstance()->GetBuffer();
    lbl_8087F610->mRule.mStage = *data;
}

// Message 0x1002.
void fn_804F1128() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const int* data = (const int*)getCryptInstance()->GetBuffer();
    lbl_8087F610->mRule.mUnk564 = *data;
    if (lbl_8087F610->mState.mState == STATE_PLAY && lbl_8087F610->mMode540 == GAME_MODE_RAID) {
        if (GameBgm::instance_ != 0) {
            GameBgm::instance_->ChangeBgm(1341, 0.7f, 15, 1, 0);
        }
        unsigned int flags = lbl_8087F628->GetUserData()->mSetting.mHelpFlags;
        if ((flags & 1) == 1 && (flags & 2) == 2) {
            return;
        }
        if ((flags & 1) != 1) {
            lbl_8087F628->GetUserData()->mSetting.mHelpFlags |= 1;
        } else if ((flags & 2) != 2) {
            lbl_8087F628->GetUserData()->mSetting.mHelpFlags |= 2;
        }
        if (GameTask::instance_ != 0) {
            SetConfig::instance_->mUnk7C = 1;
            GameTask::instance_->fn_803750E4(432);
            SetConfig::instance_->mUnk7C = 0;
        }
    }
}

// Message 0x1003.
void fn_804F12A4() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const int* data = (const int*)getCryptInstance()->GetBuffer();
    lbl_8087F610->mRule.mScoreLimit = *data;
}

// Message 0x1004.
void fn_804F1360() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const RuleData* data = (const RuleData*)getCryptInstance()->GetBuffer();
    lbl_8087F610->mRule.mUnk560 = data->mStage;
    lbl_8087F610->mRule.mUnk564 = data->mTimeLimit;
    lbl_8087F610->mRule.mScoreLimit = data->mScoreLimit;
    memcpy(lbl_8087F610->mRule.mUnk56C, data->mUnk0C, sizeof(data->mUnk0C));
    memcpy(lbl_8087F610->mRule.mUnk58C, data->mUnk2C, sizeof(data->mUnk2C));
    lbl_8087F610->mRule.mRandom = data->mRandom;
    lbl_8087F610->mRule.mUnk5AC = 1;
}

void fn_804F147C(PlayerInfo* player) {
    player->mReady = 1;
}

void fn_804F148C(PlayerInfo* player) {
    player->mReady = 0;
}

void fn_804F149C(PlayerInfo* player) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const int* data = (const int*)getCryptInstance()->GetBuffer();
    player->mTeam = *data;
}

// Messages 0x1008 and 0x102C.
void fn_804F1568(PlayerInfo* player, unsigned char type) {
    if (lbl_8087F610->mUnk999C == 1) {
        return;
    }
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const PlayerStateData* data = (const PlayerStateData*)getCryptInstance()->GetBuffer();
    player->mReady = data->mFlags.mReady;
    player->mMapVote = data->mFlags.mMapVote;
    player->mMapNumber = data->mFlags.mMapNumber;
    player->mUnk0D0_00000002 = data->mFlags.mUnk0D0_00000002;
    if (lbl_8087F628->IsHost(player->mId) == 1) {
        player->mSetting = data->mSetting;
        player->mTeam = data->mFlags.mTeam;
        player->mUnk0D0_00000C00 = data->mFlags.mUnk0D0_00000C00;
    }
    if (type == 44) {
        const LobbyStateData* data = (const LobbyStateData*)getCryptInstance()->GetBuffer();
        if (lbl_8087F610->fn_804EB874() != 0) {
            for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
                PlayerInfo* other = lbl_8087F610->GetPlayer(i);
                if (other != 0) {
                    other->mTeam = data->mTeams[i];
                    other->mSetting.mChara = data->mCharas[i];
                }
            }
        }
    } else {
        PlayerInfo* own = lbl_8087F610->fn_804EB874();
        if (own != 0) {
            own->mUnkD53 |= 1 << player->mId;
        }
    }
}

// Message 0x1009.
void fn_804F1954(PlayerInfo* player) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const EquipData* data = (const EquipData*)getCryptInstance()->GetBuffer();
    switch (data->mSlot) {
    case 0:
        (EquipBase&)player->mEquip0 = data->mBase;
        break;
    case 1:
        (EquipBase&)player->mEquip1 = data->mBase;
        break;
    case 2:
        (EquipBase&)player->mEquip2 = data->mBase;
        break;
    case 3:
        (EquipBase&)player->mEquip3 = data->mBase;
        break;
    }
}

// Message 0x100A.
void fn_804F1CA4(PlayerInfo* player) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const WeaponData* data = (const WeaponData*)getCryptInstance()->GetBuffer();
    player->mWeapon[data->mSlot] = data->mWeapon;
}

// Message 0x100B.
void fn_804F1D74(PlayerInfo* player) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const PlayerStatus* data = (const PlayerStatus*)getCryptInstance()->GetBuffer();
    player->mStatus = *data;
}

void fn_804F1F28(PlayerInfo* player) {
    player->mLoaded = 1;
}

// Message 0x1013: the match is over for a player.
void fn_804F1F38(PlayerInfo* player) {
    Manager2* manager = lbl_8087F610;
    player->mPlayEnd = 1;
    if (player->mChara != 0) {
        player->mChara->SetTaskPause(0);
    }
    for (int i = 0; i < (int)manager->mPlayers.size(); i++) {
        PlayerInfo* other = &manager->mPlayers[i];
        if (manager->fn_804EB484(other) && (unsigned char)(other->mId & 0xF) == player->mId) {
            other->mPlayEnd = 1;
            if (other->mChara != 0) {
                other->mChara->SetTaskPause(0);
            }
        }
    }
    lbl_8087F610->mLoadSequences[player->mId & 0xF] = 1;
}

// Messages 0x101A and 0x101B.
void fn_804F2044(unsigned char type) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const CharaData* data = (const CharaData*)getCryptInstance()->GetBuffer();
    if (!data->mChara.mUnk12_02) {
        PlayerInfo* player = lbl_8087F610->FindComputerPlayer(data->mId);
        fn_8050E630(getCryptInstance(), player != 0, "enemy_status\n");
        if (data->mId != lbl_8087F628->GetMyId() && player->mChara != 0) {
            fn_804CF640(&data->mChara, player->mChara);
        }
    } else {
        BattleCharaTask* chara = (BattleCharaTask*)lbl_8087F610->mEntries[data->mId].mChara;
        if (chara != 0) {
            fn_804CF640(&data->mChara, chara);
            if (type == 26) {
                switch (chara->mUnk146C) {
                case SpecialEnemyBase::TYPE_EM203_RED_MP:
                case SpecialEnemyBase::TYPE_EM204_BIG:
                case SpecialEnemyBase::TYPE_EM204_MP:
                case SpecialEnemyBase::TYPE_EM205:
                case SpecialEnemyBase::TYPE_EM206_MP:
                case SpecialEnemyBase::TYPE_EM302_MP:
                case SpecialEnemyBase::TYPE_EM303_MP:
                case SpecialEnemyBase::TYPE_EM305_MP:
                case SpecialEnemyBase::TYPE_EM306:
                case SpecialEnemyBase::TYPE_EM309_SIMPLE: {
                    const EnemyData* enemy = (const EnemyData*)getCryptInstance()->GetBuffer();
                    ((SpecialEnemyBase*)chara)->SetSyncState((const SpecialEnemyBase::SyncState*)enemy->mSync);
                    break;
                }
                }
            }
        }
    }
}

// Message 0x101C.
void fn_804F225C() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const StatusData* data = (const StatusData*)getCryptInstance()->GetBuffer();
    if (!data->mIsEntry) {
        PlayerInfo* player = lbl_8087F610->FindComputerPlayer(data->mId);
        fn_8050E630(getCryptInstance(), player != 0, "enemy_sync\n");
        if (player->mChara != 0) {
            player->mChara->mStatus.mHP = data->mHP;
        }
        player->mScore.fn_8050128C((short)data->mScore);
        player->mUnkE0 = data->mUnk06;
        player->mUnkE4 = data->mUnk07;
        player->mUnk0D0_00002000 = data->mUnk08_40;
        player->mUnk0D0_00001000 = data->mUnk08_20;
    } else {
        ListEntry* entry = &lbl_8087F610->mEntries[data->mId];
        CharaTask* chara = entry->mChara;
        if (chara != 0) {
            lbl_8087F610->mUnk99BC = 1;
            if (chara->mStatus.fn_8013A16C(0x20) && data->mHP > 0) {
                fn_805011D0(entry);
            } else if (!chara->mStatus.fn_8013A16C(0x20) && data->mHP <= 0) {
                fn_805010C4(entry);
            }
            lbl_8087F610->mUnk99BC = 0;
            chara->mStatus.mHP = data->mHP;
        }
    }
}

// Messages 0x101D and 0x101E.
void fn_804F2454(unsigned char type) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const CharaMoveData* data = (const CharaMoveData*)getCryptInstance()->GetBuffer();
    if (!data->mIsEntry) {
        PlayerInfo* player = lbl_8087F610->FindComputerPlayer(data->mId);
        fn_8050E630(getCryptInstance(), player != 0, "enemy_update_loc(%x)(%x)(%x)\n", data->mId,
                    lbl_8087F610->mUnk5C0, lbl_8087F610->mState);
        if (fn_804EE4F4(player, (const CharaMoveData*)getCryptInstance()->GetBuffer()) == true) {
            const CharaMoveData* move = (const CharaMoveData*)getCryptInstance()->GetBuffer();
            fn_804CF198(&move->mMotion, player->mChara->GetModel(), 0);
            player->mChara->GetModel()->SetUnk34C(1);
        }
    } else {
        CharaTask* chara = lbl_8087F610->mEntries[data->mId].mChara;
        if (chara != 0) {
            chara->mPosition = data->mPosition;
            atn::Vector3 move = data->mMove;
            if (move.GetSquareLength() > 900.0f) {
                chara->mUnk13D8 = lbl_807C7030;
            } else {
                chara->mUnk13D8 = move;
            }
            chara->mRotation = atn::Vector3(0.0f, data->mAngle, 0.0f);
            chara->mUnk13E4 = data->mTurn;
            chara->mUnk13E8 = atn::Vector3(HalfToFloat(data->mUnk18.x), HalfToFloat(data->mUnk18.y), HalfToFloat(data->mUnk18.z));
            atn::Vector3 direction(HalfToFloat(data->mUnk1E.x), HalfToFloat(data->mUnk1E.y), HalfToFloat(data->mUnk1E.z));
            if (direction.fn_801A03E8(chara->mUnkFA4) > 0.707107f) {
                direction = chara->mUnkFA4 + (direction - chara->mUnkFA4) * 0.5f;
            }
            chara->mUnkFA4 = direction;
            chara->mUnk12A7_02 = 1;
            if (type == 29) {
                const CharaMoveData* move = (const CharaMoveData*)getCryptInstance()->GetBuffer();
                fn_804CF198(&move->mMotion, chara->GetModel(), 0);
                chara->GetModel()->SetUnk34C(1);
                if (!chara->GetModel()->mMotionSets[0].mLoop &&
                    chara->GetModel()->GetMotionNo(0) != chara->mMotionCommand.mUnk04 &&
                    chara->GetModel()->GetMotionFrame(0) > 0.0f) {
                    // The commands of the frames that were left out.
                    float frame = chara->GetModel()->GetMotionFrame(0);
                    float speed = chara->GetModel()->GetMotionSpeed(0);
                    chara->GetModel()->mMotionSets[0].mFrame = 0.0f;
                    chara->GetModel()->mMotionSets[0].mSpeed = frame;
                    fn_8012111C(&chara->mMotionCommand);
                    chara->GetModel()->mMotionSets[0].mFrame = frame;
                    chara->GetModel()->mMotionSets[0].mSpeed = speed;
                }
            }
        }
    }
}

void fn_804F2998() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const EnemyHitData* data = (const EnemyHitData*)getCryptInstance()->GetBuffer();
    CharaTask* attacker = lbl_8087F610->GetTarget(data->mAttacker);
    BattleCharaTask* target = (BattleCharaTask*)lbl_8087F610->GetTarget(data->mTarget);
    if (target != 0 && !target->mUnk12A7_04) {
        switch (target->mUnk146C) {
        case SpecialEnemyBase::TYPE_EM203_RED_MP:
        case SpecialEnemyBase::TYPE_EM204_BIG:
        case SpecialEnemyBase::TYPE_EM204_MP:
        case SpecialEnemyBase::TYPE_EM205:
        case SpecialEnemyBase::TYPE_EM206_MP:
        case SpecialEnemyBase::TYPE_EM302_MP:
        case SpecialEnemyBase::TYPE_EM303_MP:
        case SpecialEnemyBase::TYPE_EM305_MP:
        case SpecialEnemyBase::TYPE_EM306:
        case SpecialEnemyBase::TYPE_EM309_SIMPLE: {
            AttackInfo info;
            info.mSkill = db::GetSkill(data->mSkill);
            info.mAttacker = attacker;
            info.mTarget = target;
            info.mUnk94 = data->mUnk04;
            info.mUnk44 = data->mUnk08_F0000000;
            info.mUnk3C = data->mUnk08_0F000000;
            info.mUnk40 = data->mUnk08_00FF0000;
            info.mUnk48 = data->mUnk08_00008000;
            target->DamagedSub(info);
            break;
        }
        }
    }
}

// Message 0x1028.
void fn_804F2C48(PlayerInfo* player) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const int* data = (const int*)getCryptInstance()->GetBuffer();
    if (player->mChara != 0) {
        if (*data > 0) {
            player->mChara->fn_8014F698(0, *data, 0);
        } else {
            player->mChara->fn_8014F960(0);
        }
    }
}

void fn_804F2CE8() {
}

void fn_804F2CEC(unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    fn_8050A730(id, (const unsigned char*)getCryptInstance()->GetBuffer());
}

void fn_804F2DB0(unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    fn_8050A964(id, 0);
}

void fn_804F2E40(unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    fn_8050A984(id, 0);
}

void fn_804F2ED0(unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    fn_8050A994(id, (const unsigned char*)getCryptInstance()->GetBuffer());
}

void fn_804F2F94(unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    fn_8050A7F8(id, 0);
}

void fn_804F3024(unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    fn_8050A8A8(id, 0);
}

// Message 0x1033.
void fn_804F30B4() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const signed char* data = (const signed char*)getCryptInstance()->GetBuffer();
    lbl_8087F610->mRule.mUnk5A0 = *data;
}

// Message 0x1034.
void fn_804F3174() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const SlotData* data = (const SlotData*)getCryptInstance()->GetBuffer();
    memcpy(lbl_8087F610->mSlotIds, data->mIds, sizeof(data->mIds));
    memcpy(lbl_8087F610->mSlotCharas, data->mCharas, sizeof(data->mCharas));
}

// Message 0x1035: the answer to a message.
void fn_804F325C() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const AnswerData* data = (const AnswerData*)getCryptInstance()->GetBuffer();
    PendingMessage* pending = lbl_8087F610->FindPending(data->mSequence);
    if (pending != 0) {
        pending->mState = PendingMessage::ANSWERED;
        pending->mTime = 300;
        memcpy(pending->mUnk0C, data->mValues, sizeof(pending->mUnk0C));
    }
}

// Message 0x1036: a player wants to change the team.
void fn_804F34B8(PlayerInfo* player, unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) {
        const TeamData* data = (const TeamData*)getCryptInstance()->GetBuffer();
        FuncPacket<AnswerData> packet(0x1035);
        AnswerData* answer = packet.GetData();
        answer->mSequence = data->mSequence;
        answer->mValues[0] = lbl_8087F610->fn_804DD9D0(player, data->mTeam);
        fn_8050E098(getCryptInstance(), id, 0x1035, answer, 1);
        lbl_8087F610->mUnk99B0 = 1;
        lbl_8087F610->mUnk99B1 = id;
        lbl_8087F610->mUnk99B4 = 1;
    }
}

void fn_804F36F8() {
}

// Message 0x1039: a player has chosen a character.
void fn_804F36FC(PlayerInfo* player) {
    if (lbl_8087F610->mUnk999C == 1) {
        return;
    }
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    if (lbl_8087F628->IsHost(lbl_8087F628->GetMyId())) {
        const signed char* data = (const signed char*)getCryptInstance()->GetBuffer();
        player->mSetting.mChara = *data;
        player->mPrevChara = *data;
    }
}

// Message 0x103A: a player gets or loses the protection.
void fn_804F3884() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const PlayerFlagData* data = (const PlayerFlagData*)getCryptInstance()->GetBuffer();
    PlayerInfo* player = lbl_8087F610->fn_804DD15C(data->mId);
    unsigned char on = data->mOn;
    if (player != 0 && player->mChara != 0) {
        if (on) {
            player->mUnkD4C |= 0xC00;
            CharaTask* chara = player->mChara;
            if (chara != 0) {
                const db::Skill* skill = db::GetSkill(20417);
                player->mChara->fn_80178668(skill, 0, 9999, chara, 0);
            }
        } else {
            player->mUnkD4C &= ~0xC00;
            CharaTask* chara = player->mChara;
            if (chara != 0) {
                const db::Skill* skill = db::GetSkill(20417);
                player->mChara->fn_80178864(skill, chara);
            }
        }
    }
}

// Message 0x103B: a player dies or comes back.
void fn_804F39D8() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const PlayerLifeData* data = (const PlayerLifeData*)getCryptInstance()->GetBuffer();
    PlayerInfo* player = lbl_8087F610->fn_804DD15C(data->mId);
    if (player == 0) {
        return;
    }
    if (data->mDead) {
        if (player->mChara != 0) {
            player->mChara->mStatus.mUnk224 = data->mUnk02;
            player->mChara->mStatus.mUnk0C |= 0x20;
        }
    } else if (player->mChara != 0) {
        fn_805011D0(player);
        player->mChara->mStatus.mUnk0C &= ~0x20;
    }
}

// Message 0x103C.
void fn_804F3AF4() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const unsigned char* data = (const unsigned char*)getCryptInstance()->GetBuffer();
    lbl_8087F610->mRule.mUnk5A8 = *data;
}

// Message 0x103D: the characters go back to their start positions.
void fn_804F3BB0() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
        PlayerInfo* player = lbl_8087F610->GetPlayer(i);
        if (player->mValid && player->mChara != 0 &&
            (player->mUnk0D0_40000000 == 1 || lbl_8087F610->fn_804EB4B0(player))) {
            lbl_8087F610->fn_804EAA88(player->mChara, 1, 0);
        }
    }
}

// Message 0x103E.
void fn_804F3D84(PlayerInfo* player) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const VoiceNoData* data = (const VoiceNoData*)getCryptInstance()->GetBuffer();
    lbl_8087F610->fn_804F50E0(player, data->mChara, data->mNo);
}

// Message 0x103F: an enemy comes back.
void fn_804F3E54() {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const int* data = (const int*)getCryptInstance()->GetBuffer();
    if (*data < 0 || (int)lbl_8087F610->mEntries.size() <= *data) {
        return;
    }
    ListEntry* entry = &lbl_8087F610->mEntries[*data];
    if (entry->mChara != 0) {
        fn_805011D0(entry);
    }
}

// A player has defeated another one.
void fn_804F3EF0() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const DamagedData* data = (const DamagedData*)getCryptInstance()->GetBuffer();
    PlayerInfo* attacker = lbl_8087F610->fn_804DD15C(data->mAttacker);
    PlayerInfo* target = lbl_8087F610->fn_804DD15C(data->mTarget);
    if (attacker != 0 && target != 0 && attacker->mChara != 0 && target->mChara != 0 &&
        !attacker->mChara->fn_8016F3D0(target->mChara, 1)) {
        int score = 10;
        if (lbl_8087F610->fn_804EB484(target)) {
            score >>= 1;
        }
        if (lbl_8087F610->IsLastMinute()) {
            score *= 2;
        }
        score += lbl_8087F610->GetTeamDifference(attacker->mChara, target->mChara) * 5;
        PlayerScore old = attacker->mScore;
        lbl_8087F610->fn_804DB1C8(attacker->mChara, score);
        if (old.mScore < attacker->mScore.mScore) {
            attacker->mUnkE0++;
        }
        if (attacker == lbl_8087F610->fn_804EB874()) {
            lbl_8087F610->fn_804E82C8(lbl_8087F628->GetUserData()->mSetting.mUnkB8[3]);
        }
    }
}

// Message 0x1012: the item that a player has won.
void fn_804F472C() {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const LobbySequenceData* data = (const LobbySequenceData*)getCryptInstance()->GetBuffer();
    if (data->mId <= 7) {
        lbl_8087F610->mResult.mUnk9694[data->mId] = data->mResult;
    }
}

// Messages 0x1040 and 0x1048.
void fn_804F4800(PlayerInfo* player, unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    if (lbl_8087F610->mState.mState == STATE_PLAY && lbl_8087F610->mUnk50C != 0) {
        return;
    }
    const LobbyData* data = (const LobbyData*)getCryptInstance()->GetBuffer();
    for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
        PlayerInfo* other = lbl_8087F610->GetPlayer(i);
        other->mPrevChara = data->mPrevCharas[i];
        other->mPrevTeam = data->mPrevTeams[i];
    }
    if (data->mType != 2) {
        lbl_8087F610->mRule.mStage = data->mStage;
    }
    lbl_8087F610->mRule.mUnk564 = data->mTimeLimit;
    lbl_8087F610->mRule.mUnk5A0 = (signed char)data->mUnk66;
    lbl_8087F610->mRule.mUnk5A8 = data->mUnk67;
    lbl_8087F610->mMode540 = data->mMode;
    lbl_8087F610->SetUnk5A4(data->mUnk6B);
    lbl_8087F610->mRule.mUnk5B0 = data->mUnk08;
    lbl_8087F610->mState.mUnk0C = data->mUnk64;
    player->mReady = data->mFlags.mReady;
    player->mMapVote = data->mFlags.mMapVote;
    player->mMapNumber = data->mFlags.mMapNumber;
    player->mUnk0D0_00000002 = data->mFlags.mUnk0D0_00000002;
    if (lbl_8087F628->IsHost(player->mId) == 1) {
        player->mSetting = data->mSetting;
        player->mTeam = data->mFlags.mTeam;
        player->mUnk0D0_00000C00 = data->mFlags.mUnk0D0_00000C00;
    }
    if (lbl_8087F610->fn_804EB874() != 0) {
        for (int i = 0; i < lbl_8087F610->GetPlayerNum(); i++) {
            PlayerInfo* other = lbl_8087F610->GetPlayer(i);
            if (other != 0) {
                other->mTeam = data->mTeams[i];
                other->mSetting.mChara = (signed char)data->mCharas[i];
            }
        }
    }
    lbl_8087F610->mRule.mUnk5B4 = data->mUnk69;
    switch (data->mType) {
    case 0: {
        FuncPacket<AnswerData> packet(0x1035);
        AnswerData* answer = packet.GetData();
        answer->mSequence = data->mSequence;
        fn_8050E098(getCryptInstance(), id, 0x1035, answer, 1);
        lbl_8087F610->mUnk99B0 = 1;
        lbl_8087F610->mUnk99B1 = id;
        lbl_8087F610->mUnk99B4 = 1;
        if (lbl_8087F5C4 != 0) {
            lbl_8087F5C4->SetUnkF90(2);
        }
        break;
    }
    case 1:
        lbl_8087F610->mUnk9A74[0] = 1;
        break;
    }
}

// Message 0x1041.
void fn_804F4CBC(unsigned int id) {
    if (lbl_8087F628 == 0 || getCryptInstance() == 0 || getCryptInstance()->GetBuffer() == 0) {
        return;
    }
    const SequenceData* data = (const SequenceData*)getCryptInstance()->GetBuffer();
    FuncPacket<AnswerData> packet(0x1035);
    AnswerData* answer = packet.GetData();
    answer->mSequence = data->mSequence;
    fn_8050E098(getCryptInstance(), id, 0x1035, answer, 1);
    lbl_8087F610->mUnk99B0 = 1;
    lbl_8087F610->mUnk99B1 = id;
    lbl_8087F610->mUnk99B4 = 1;
}

// Message 0x1042.
void fn_804F4E20(unsigned int id) {
    if (id < PLAYER_MAX) {
        lbl_8087F610->SetSyncFlag(id, 1);
    }
}

// Message 0x1043.
void fn_804F4E44() {
    const ScoreData* data = (const ScoreData*)getCryptInstance()->GetBuffer();
    for (int i = 0; i < PLAYER_MAX; i++) {
        PlayerInfo* player = lbl_8087F610->GetPlayer(i);
        if (player != 0) {
            player->mScore.fn_8050128C(data->mScores[i]);
        }
    }
    lbl_8087F610->mResult.mUnk00 = data->mResult;
    lbl_8087F610->mUnk534 = data->mResult == 1;
    lbl_8087F610->mUnk50C = 3;
}

// Message 0x1044.
void fn_804F4F44(unsigned int id) {
    if (id < PLAYER_MAX) {
        lbl_8087F610->SetUnk9A34(id, 1);
    }
}

// Message 0x1045: the match starts.
void fn_804F4F68() {
    lbl_8087F610->mState = 29;
    fn_804AF520(lbl_8087F59C, 16);
    lbl_8087F5A8->SetTaskPause(0);
    fn_804B50C0(lbl_8087F5A8, 1);
    fn_804B6204(lbl_8087F5A8, lbl_8087F610->mRule.mUnk564);
}

// Message 0x1046: a player asks for the time.
void fn_804F4FC8(unsigned int id) {
    if (lbl_8087F610->mState.mState != STATE_PLAY) {
        return;
    }
    const SequenceData* data = (const SequenceData*)getCryptInstance()->GetBuffer();
    s64 time = OSGetTime() - lbl_8087F610->mStartTime;
    FuncPacket<TimeAnswerData> packet(0x1035);
    TimeAnswerData* answer = packet.GetData();
    answer->mSequence = data->mSequence;
    answer->mTime = time;
    fn_8050E098(getCryptInstance(), id, 0x1035, answer, 1);
}

void fn_804F50C8() {
    if (lbl_8087F5C4 != 0) {
        lbl_8087F5C4->SetUnkF90(1);
    }
}

// Shows a text that a player has said or that tells who has defeated whom. The numbers from 22 on are no characters:
// both players are in no.
int Manager2::fn_804F50E0(PlayerInfo* player, unsigned short chara, unsigned short no) {
    if (mState.mState != STATE_LOBBY) {
        if (chara == -1 || player == 0) {
            return 0;
        }
        if (LogMessageTask::instance_ == 0) {
            return 0;
        }
        wchar_t text[256];
        text[0] = 0;
        PlayMessage* voice = mMessages.Get(chara, no);
        if (voice != 0) {
            const atn::net::Manager::Player* console = ((const ManagerMP*)lbl_8087F628)->GetPlayer(player->mId);
            if (console != 0) {
                atn::swprintf(text, L"%ls: %ls", console->mName, voice->GetText());
                text[63] = 0;
                int color;
                if (player == fn_804EB874()) {
                    color = 0xAAFFFFAA;
                } else {
                    color = -1;
                }
                LogMessageTask::instance_->fn_8047961C(text, color, 0, 9);
            }
        } else {
            int own = 0;
            int type = chara - 22;
            if (type == 0) {
                PlayerInfo* attacker = fn_804DD15C(no >> 8);
                PlayerInfo* target = fn_804DD15C(no & 0xFF);
                if (attacker != 0 && target != 0 && attacker->mChara != 0 && target->mChara != 0) {
                    if (!IsEnemy(target)) {
                        own = 1;
                        atn::swprintf(text, lbl_8087F1E4->GetText(8), attacker->mChara->GetIdTable()->mName,
                                      target->mChara->GetIdTable()->mName);
                    } else {
                        atn::swprintf(text, lbl_8087F1E4->GetText(7), attacker->mChara->GetIdTable()->mName,
                                      target->mChara->GetIdTable()->mName);
                    }
                }
            } else if (type == 1) {
                PlayerInfo* attacker = fn_804DD15C(no >> 8);
                ListEntry* target = &mEntries[no & 0xFF];
                if (attacker != 0 && target != 0 && attacker->mChara != 0 && target->mChara != 0) {
                    atn::swprintf(text, lbl_8087F1E4->GetText(7), attacker->mChara->GetIdTable()->mName,
                                  target->mChara->GetIdTable()->mName);
                }
            } else if (type == 2) {
                ListEntry* attacker = &mEntries[no >> 8];
                PlayerInfo* target = fn_804DD15C(no & 0xFF);
                own = 1;
                if (attacker != 0 && target != 0 && attacker->mChara != 0 && target->mChara != 0) {
                    atn::swprintf(text, lbl_8087F1E4->GetText(8), attacker->mChara->GetIdTable()->mName,
                                  target->mChara->GetIdTable()->mName);
                }
            }
            if (text[0] != 0) {
                LogMessageTask::instance_->fn_8047961C(text, -1, own, 9);
            }
        }
    } else {
        D2AMpMenuLobby* lobby = lbl_8087F5C4;
        if (lobby == 0) {
            return 0;
        }
        int screen = lobby->GetState();
        if (screen != 2 && !(3 <= screen && screen <= 6)) {
            return 0;
        }
        if (chara != 0xFFFF) {
            PlayMessage* voice = mMessages.Get(chara, no);
            if (voice == 0) {
                return 0;
            }
            lbl_8087F5C4->fn_804C2D5C(player, voice->GetText(), voice->mTime + 10, 0);
        } else {
            if (lbl_8087F86C == 0) {
                return 0;
            }
            unsigned short index = no - 223;  // the texts of the menu are 223 to 229
            if (index > 6) {
                return 0;
            }
            const wchar_t* text = lbl_8087F86C->GetText(no);
            if (text == 0) {
                return 0;
            }
            lobby->fn_804C2D5C(player, text, wcslen(text) + 10, 1);
        }
    }
    return 1;
}

void Manager2::fn_804F5A98() {}

int Manager2::fn_804F5A9C(unsigned char player, int time, unsigned char sequence) {
    PendingMessage* pending = FindFreePending();
    if (pending == 0) {
        return 0;
    }
    pending->mUsed = 1;
    pending->mState = PendingMessage::WAIT;
    pending->mPlayer = player;
    pending->mTime = time;
    pending->mSequence = sequence;
    return 1;
}

int* Manager2::fn_804F5B0C(unsigned char sequence) {
    PendingMessage* pending = FindPending(sequence);
    if (pending == 0) {
        return 0;
    }
    return pending->mUnk0C;
}

int Manager2::fn_804F5CA0(unsigned char sequence) {
    PendingMessage* pending = FindPending(sequence);
    if (pending == 0) {
        return 0;
    }
    pending->mUsed = 0;
    return 1;
}

int Manager2::fn_804F5E3C(unsigned char sequence) {
    PendingMessage* pending = FindPending(sequence);
    if (pending == 0) {
        return PendingMessage::UNKNOWN;
    }
    return pending->mState;
}

void Manager2::fn_804F5FD0() {
    for (int i = 0; i < PENDING_MAX; i++) {
        if (mPending[i].mUsed != 0 && --mPending[i].mTime < 0) {
            if (mPending[i].mState == PendingMessage::WAIT) {
                mPending[i].mState = PendingMessage::FAILED;
                mPending[i].mTime = 150;
            } else {
                mPending[i].mUsed = 0;
            }
        }
    }
}

struct CompareRanking {
    bool operator()(const Ranking::Entry& a, const Ranking::Entry& b) const { return a < b; }
};

// The scores have arrived: sorts them and numbers the places. The service gives the place of the first entry, the
// own one, among all players.
void fn_804F60E4() {
    atn::static_vector<Ranking::Entry, 65>& entries = lbl_8087F5A4->mEntries;
    if (entries.size() == 0) {
        return;
    }
    int id = entries[0].mUnk04;
    int place = entries[0].mPlace;
    std::sort(entries.begin(), entries.end(), CompareRanking());
    int next = 1;
    int same = 0;
    const Ranking::Entry* previous = 0;
    for (unsigned int i = 0; i < entries.size(); i++) {
        Ranking::Entry& entry = entries[i];
        if (previous == 0) {
            entry.mPlace = next;
        } else {
            if (previous->mScore > entry.mScore) {
                next += same + 1;
                same = 0;
            } else {
                same++;
            }
            entry.mPlace = next;
        }
        previous = &entry;
    }
    int own = -1;
    for (unsigned int i = 0; i < entries.size(); i++) {
        if (entries[i].mUnk04 == id) {
            own = i;
            break;
        }
    }
    if (place > 0 && own >= 0) {
        int offset = place - entries[own].mPlace;
        for (unsigned int i = 0; i < entries.size(); i++) {
            entries[i].mPlace = MIN(MAX(entries[i].mPlace + offset, 1), 99999);
        }
    } else {
        for (unsigned int i = 0; i < entries.size(); i++) {
            entries[i].mPlace = MIN(MAX(entries[i].mPlace, 1), 99999);
        }
    }
}

void Manager2::fn_804F60D8(atn::MindowsListener* listener, int** value) {}

void Manager2::fn_804F60DC(atn::MindowsListener* listener, int** value) {}

void Manager2::fn_804F60E0(atn::MindowsListener* listener, int** value) {}

// Debug text with a shadow.
inline void DrawDebugText(const atn::Vector3& position, const char* text, unsigned int color) {
    atn::DrawHelper::instance_->DrawFont(1.0f + position.x, 1.0f + position.y, 0.0f, 16.0f, 16.0f, text, 0xFF000000,
                                         true, 1, 0.0f, false);
    atn::DrawHelper::instance_->DrawFont(position.x, position.y, 0.0f, 16.0f, 16.0f, text, color, true, 1, 0.0f,
                                         false);
}

void Manager2::Draw() {
    if (lbl_8087F628->IsDebugConnection()) {
        atn::DrawHelper::instance_->DrawFontU(450.0f, 30.0f, 0.0f, 16.0f, 16.0f, L"DEBUG CONNECTION", 0x88FFFFFF, true,
                                              1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
    }
    if (mState.mState == STATE_PLAY) {
        fn_804DD15C(lbl_8087F628->GetMyId());
    }
    if (lbl_8087F628->GetUnkC8() >= 11) {
        fn_804F8468();
    }
    if (mControlInfo) {
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            PlayerInfo* player = &mPlayers[i];
            if (player->mChara != 0 && player->mValid) {
                atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(
                    player->mChara->mPosition + atn::Vector3(0.0f, 20.0f, 0.0f));
                if (0.0f <= position.z && position.z <= 1.0f) {
                    char text[256];
                    sprintf(text, "HostID:%d Score:%d", player->mId, player->mScore.GetScore());
                    DrawDebugText(position, text, 0xFFFFAA00);
                    position.y += 16.0f;
                    sprintf(text, "Team:%d Ctrl:%c%c0", player->mChara->mUnkF14,
                            player->mChara->mUnk12A7_04 ? 'N' : 'L', fn_804EB484(player) ? 'B' : ' ');
                    DrawDebugText(position, text, 0xFFFFAA00);
                    position.y += 16.0f;
                }
            }
        }
        for (int i = 0; i < (int)mEntries.size(); i++) {
            ListEntry* entry = &mEntries[i];
            if (entry->mChara != 0) {
                atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(
                    entry->mChara->mPosition + atn::Vector3(0.0f, 20.0f, 0.0f));
                if (0.0f <= position.z && position.z <= 1.0f) {
                    char text[256];
                    // An argument is missing here in the game, too.
                    sprintf(text, "Local:%d Ctrl:%c%c0", entry->mValid, entry->mChara->mUnk12A7_04 ? 'N' : 'L');
                    DrawDebugText(position, text, 0xFFAA00FF);
                    position.y += 16.0f;
                }
            }
        }
    }
}

// Labels of the debug text. The names of the functions are descriptive.
inline const wchar_t* GetConnectTypeName(int type) {
    switch (type) {
    case 0:
        return L"ANYBODY";
    case 1:
        return L"FRIEND";
    default:
        return L"UNSUPPORTED";
    }
}

// Name of a GameMode.
inline const wchar_t* GetGameModeName(int mode) {
    switch (mode) {
    case GAME_MODE_PLAYER:
        return L"PVP_PLAYER";
    case GAME_MODE_TEAM:
        return L"PVP_TEAM";
    case GAME_MODE_RAID:
        return L"RAID";
    default:
        return L"UNSUPPORTED";
    }
}

// Name of a stage of the rules.
inline const wchar_t* GetStageName(int stage) {
    switch (stage) {
    case 0:
        return L"STAGE_01";
    case 1:
        return L"STAGE_02";
    case 2:
        return L"STAGE_03";
    case 3:
        return L"STAGE_04";
    case 4:
        return L"STAGE_05";
    case 5:
        return L"STAGE_06";
    case 6:
        return L"STAGE_07";
    case 7:
        return L"STAGE_08";
    case 8:
        return L"STAGE_09";
    case 9:
        return L"STAGE_10";
    case 10:
        return L"RANDOM";
    default:
        return L"UNSUPPORTED";
    }
}

// Name of a value of StateMachine::mState.
inline const wchar_t* GetStateName(int state) {
    switch (state) {
    case -1:
        return L"ERROR";
    case 0:
        return L"INIT";
    case 3:
        return L"INIT3";
    case 5:
        return L"WAIT_INIT";
    case 7:
        return L"OFFLINE";
    case 8:
        return L"REGISTER";
    case 9:
        return L"WAIT_REG";
    case 10:
        return L"MENU";
    case 11:
        return L"WAIT_JOIN";
    case 12:
        return L"LOBBY";
    case 18:
        return L"LOAD";
    case 19:
        return L"WAIT_LOAD";
    case 26:
        return L"WAIT_SYNC";
    case 30:
        return L"PLAY";
    case 31:
        return L"PLAY_END";
    case 33:
        return L"FINISH";
    case 38:
        return L"RANK_LOAD_TOPRANKING";
    case 39:
        return L"RANK_LOAD_NEARRANKING";
    case 40:
        return L"RANK_LOAD_FRIENDRANKING";
    case 41:
        return L"RANK_WAIT_LOAD_RANKING";
    case 42:
        return L"RANK_SHOW";
    default:
        return L"UNSUPPORTED";
    }
}

inline void DrawDebugLine(int line, const wchar_t* text, unsigned int color) {
    atn::DrawHelper::instance_->DrawFontU(30.0f, 15.0f * line + 60.0f, -1000.0f, 15.0f, 15.0f, text, color, true, 1,
                                          0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
}

// The page of the debug menu with the state of the session.
void Manager2::fn_804F8468() {
    int line = 0;
    if (mDebugInfo == 0) {
        return;
    }
    atn::DrawHelper::instance_->DrawD2Rect(0.0f, 0.0f, 0.0f, 640.0f, 480.0f, 0x80000000);
    DrawDebugLine(line++, L"DebugInfo:", 0xFFFFFFFF);

    wchar_t number[256];
    std::wstring net = L"Net: state=";
    // The game appends the length instead of the text.
    wchar_t length = atn::Font::instance_->ConvertUnicode(
        number, fn_8050B96C(lbl_8087F628, lbl_8087F628->GetUnkC8()), 256);
    net.append(&length, 1);
    net += L", connect=";
    net += L", type=";
    net += GetConnectTypeName(lbl_8087F628->GetUnk25C());
    DrawDebugLine(line++, net.c_str(), 0xFFFFFFFF);

    char profile[256];
    sprintf(profile, "Profiler: up=%.2f Kb/s (max=%.2f), down=%.2f Kb/s (max=%.2f)",
            lbl_8087F628->GetUpRate() / 1024.0f, lbl_8087F628->GetUpRateMax() / 1024.0f,
            lbl_8087F628->GetDownRate() / 1024.0f, lbl_8087F628->GetDownRateMax() / 1024.0f);
    atn::DrawHelper::instance_->DrawFont(30.0f, 15.0f * line + 60.0f, -1000.0f, 15.0f, 15.0f, profile, 0xFFFFFFFF, true,
                                         0, 0.0f, false);
    line++;

    std::wstring text = L"Mp: state=";
    text += GetStateName(mState.mState);
    text += L", mode=";
    text += GetGameModeName(mMode540);
    text += L", stage=";
    text += GetStageName(mRule.mUnk560);
    fn_8068B2A0(mRule.mUnk564, number, 10);
    text += L", time=";
    text += number;
    fn_8068B2A0(mRule.mScoreLimit, number, 10);
    text += L", score=";
    text += number;
    DrawDebugLine(line++, text.c_str(), 0xFFFFFFFF);

    text = L"Mp: startpos=";
    for (int i = 0; i < 8; i++) {
        fn_8068B2A0(mRule.mUnk56C[i], number, 10);
        text += number;
        text += L",";
    }
    DrawDebugLine(line++, text.c_str(), 0xFFFFFFFF);

    text = L"Mp: item=";
    for (int i = 0; i < 3; i++) {
        fn_8068B2A0(mRule.mUnk58C[i], number, 10);
        text += number;
        text += L",";
    }
    text += L", random=";
    fn_8068B2A0(mRule.mRandom, number, 10);
    text += number;
    DrawDebugLine(line++, text.c_str(), 0xFFFFFFFF);

    if (mClientsInfo) {
        wchar_t number[256];
        std::wstring text = L"Hosts: num=";
        fn_8068B2A0(lbl_8087F628->GetMemberNum(), number, 10);
        text += number;
        DrawDebugLine(line++, text.c_str(), 0xFFFFFFFF);
        for (int i = 0; i < lbl_8087F628->GetUnk264(); i++) {
            const atn::net::Manager::Player& host = lbl_8087F628->GetPlayerData(i);
            unsigned int color = 0xFFFFFFFF;
            if (((host.mUnk0C >> 31) & 1) == 0) {
                color = 0xFF808080;
            } else if (host.mId == lbl_8087F628->GetMyId()) {
                color = 0xFFFFFF40;
            }
            fn_8068B2A0(i, number, 10);
            text = L" ";
            text += number;
            text += L": id=";
            fn_8068B2A0(host.mId, number, 10);
            text += number;
            text += L", PId=";
            fn_8068B2A0(host.mUnk04, number, 10);
            text += number;
            text += L", flag=";
            if ((host.mUnk0C >> 30) & 1) {
                text += L"S ";
            }
            if ((host.mUnk0C >> 28) & 1) {
                text += L"O ";
            }
            if ((host.mUnk0C >> 27) & 1) {
                text += L"G";
            }
            text += L", name=";
            text += host.mName;
            text += L", ping=";
            fn_8068B2A0(host.mUnk08, number, 10);
            text += number;
            DrawDebugLine(line++, text.c_str(), color);
        }
    }

    if (mPlayersInfo) {
        wchar_t number[256];
        std::wstring text = L"Players: num=";
        fn_8068B2A0(mPlayers.size(), number, 10);
        text += number;
        DrawDebugLine(line++, text.c_str(), 0xFFFFFFFF);
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            const PlayerInfo& player = mPlayers[i];
            unsigned int color = 0xFFFFFFFF;
            if (!player.mValid) {
                color = 0xFF808080;
            } else if (player.mId == lbl_8087F628->GetMyId()) {
                color = 0xFFFFFF40;
            } else if (player.mChara != 0 && player.mChara->mStatus.fn_8013A16C(0x20)) {
                color = 0xFF800000;
            }
            text = L" ";
            fn_8068B2A0(i, number, 10);
            text += number;
            text += L": id=";
            fn_8068B2A0(player.mId, number, 10);
            text += number;
            text += L", flags=";
            if (player.mValid) {
                text += L"U ";
            }
            if (player.mUnk0D0_20000000) {
                text += L"C ";
            }
            if (player.mReady) {
                text += L"R ";
            }
            if (player.mLoaded) {
                text += L"L ";
            }
            if (player.mPlayEnd) {
                text += L"E ";
            }
            if (player.mTeam) {
                text += L"Team";
                fn_8068B2A0(player.mTeam, number, 10);
                text += number;
                text += L" ";
            }
            if (player.mUnk0D0_003FC000) {
                text += L"Level";
                fn_8068B2A0(player.mUnk0D0_003FC000, number, 10);
                text += number;
                text += L" ";
            }
            text += L", chara=";
            if (player.mChara == 0) {
                text += L"NULL ";
            } else {
                if (player.mChara->IsDeletedTask()) {
                    text += L"P";
                } else {
                    text += L" ";
                }
                if (player.mChara->IsFreezeTask()) {
                    text += L"F";
                } else {
                    text += L" ";
                }
                if (player.mChara->mUnk12A7_04) {
                    text += L"Net";
                }
                if (player.mChara->mCtrlMode == 6) {
                    text += L"Pro";
                } else if (player.mChara->mCtrlMode == 1) {
                    text += L"Pad";
                } else if (player.mChara->mCtrlMode == 2) {
                    text += L"Ai";
                } else {
                    text += L"???";
                }
            }
            text += L", score=";
            fn_8068B2A0(player.mScore.GetScore(), number, 10);
            text += number;
            DrawDebugLine(line++, text.c_str(), color);
        }
    }
}

}  // namespace MP

int fn_804F7ECC(atn::net::Manager::UserData* list, int size) {
    if (lbl_8087F610->mSaveLoad != 0) {
        return fn_80502874(lbl_8087F610->mSaveLoad, 0, list, size);
    }
    return 0;
}

int fn_804F7EF4(atn::net::Manager::UserData* list, int size) {
    if (lbl_8087F610->mSaveLoad != 0) {
        return fn_80502874(lbl_8087F610->mSaveLoad, 1, list, size);
    }
    return 0;
}

int fn_804F7F1C() {
    if (lbl_8087F610->mSaveLoad != 0) {
        return fn_8050284C(lbl_8087F610->mSaveLoad);
    }
    return 0;
}

int fn_804F7F38() {
    if (lbl_8087F610->mSaveLoad != 0) {
        return lbl_8087F610->mSaveLoad->mUnk370;
    }
    return 0;
}
