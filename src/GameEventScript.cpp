#include "GameEventScript.h"

#include <stdio.h>
#include <string.h>

#include "AIManager.h"
#include "ArenaTask.h"
#include "AttackInfo.h"
#include "BattleResult.h"
#include "BattleTask.h"
#include "CharaManager.h"
#include "ChaseManager.h"
#include "ChaserNpc.h"
#include "Config.h"
#include "CrowdManager.h"
#include "EnemyManager.h"
#include "EnvSeManager.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "FriendManager.h"
#include "GameBgm.h"
#include "GameMessage.h"
#include "GameMessageWindow.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameTextMessageWindow.h"
#include "GameTimer.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "Inventory.h"
#include "MapManager.h"
#include "MapPartsLocatorSet.h"
#include "MapTask.h"
#include "MiniMapTask.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "EquipItemData.h"
#include "SequenceRegister.h"
#include "SetConfig.h"
#include "SkillEffectManager.h"
#include "SongManager.h"
#include "TacView.h"
#include "TeamAIManager.h"
#include "TownTask.h"
#include "atn/ColliUtil.h"
#include "atn/Color.h"
#include "atn/Crc.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/ErrorMessage.h"
#include "atn/File.h"
#include "atn/Loader.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/IRenderLayer.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "db/CharaParam.h"
#include "db/Growth.h"
#include "db/Item.h"
#include "db/MapTable.h"
#include "db/Skill.h"
#include "db/TreasureTable.h"
#include "gmk/ScriptParam.h"

// Entry of the list of events, sizeof 0x60 (0x8020F71C). The type names are unknown, the member names descriptive.
struct EventInfo {
    int mId;                       // +0x00
    unsigned char mUnk04[0x40];    // +0x04, unknown
    int mStartType;                // +0x44, 1 and 3 wait until the picture is dark, 2 starts from the current camera
    int mEndType;                  // +0x48, 1 cuts back to the player, 2 moves the camera
    unsigned int mFlags;           // +0x4C
    Event::AutoLightFix mAutoLightFix;  // +0x50
};
class EventTable;
struct SkillOption;

// Functions whose class has no declaration for them yet.
extern "C" {
void fn_80017E90(AIManager* manager, CharaTask* chara, CharaTask* target);
void fn_80017EB0(AIManager* manager, CharaTask* chara, int gimmickId, int no);
void fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target, unsigned int flags, const SkillOption* option, int c, int d);
void fn_80043B34(ArenaTask* arena);
void fn_8008B978(atn::ModelBase* model, int a);
void fn_80093B88(atn::ModelBase* model, const char* name);
void fn_800CFD18(atn::SoundManager* manager, const atn::Task* owner, int frame);
const atn::EfpFile* fn_800EFBC4(int skillId);
const atn::EfpFile* fn_800EFC64(int skillId);
const atn::EfpFile* fn_800EFDA0(int skillId);
void fn_801EB8C0(CrowdManager* manager, int enable);
EventTable* fn_8020F130();
const EventInfo* fn_8020F71C(const EventTable* table, int id);
const db::TreasureBoxParam* fn_8021ECD0(int no);
void fn_8035E858(EnvSeManager* manager);
void fn_8036E430(GameTask* game, int a, int b);
void fn_8036E6D4(GameTask* game, int a, int b, int c);
void fn_8036E92C(GameTask* game, int a);
void fn_8036E994(GameTask* game, int a, int b, int c);
void fn_8036EA04(GameTask* game);
void fn_80370094(GameTask* game, int sceneNo);
void fn_80370BD0(GameTask* game, int time, int a, float b);
void fn_80370C6C(GameTask* game);
void fn_80371164(GameTask* game);
void fn_803712BC(GameTask* game);
void fn_80371334(GameTask* game);
void fn_80371674(GameTask* game);
void fn_80373118(GameTask* game);
void fn_80373F78(GameTask* game);
void fn_80374710(GameTask* game, int a);
void fn_803748E0(GameTask* game, int a);
void fn_80374964(GameTask* game, int a);
void fn_80375194(GameTask* game, int a, int b, float c);
void fn_8037529C(GameTask* game, int a, int color, int b, int c, int frame);
bool fn_803754F0(GameTask* game);
int fn_80375D0C(GameTask* game);
void fn_80376730(GameTask* game);
void fn_8037EF30(GameCamera* camera, int a, int b, float c);
void fn_803B6970(GameTextMessageWindow* window, GameMessage* message, int a, float b);
void fn_803B6C88(GameTextMessageWindow* window, int a);
void fn_803B6E04(GameTextMessageWindow* window, GameMessage* message, int a, float b);
void fn_803B78B4(GameTextMessageWindow* window, GameMessage* message);
void fn_803B78E8(GameTextMessageWindow* window);
void fn_803DF5B4(GameUI* ui);
void fn_803E0D4C(GameUI* ui);
void fn_803E3050(GameUI* ui, atn::Vector3 position, atn::Vector3 screenPosition, const atn::Vector2& size, float distance);
void fn_803E3384(GameUI* ui);  // takes over the button help and clears it
void fn_803E44C4(GameUI* ui, int a, int b, int frame);
void fn_803E58CC(GameUI* ui);
void fn_803E58E4(GameUI* ui);
bool fn_803E5940(GameUI* ui);
void fn_803E598C(GameUI* ui, int a, int frame, int b);
void fn_803E5E64(GameUI* ui, int itemId, int num, int a);
void fn_803E627C(GameUI* ui, int a);
void fn_803E63D0(GameUI* ui);
int fn_803E644C(GameUI* ui);
void fn_803E64F0(GameUI* ui);
void fn_803E656C(GameUI* ui);
void fn_803E65F8(GameUI* ui);
void fn_803E6ADC(GameUI* ui, const atn::Vector3& a, const atn::Vector3& b);
void fn_803EBAC8(GameVoice* voice, int a, int b);
bool fn_803EE45C(GimmickManager* manager, CharaTask* chara);
GimmickCommon* fn_803EEE10(GimmickManager* manager, int id, int no);
void fn_8046ECDC(atn::Loader* loader, int a);
void fn_8047E964(Event::Manager* manager, int id, int a);
void fn_8047EA34(Event::Manager* manager, int id, atn::Vector3 position, int a, float rotationY);
void fn_8047EFD8(Event::Manager* manager, int id, int a);
int fn_8047F268(Event::Manager* manager, int id);
int fn_8047F2EC(Event::Manager* manager, int id);
bool fn_8047F364(Event::Manager* manager, int id);
bool fn_8047F420(Event::Manager* manager, int id);
bool fn_8047F498(Event::Manager* manager, int id);
bool fn_8047F510(Event::Manager* manager, int id);
void fn_8047F580(Event::Manager* manager);
void fn_804AAD68(MiniMapTask* miniMap, CharaTask* chara, const atn::Color& color);
void fn_804AAFCC(MiniMapTask* miniMap, CharaTask* chara);
void fn_8059C2AC(SkillEffectManager* manager, CharaTask* chara, int a);
void fn_805A2FD8(SongManager* song, int value);
void fn_805A32CC(SongManager* song, int value);
void fn_805A344C(SongManager* song, const atn::Vector3& position);
void fn_805A3590(SongManager* song, float value);
void fn_805A3664(SongManager* song, float value);
void fn_805A3738(SongManager* song, float value);
void fn_805A380C(SongManager* song, int value);
void fn_805AA4E8(TacView* tacView);
void fn_805AA738(TacView* tacView);
float fn_805AE458(TeamAIManager::Team* team);
float fn_805AE5EC(TeamAIManager::Team* team);
float fn_805AE750(TeamAIManager::Team* team);
void fn_805AE868(TeamAIManager::Team* team, int value);
void fn_805AE9BC(TeamAIManager::Team* team, int value);
void fn_805AE9D4(TeamAIManager::Team* team, int value);
void fn_805AEA0C(TeamAIManager::Team* team, int value);
void fn_805AEA44(TeamAIManager::Team* team, int value);
void fn_805B38B8(TeamAIManager* manager, const gs::ScriptCommand* command);
void fn_805B3A6C(TeamAIManager* manager, const gs::ScriptCommand* command);
void fn_805B3C20(TeamAIManager* manager, const gs::ScriptCommand* command);
void fn_805B3CE0(TeamAIManager* manager, const gs::ScriptCommand* command);
void fn_805B3E68(TeamAIManager* manager, const gs::ScriptCommand* command);
void fn_805B3F24(TeamAIManager* manager, const gs::ScriptCommand* command);
void fn_805B3FD4(TeamAIManager* manager, const gs::ScriptCommand* command);
TeamAIManager::Team* fn_805B4D94(TeamAIManager* manager, int a, int teamId);
}

extern "C" std::string fn_80393BEC(int value);  // boost::lexical_cast<std::string>(int)
extern "C" TacView* lbl_8087F9F8;               // instance pointer
extern "C" BattleResult* lbl_8087F040;          // instance pointer
extern "C" int lbl_8087F068;                    // not 0 while a character is selected (0x803AB280)
extern "C" int lbl_8087D990;                    // -1 if no character has been selected (0x803AB28C)
extern const SkillOption lbl_807C6B90;  // default options of 0x8003EA3C

namespace {

// Operators of fn_8039BF04 and fn_8039C7F0, index in sOperatorNames.
enum {
    OPERATOR_SET = 0,
    OPERATOR_ADD = 1,
    OPERATOR_SUBTRACT = 2,
    OPERATOR_MULTIPLY = 3,
    OPERATOR_DIVIDE = 4,
    OPERATOR_EQUAL = 5,
    OPERATOR_NOT_EQUAL = 6,
    OPERATOR_LESS = 7,
    OPERATOR_LESS_EQUAL = 8,
    OPERATOR_GREATER = 9,
    OPERATOR_GREATER_EQUAL = 10
};

// What started a page, index in sTriggerNames.
enum { TRIGGER_NPC = 1, TRIGGER_ENEMY = 2, TRIGGER_FRIEND = 3, TRIGGER_EVENT_SPHERE = 4, TRIGGER_EVENT_BOX = 5 };

// The number of a page is its number in the file plus this times the number of the file.
enum { PAGE_ID_FILE = 10000 };

// What GameUI needs to show the mark of a page, sizeof 0x20 (0x803E3C78). The names are descriptive.
struct EventMark {
    EventMark() : mKind(0), mPosition(0.0f, 0.0f, 0.0f), mIsNearest(0), mIsFar(0), mAlpha(0.0f) {}

    int mKind;               // +0x00
    atn::Vector3 mPosition;  // +0x04
    CharaTask* mChara;       // +0x10
    int mIsNearest;          // +0x14, the key of the action starts this page
    int mIsFar;              // +0x18
    float mAlpha;            // +0x1C
};

// Page of a character that the camera points at, sizeof 0x08.
struct LookPage {
    LookPage() : mPage(0), mChara(0) {}
    LookPage(int page, CharaTask* chara) : mPage(page), mChara(chara) {}

    int mPage;          // +0x00
    CharaTask* mChara;  // +0x04
};

// The value between 0 and 1.
#define CLAMP_RATE(a) MIN(MAX(a, 0.0f), 1.0f)

// Arguments of the commands. The structure names are the numbers of the commands; the member names are descriptive.
struct Com000 : gs::ScriptCommand {  // 変数セット
    int mType;  // +0x08
    int mIndex;  // +0x0C
    int mValueType;  // +0x10
    int mValue;  // +0x14
    int mOperator;  // +0x18
};
struct Com001 : gs::ScriptCommand {  // ウェイト
    int mType;  // +0x08
    int mTime;  // +0x0C
};
struct Com002 : gs::ScriptCommand {  // フェード
    int mType;  // +0x08
    int mColor;  // +0x0C
    int mTime;  // +0x10
};
struct Com003 : gs::ScriptCommand {  // ワープ
    int mPointId;  // +0x08
    int mType;  // +0x0C
    int mId2;  // +0x10
};
struct Com004 : gs::ScriptCommand {  // マップチェンジ
    int mMapType;  // +0x08
    int mMapId;  // +0x0C
    int mMapSubId;  // +0x10
    int mPointId;  // +0x14
    int mUnk18;  // +0x18
};
struct Com007 : gs::ScriptCommand {  // メッセージ
    int mMessageId;  // +0x08
    unsigned int mUnk0C;  // +0x0C
    int mTime;  // +0x10
};
struct Com008 : gs::ScriptCommand {  // 選択肢
    int mMessageId;  // +0x08
    int mJumpTypes[4];  // +0x0C
    int mLabels[4];  // +0x1C
    int mTime;  // +0x2C
};
struct Com009 : gs::ScriptCommand {  // ラベル
    int mLabel;  // +0x08
};
struct Com010 : gs::ScriptCommand {  // ラベルジャンプ
    int mLabel;  // +0x08
};
struct Com011 : gs::ScriptCommand {  // 条件分岐
    int mType;  // +0x08
    int mIndex;  // +0x0C
    int mValueType;  // +0x10
    int mValue;  // +0x14
    int mOperator;  // +0x18
    int mTrueType;  // +0x1C
    int mTrueLabel;  // +0x20
    int mFalseType;  // +0x24
    int mFalseLabel;  // +0x28
};
struct Com015 : gs::ScriptCommand {  // 分岐ゲート
    int mMessageId;  // +0x08
    int mJumpType0;  // +0x0C
    int mLabel0;  // +0x10
    int mJumpType1;  // +0x14
    int mLabel1;  // +0x18
};
struct Com016 : gs::ScriptCommand {  // ポイント移動
    int mType;  // +0x08
    int mPointId;  // +0x0C
    int mCharaType;  // +0x10
    int mCharaId;  // +0x14
    int mUnk18;  // +0x18
    int mLabel;  // +0x1C
};
struct Com017 : gs::ScriptCommand {  // AI変更
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mUnk10;  // +0x10
    int mUnk14;  // +0x14
};
struct Com018 : gs::ScriptCommand {  // チャプター変更
    int mSceneNo;  // +0x08
};
struct Com019 : gs::ScriptCommand {  // キャラ情報取得
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mInfo;  // +0x10
    int mFlagType;  // +0x14
    int mFlagIndex;  // +0x18
};
struct Com020 : gs::ScriptCommand {  // バトル設定
    int mEnable;  // +0x08
    int mLength;  // +0x0C
};
struct Com021 : gs::ScriptCommand {  // ギミック制御
    int mGimmickId;  // +0x08
    int mNo;  // +0x0C
    int mState;  // +0x10
    unsigned int mUnk14;  // +0x14
};
struct Com023 : gs::ScriptCommand {  // ギミック情報取得
    int mGimmickId;  // +0x08
    int mNo;  // +0x0C
    int mInfo;  // +0x10
    int mFlagType;  // +0x14
    int mFlagIndex;  // +0x18
};
struct Com025 : gs::ScriptCommand {  // キャラ情報設定
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mInfo;  // +0x10
    int mValueType;  // +0x14
    int mValue;  // +0x18
};
struct Com026 : gs::ScriptCommand {  // ギミック狙う
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mGimmickId;  // +0x10
    int mNo;  // +0x14
};
struct Com027 : gs::ScriptCommand {  // キャラクター狙う
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mTargetType;  // +0x10
    int mTargetId;  // +0x14
};
struct Com035 : gs::ScriptCommand {  // チーム情報取得
    int mUnk08;  // +0x08
    int mTeamId;  // +0x0C
    int mInfo;  // +0x10
    int mFlagType;  // +0x14
    int mFlagIndex;  // +0x18
};
struct Com036 : gs::ScriptCommand {  // チーム情報設定
    int mUnk08;  // +0x08
    int mTeamId;  // +0x0C
    int mInfo;  // +0x10
    int mValueType;  // +0x14
    int mValue;  // +0x18
};
struct Com037 : gs::ScriptCommand {  // イベント起動/停止
    int mEventId;  // +0x08
    int mPointId;  // +0x0C
    unsigned int mFlags;  // +0x10
    int mUnk14;  // +0x14
    int mUnk18;  // +0x18
};
struct Com038 : gs::ScriptCommand {  // BGM変更
    int mNumber;  // +0x08
    float mVolume;  // +0x0C
    int mFrame;  // +0x10
};
struct Com039 : gs::ScriptCommand {  // モーション設定
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mUnk10;  // +0x10
    char mMotionName[0x20];  // +0x14
    int mFlags;  // +0x34
};
struct Com041 : gs::ScriptCommand {  // キャラコントロール
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mType;  // +0x10
    float mRotationY;  // +0x14
    int mTargetType;  // +0x18
    int mTargetId;  // +0x1C
    float mDistance;  // +0x20
    unsigned int mFlags;  // +0x24
    int mPointId;  // +0x28
};
struct Com042 : gs::ScriptCommand {  // モーションセット設定
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mMotion;  // +0x10
};
struct Com043 : gs::ScriptCommand {  // 地面揺れる
    int mUnk08;  // +0x08
};
struct Com044 : gs::ScriptCommand {  // バトル状態
    int mUnk08;  // +0x08
};
struct Com045 : gs::ScriptCommand {  // 地形インタラクション
    int mType;  // +0x08
    int mId;  // +0x0C
    unsigned int mFlags;  // +0x10
    float mUnk14;  // +0x14
};
struct Com046 : gs::ScriptCommand {  // バードビュー
    int mType;  // +0x08
    int mUnk0C;  // +0x0C
};
struct Com047 : gs::ScriptCommand {  // カメラ変更
    int mLevel;  // +0x08
    int mFade;  // +0x0C
};
struct Com049 : gs::ScriptCommand {  // キャラ行動取得
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mInfo;  // +0x10
    int mFlagType;  // +0x14
    int mFlagIndex;  // +0x18
};
struct Com050 : gs::ScriptCommand {  // アイテム制御
    int mItemId;  // +0x08
    int mValueType;  // +0x0C
    int mValue;  // +0x10
    unsigned int mFlags;  // +0x14
};
struct Com051 : gs::ScriptCommand {  // 仲間の作戦
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mUnk10;  // +0x10
    int mUnk14;  // +0x14
    float mUnk18;  // +0x18
    int mUnk1C;  // +0x1C
};
struct Com052 : gs::ScriptCommand {  // アイテム情報取得
    int mItemId;  // +0x08
    int mInfo;  // +0x0C
    int mFlagType;  // +0x10
    int mFlagIndex;  // +0x14
};
struct Com053 : gs::ScriptCommand {  // カメラ揺れる
    int mFrame;  // +0x08
    float mShakeX;  // +0x0C
    float mShakeY;  // +0x10
};
struct Com054 : gs::ScriptCommand {  // オプションパーツ
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    char mName[0x20];  // +0x10
    int mVisible;  // +0x30
};
struct Com055 : gs::ScriptCommand {  // SE再生/停止
    char mName[0x20];  // +0x08
    float mVolume;  // +0x28
    unsigned int mFlags;  // +0x2C
};
struct Com056 : gs::ScriptCommand {  // チーム仲間を呼ぶ
    int mUnk08;  // +0x08
    int mTeamId;  // +0x0C
};
struct Com057 : gs::ScriptCommand {  // スキル発動
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mUnk10;  // +0x10
    int mTeamId;  // +0x14
    int mSkillId;  // +0x18
    int mType;  // +0x1C
};
struct Com058 : gs::ScriptCommand {  // 戦闘不能
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mType;  // +0x10
};
struct Com059 : gs::ScriptCommand {  // バトル勢力設定
    int mUnk08;  // +0x08
    int mTeamId0;  // +0x0C
    int mUnk10;  // +0x10
    int mTeamId1;  // +0x14
    int mUnk18;  // +0x18
    int mTeamId2;  // +0x1C
};
struct Com060 : gs::ScriptCommand {  // 操作キャラ変更
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mUnk10;  // +0x10
};
struct Com061 : gs::ScriptCommand {  // チームついていく
    int mUnk08;  // +0x08
    int mTeamId;  // +0x0C
    int mTargetType;  // +0x10
    int mTargetId;  // +0x14
    int mUnk18;  // +0x18
    float mDistance;  // +0x1C
    int mStop;  // +0x20
};
struct Com062 : gs::ScriptCommand {  // 字幕
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mMessageId;  // +0x10
    unsigned int mFlags;  // +0x14
    int mUnk18;  // +0x18
    int mLastMessageId;  // +0x1C
};
struct Com063 : gs::ScriptCommand {  // ログ表示
    int mUnk08;  // +0x08
    int mMessageId;  // +0x0C
};
struct Com064 : gs::ScriptCommand {  // チェイス情報取得
    int mInfo;  // +0x08
    int mFlagType;  // +0x0C
    int mFlagIndex;  // +0x10
};
struct Com065 : gs::ScriptCommand {  // チェイス情報設定
    int mInfo;  // +0x08
    int mValue;  // +0x0C
    int mValueType;  // +0x10
};
struct Com066 : gs::ScriptCommand {  // 描画設定
    int mType;  // +0x08
    int mValue;  // +0x0C
};
struct Com067 : gs::ScriptCommand {  // パッド制御
    int mEnable;  // +0x08
};
struct Com068 : gs::ScriptCommand {  // IF開始
    int mType;  // +0x08
    int mIndex;  // +0x0C
    int mValueType;  // +0x10
    int mValue;  // +0x14
    int mOperator;  // +0x18
};
struct Com070 : gs::ScriptCommand {  // カメラ制御
    int mUnk08;  // +0x08
};
struct Com071 : gs::ScriptCommand {  // イベント情報取得
    int mEventId;  // +0x08
    int mInfo;  // +0x0C
    int mFlagType;  // +0x10
    int mFlagIndex;  // +0x14
};
struct Com072 : gs::ScriptCommand {  // アリーナ情報取得
    int mInfo;  // +0x08
    int mFlagType;  // +0x0C
    int mFlagIndex;  // +0x10
};
struct Com073 : gs::ScriptCommand {  // アリーナ情報設定
    int mInfo;  // +0x08
    int mValueType0;  // +0x0C
    int mValue0;  // +0x10
    int mValueType1;  // +0x14
    int mValue1;  // +0x18
};
struct Com074 : gs::ScriptCommand {  // 群集設定
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mEnable;  // +0x10
};
struct Com075 : gs::ScriptCommand {  // レーダー設定
    int mType;  // +0x08
    int mCharaType;  // +0x0C
    int mCharaId;  // +0x10
};
struct Com076 : gs::ScriptCommand {  // マップパーツ設定
    int mType;  // +0x08
    int mValueType;  // +0x0C
    int mValue;  // +0x10
    char mName[0x20];  // +0x14
};
struct Com077 : gs::ScriptCommand {  // 宝箱アイテム入手
    int mTreasureId;  // +0x08
    unsigned int mFlags;  // +0x0C
};
struct Com078 : gs::ScriptCommand {  // タイマー設定
    int mType;  // +0x08
    int mValueType;  // +0x0C
    int mValue;  // +0x10
};
struct Com079 : gs::ScriptCommand {  // キャラギミック操作
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mGimmickId;  // +0x10
    int mNo;  // +0x14
};
struct Com081 : gs::ScriptCommand {  // キャラ状態異常取得
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    int mCondition;  // +0x10
    int mFlagType;  // +0x14
    int mFlagIndex;  // +0x18
};
struct Com082 : gs::ScriptCommand {  // カメラ注目
    int mTargetId;  // +0x08
    unsigned int mFlags;  // +0x0C
    int mAngle;  // +0x10
    int mTargetType;  // +0x14
};
struct Com083 : gs::ScriptCommand {  // キャラペアアクション
    int mType;  // +0x08
    int mCharaType;  // +0x0C
    int mCharaId;  // +0x10
    int mTargetType;  // +0x14
    int mTargetId;  // +0x18
    int mValueType;  // +0x1C
    int mValue;  // +0x20
};
struct Com084 : gs::ScriptCommand {  // カメラリセット
    int mUnk08;  // +0x08
};
struct Com085 : gs::ScriptCommand {  // 海泳ぎ
    int mEnable;  // +0x08
};
struct Com086 : gs::ScriptCommand {  // ショップ
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mFlags;  // +0x10
    int mUnk14;  // +0x14
};
struct Com087 : gs::ScriptCommand {  // 歌制御取得
    int mInfo;  // +0x08
    int mFlagType;  // +0x0C
    int mFlagIndex;  // +0x10
};
struct Com088 : gs::ScriptCommand {  // 歌制御設定
    int mType;  // +0x08
    int mValueType;  // +0x0C
    int mValue;  // +0x10
};
struct Com089 : gs::ScriptCommand {  // インベントリ情報取得
    int mInfo;  // +0x08
    int mFlagType;  // +0x0C
    int mFlagIndex;  // +0x10
};
struct Com090 : gs::ScriptCommand {  // インベントリ情報設定
    int mType;  // +0x08
    int mValueType;  // +0x0C
    int mValue;  // +0x10
};
struct Com092 : gs::ScriptCommand {  // 扉アクション
    int mType;  // +0x08
    int mTrigger;  // +0x0C
    int mCharaType;  // +0x10
    int mCharaId;  // +0x14
    int mGimmickId;  // +0x18
    int mNo;  // +0x1C
    unsigned int mFlags;  // +0x20
    int mPointId;  // +0x24
};
struct Com094 : gs::ScriptCommand {  // エレベーター開始
    int mDoorType;  // +0x08
    int mSide;  // +0x0C
    unsigned int mFlags;  // +0x10
    int mPointId;  // +0x14
};
struct Com095 : gs::ScriptCommand {  // エレベーター終了
    int mDoorType;  // +0x08
    int mSide;  // +0x0C
    unsigned int mFlags;  // +0x10
};
struct Com096 : gs::ScriptCommand {  // マップチェンジ準備
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mUnk10;  // +0x10
    unsigned int mFlags;  // +0x14
    int mPointId;  // +0x18
};
struct Com097 : gs::ScriptCommand {  // 宝箱アクション
    int mType;  // +0x08
    int mTrigger;  // +0x0C
    int mCharaType;  // +0x10
    int mCharaId;  // +0x14
    int mGimmickId;  // +0x18
    int mNo;  // +0x1C
    unsigned int mFlags;  // +0x20
    int mTreasureId;  // +0x24
};
struct Com098 : gs::ScriptCommand {  // モデルコンストレイン
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
    char mNodeName[0x20];  // +0x10
    int mModelId;  // +0x30
    int mRelease;  // +0x34
    atn::Vector3 mOffset;  // +0x38
};
struct Com099 : gs::ScriptCommand {  // キャラクター読み込み
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
};
struct Com100 : gs::ScriptCommand {  // キャラクター解放
    int mCharaType;  // +0x08
    int mCharaId;  // +0x0C
};
struct Com101 : gs::ScriptCommand {  // マップリンク開く
    int mUnk08;  // +0x08
};
struct Com102 : gs::ScriptCommand {  // 経験値
    int mCharaId;  // +0x08
};
struct Com103 : gs::ScriptCommand {  // マップエリア設定
    int mArea;  // +0x08
    float mAlpha;  // +0x0C
    int mFrame;  // +0x10
};
struct Com104 : gs::ScriptCommand {  // マップ名表示
    int mUnk08;  // +0x08
    unsigned int mFlags;  // +0x0C
};
struct Com105 : gs::ScriptCommand {  // チャプターIF開始
    int mFirst;  // +0x08
    int mLast;  // +0x0C
};
struct Com106 : gs::ScriptCommand {  // PICK情報設定
    int mType;  // +0x08
    int mValueType;  // +0x0C
    int mValue;  // +0x10
};
struct Com107 : gs::ScriptCommand {  // 2D表示
    int mType;  // +0x08
};
struct Com108 : gs::ScriptCommand {  // キャラクター選択
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mUnk10;  // +0x10
};
struct Com109 : gs::ScriptCommand {  // セーブ画面開く
    int mUnk08;  // +0x08
    int mFlagType;  // +0x0C
    int mFlagIndex;  // +0x10
    int mUnk14;  // +0x14
};
}  // namespace

// Names of the commands.
static const char* const sCommandNames[] = {
    "変数セット",
    "ウェイト",
    "フェード",
    "ワープ",
    "マップチェンジ",
    "ゲームオーバー",
    "コメント",
    "メッセージ",
    "選択肢",
    "ラベル",
    "ラベルジャンプ",
    "条件分岐",
    "スクリプト終了",
    "視点操作開始",
    "視点操作終了",
    "分岐ゲート",
    "ポイント移動",
    "AI変更",
    "チャプター変更",
    "キャラ情報取得",
    "バトル設定",
    "ギミック制御",
    "バトルエリア設定",
    "ギミック情報取得",
    "ポイント再配置",
    "キャラ情報設定",
    "ギミック狙う",
    "キャラクター狙う",
    "チーム移動",
    "チーム隠れる",
    "チーム合流",
    "チーム行動初期化",
    "チーム完了処理",
    "チームギミック狙う",
    "チームキャラ狙う",
    "チーム情報取得",
    "チーム情報設定",
    "イベント起動/停止",
    "BGM変更",
    "モーション設定",
    "ゲームクリア",
    "キャラコントロール",
    "モーションセット設定",
    "地面揺れる",
    "バトル状態",
    "地形インタラクション",
    "バードビュー",
    "カメラ変更",
    "チェックポイント",
    "キャラ行動取得",
    "アイテム制御",
    "仲間の作戦",
    "アイテム情報取得",
    "カメラ揺れる",
    "オプションパーツ",
    "SE再生/停止",
    "チーム仲間を呼ぶ",
    "スキル発動",
    "戦闘不能",
    "バトル勢力設定",
    "操作キャラ変更",
    "チームついていく",
    "字幕",
    "ログ表示",
    "チェイス情報取得",
    "チェイス情報設定",
    "描画設定",
    "パッド制御",
    "IF開始",
    "IF終了",
    "カメラ制御",
    "イベント情報取得",
    "アリーナ情報取得",
    "アリーナ情報設定",
    "群集設定",
    "レーダー設定",
    "マップパーツ設定",
    "宝箱アイテム入手",
    "タイマー設定",
    "キャラギミック操作",
    "装備品制御",
    "キャラ状態異常取得",
    "カメラ注目",
    "キャラペアアクション",
    "カメラリセット",
    "海泳ぎ",
    "ショップ",
    "歌制御取得",
    "歌制御設定",
    "インベントリ情報取得",
    "インベントリ情報設定",
    "リプレイ",
    "扉アクション",
    "タイトルに戻る",
    "エレベーター開始",
    "エレベーター終了",
    "マップチェンジ準備",
    "宝箱アクション",
    "モデルコンストレイン",
    "キャラクター読み込み",
    "キャラクター解放",
    "マップリンク開く",
    "経験値",
    "マップエリア設定",
    "マップ名表示",
    "チャプターIF開始",
    "PICK情報設定",
    "2D表示",
    "キャラクター選択",
    "セーブ画面開く",
    "街に戻る",
};
static const char* const sFlagTypeNames[] = {"L", "G"};
static const char* const sValueTypeNames[] = {"", "L", "G", "Rand"};
static const char* const sOperatorNames[] = {"=", "+=", "-=", "*=", "/=", "==", "!=", "<", "<=", ">", ">="};

// Size of each command with its arguments.
static const int sCommandSizes[] = {
    28, 16, 20, 20, 28, 8, 136, 24, 56, 140, 12, 44,
    8, 40, 8, 28, 32, 24, 12, 32, 16, 24, 24, 32,
    8, 32, 32, 28, 40, 40, 32, 24, 44, 36, 36, 36,
    36, 36, 36, 60, 24, 44, 36, 24, 28, 32, 28, 28,
    24, 40, 40, 44, 40, 36, 68, 60, 40, 44, 36, 48,
    32, 48, 44, 40, 32, 32, 32, 28, 44, 24, 36, 36,
    44, 44, 40, 40, 68, 32, 36, 44, 40, 40, 32, 40,
    32, 32, 40, 44, 44, 36, 36, 28, 52, 36, 48, 44,
    48, 52, 80, 32, 32, 40, 40, 40, 40, 44, 44, 40,
    40, 40, 32,
};
// Frames until the script gives up waiting.
static const int sWaitTimes[] = {90, 30};
static const char* const sSeNames[] = {
    "SE_UICOM_001", "SE_UICOM_004", "SE_UICOM_005", "SE_UICOM_006", "SE_UICOM_008",
    "SE_UICOM_011", "SE_UI001_019", "SE_UI001_020", "SE_UICOM_045",
};
static const char* const sTriggerNames[] = {"NONE", "NPC", "ENEMY", "FRIEND", "EVENTSPHERE", "EVENTBOX"};
// Two sounds for each kind of door.
static const char* const sDoorOpenSeNames[][2] = {
    {"SE_CGCS1_013_1", "SE_CGCS1_013_2"}, {"SE_CGGR1_012_1", "SE_CGGR1_012_2"}, {"SE_CGCS1_013_1", "SE_CGCS1_013_2"},
    {"SE_CGCS1_013_1", "SE_CGCS1_013_2"}, {"SE_CGCS1_013_1", "SE_CGCS1_013_2"},
};
static const char* const sDoorCloseSeNames[][2] = {
    {"SE_CGCS1_014_1", "SE_CGCS1_014_2"}, {"SE_CGGR1_013_1", "SE_CGGR1_013_2"}, {"SE_CGCS1_014_1", "SE_CGCS1_014_2"},
    {"SE_CGCS1_014_1", "SE_CGCS1_014_2"}, {"SE_CGCS1_014_1", "SE_CGCS1_014_2"},
};

// Functions that execute the commands.
static const GameEventScript::ExecFunc sExecFuncs[] = {
    &GameEventScript::fn_8039D178,
    &GameEventScript::fn_8039D1E8,
    &GameEventScript::fn_8039D3E0,
    &GameEventScript::fn_8039D4C4,
    &GameEventScript::fn_8039D930,
    &GameEventScript::fn_8039D9B0,
    &GameEventScript::fn_8039DA10,
    &GameEventScript::fn_8039DA38,
    &GameEventScript::fn_8039E280,
    &GameEventScript::fn_8039E80C,
    &GameEventScript::fn_8039E834,
    &GameEventScript::fn_8039E8A8,
    &GameEventScript::fn_8039E9C4,
    &GameEventScript::fn_8039E9D4,
    &GameEventScript::fn_8039EA50,
    &GameEventScript::fn_8039EACC,
    &GameEventScript::fn_8039F08C,
    &GameEventScript::fn_8039F600,
    &GameEventScript::fn_8039F7D8,
    &GameEventScript::fn_8039F878,
    &GameEventScript::fn_803A0040,
    &GameEventScript::fn_803A02C8,
    &GameEventScript::fn_803A03A0,
    &GameEventScript::fn_803A03C8,
    &GameEventScript::fn_803A04C0,
    &GameEventScript::fn_803A0520,
    &GameEventScript::fn_803A064C,
    &GameEventScript::fn_803A08D4,
    &GameEventScript::fn_803A0AB8,
    &GameEventScript::fn_803A0B1C,
    &GameEventScript::fn_803A0B80,
    &GameEventScript::fn_803A0BE4,
    &GameEventScript::fn_803A0C48,
    &GameEventScript::fn_803A0CAC,
    &GameEventScript::fn_803A0D10,
    &GameEventScript::fn_803A0D74,
    &GameEventScript::fn_803A0F4C,
    &GameEventScript::fn_803A1B20,
    &GameEventScript::fn_803A2154,
    &GameEventScript::fn_803A2210,
    &GameEventScript::fn_803A24A4,
    &GameEventScript::fn_803A26F4,
    &GameEventScript::fn_803A330C,
    &GameEventScript::fn_803A3444,
    &GameEventScript::fn_803A3654,
    &GameEventScript::fn_803A372C,
    &GameEventScript::fn_803A39F8,
    &GameEventScript::fn_803A3BF4,
    &GameEventScript::fn_803A3CA8,
    &GameEventScript::fn_803A3D20,
    &GameEventScript::fn_803A3FFC,
    &GameEventScript::fn_803A4400,
    &GameEventScript::fn_803A4474,
    &GameEventScript::fn_803A450C,
    &GameEventScript::fn_803A4568,
    &GameEventScript::fn_803A47A4,
    &GameEventScript::fn_803A48A8,
    &GameEventScript::fn_803A4A7C,
    &GameEventScript::fn_803A5118,
    &GameEventScript::fn_803A5384,
    &GameEventScript::fn_803A54C0,
    &GameEventScript::fn_803A5650,
    &GameEventScript::fn_803A5804,
    &GameEventScript::fn_803A5A10,
    &GameEventScript::fn_803A5A8C,
    &GameEventScript::fn_803A5CDC,
    &GameEventScript::fn_803A5F14,
    &GameEventScript::fn_803A5F88,
    &GameEventScript::fn_803A5FF8,
    &GameEventScript::fn_803A61CC,
    &GameEventScript::fn_803A61F4,
    &GameEventScript::fn_803A6230,
    &GameEventScript::fn_803A6324,
    &GameEventScript::fn_803A6410,
    &GameEventScript::fn_803A66B0,
    &GameEventScript::fn_803A6744,
    &GameEventScript::fn_803A68B8,
    &GameEventScript::fn_803A6B9C,
    &GameEventScript::fn_803A6CDC,
    &GameEventScript::fn_803A6E24,
    &GameEventScript::fn_803A6F68,
    &GameEventScript::fn_803A6F90,
    &GameEventScript::fn_803A7124,
    &GameEventScript::fn_803A7954,
    &GameEventScript::fn_803A7BB0,
    &GameEventScript::fn_803A7C28,
    &GameEventScript::fn_803A7CC0,
    &GameEventScript::fn_803A7EB8,
    &GameEventScript::fn_803A7FBC,
    &GameEventScript::fn_803A81F8,
    &GameEventScript::fn_803A8284,
    &GameEventScript::fn_803A83FC,
    &GameEventScript::fn_803A8464,
    &GameEventScript::fn_803A90E8,
    &GameEventScript::fn_803A9138,
    &GameEventScript::fn_803A9558,
    &GameEventScript::fn_803A98C4,
    &GameEventScript::fn_803A9C40,
    &GameEventScript::fn_803AA5E4,
    &GameEventScript::fn_803AA82C,
    &GameEventScript::fn_803AA954,
    &GameEventScript::fn_803AAA74,
    &GameEventScript::fn_803AAAE4,
    &GameEventScript::fn_803AAC60,
    &GameEventScript::fn_803AAD58,
    &GameEventScript::fn_803AADCC,
    &GameEventScript::fn_803AAF74,
    &GameEventScript::fn_803AB06C,
    &GameEventScript::fn_803AB144,
    &GameEventScript::fn_803AB1F4,
    &GameEventScript::fn_803AB328,
};

atn::SoundHandle fn_803935AC(const char* name, float volume);
atn::SoundHandle fn_803935FC(int sound, float volume);
// Is there no wall between the point and the surface of the sphere.
extern "C" bool fn_803ABE54(const atn::Vector3& start, const atn::Vector3& end, float radius);
extern "C" void fn_803E3C78(GameUI* ui, const EventMark* mark);

static inline float GetDistance(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).fn_8000D3A4();
}

// Both return the square of the old length.
static inline float NormalizeSafe(atn::Vector3& v) {
    float length = v.GetSquareLength();
    if (!(atn::fn_80011220(length) < FLT_EPSILON)) {
        v.fn_800F7FF0();
    }
    return length;
}
static inline float NormalizeIfNotZero(atn::Vector3& v) {
    float length = v.GetSquareLength();
    if (length > 0.0f) {
        v.fn_800F7FF0();
    }
    return length;
}

static inline atn::Vector3 GetLookDirection(const CharaTask* chara) {
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    direction.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
    return direction;
}

// The sphere that starts the pages of the areas. On a ladder it is on the ground below.
static inline atn::Sphere GetEventSphere(const PlayerTask* player) {
    atn::Sphere sphere;
    sphere.mCenter = player->mUnk614;
    sphere.mRadius = player->mUnk620;
    if (player->mCtrlMode == 6 && player->mUnk560 == 0xB) {
        atn::ColliEntry entry;
        if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, sphere.mCenter,
                                                       sphere.mCenter + atn::Vector3(0.0f, -100.0f, 0.0f), 0x80000000,
                                                       0, 0)) {
            sphere.mCenter = entry.mPosition + atn::Vector3(0.0f, sphere.mRadius, 0.0f);
        }
    }
    return sphere;
}

// Can the player use the key of the action.
static inline bool CanAct(const PlayerTask* player) {
    switch (player->GetCtrlMode()) {
    case 0:
    case 1:
    case 9:
    case 10:
        if (!player->GetUnk12A4_80() && !player->GetUnk12A7_40() && player->mUnk14A0 <= 0 && !player->HasUnk1208()) {
            return true;
        }
        break;
    case 6:
        switch (player->GetUnk560()) {
        case 0x3C:
        case 0x3D:
            return true;
        }
        break;
    }
    return false;
}

// Test of the page that the camera starts.
static inline bool CanLook(const GameCamera* camera) {
    if (camera->mMode == 3 || camera->mMode == 1 || camera->mMode == 4) {
        if (GameTask::instance_ == 0 || GameTask::instance_->GetGlobalFlag(0xA1E) <= 0) {
            return true;
        }
    }
    return false;
}

// The view must have been the same for some time, or the key must be pressed.
static inline int IsLookKey(int checkTime) {
    if (Config::instance_->mUnk0B0 != 0) {
        return Config::instance_->mUnk48C.fn_801240B4(0x24);
    }
    GameTask* game = GameTask::instance_;
    if (game->mCamera.mMode != game->mCamera.mPrevMode || (checkTime != 0 && game->mCamera.mUnk808 < 15)) {
        return 0;
    }
    return 1;
}

static inline atn::ColliSegment GetLookLine(const GameCamera* camera, float length) {
    atn::ColliSegment line;
    line.mStart = camera->mCamera.GetPosition();
    line.mEnd = camera->mCamera.GetTarget();
    line.mEnd -= line.mStart;
    line.mEnd.fn_800F7FF0();
    line.mEnd *= length;
    line.mEnd += line.mStart;
    return line;
}

// First character of a manager. The friends are the players behind the first one.
static inline NpcTask* GetTop(NpcManager* manager) { return manager->GetHead(); }
static inline EnemyTask* GetTop(EnemyManager* manager) { return manager->GetHead(); }
static inline PlayerTask* GetTop(FriendManager* manager) { return manager->GetFriendTop(); }

static inline NpcTask* FindChara(NpcManager* manager, const gs::NpcSetPoint& point) {
    NpcTask* chara;
    for (chara = GetTop(manager); chara != 0; chara = chara->GetNext()) {
        if (point.mId == chara->mUnk58) {
            break;
        }
    }
    return chara;
}
static inline EnemyTask* FindChara(EnemyManager* manager, const gs::NpcSetPoint& point) {
    EnemyTask* chara;
    for (chara = GetTop(manager); chara != 0; chara = chara->GetNext()) {
        if (point.mId == chara->mUnk58) {
            break;
        }
    }
    return chara;
}
static inline PlayerTask* FindChara(FriendManager* manager, const gs::NpcSetPoint& point) {
    PlayerTask* chara;
    for (chara = GetTop(manager); chara != 0; chara = chara->GetNext()) {
        if (point.mId == chara->mUnk58) {
            break;
        }
    }
    return chara;
}

static inline CharaTask* FindCharaById(NpcManager* manager, int id) { return manager->FindByField58(id); }
static inline CharaTask* FindCharaById(EnemyManager* manager, int id) { return manager->FindByField58(id); }
static inline CharaTask* FindCharaById(FriendManager* manager, int id) {
    return PlayerManager::instance_->FindByField58(id);
}


// The names of the inline functions are descriptive.
static inline void Warp(CharaTask* chara, const gs::WarpPoint* point) {
    if (chara->mUnk12A4_80) {
        chara->fn_801539E0();
    }
    if (chara->mUnk12A5_04) {
        chara->StopModelEfp(0);
        chara->PlayModelEfp();
    }
    chara->SetPosition(point->mPosition);
    chara->SetRotation(atn::Vector3(0.0f, point->mRotationY, 0.0f));
    int flag = chara->mColliCapsule.GetFlags() & 1;
    chara->Update();
    if (flag) {
        chara->mColliCapsule.SetFlags(1);
    } else {
        chara->mColliCapsule.ClearFlags(1);
    }
}

static inline void SetArmsVisible(CharaTask* chara, int visible) {
    if (visible != 0) {
        chara->ChangeArms(0, 0, 0);
    } else {
        if (chara->GetUnk12A7_20()) {
            chara->mUnk12A7_20 = 0;
        }
        if (chara->mUnk12A4_80) {
            chara->fn_801539E0();
        }
        chara->fn_8014EEC4(0);
    }
}

// The point that the camera looks at: the neck, else about the same height from the head or the body.
static inline atn::Vector3 GetAttentionPosition(const CharaTask* chara) {
    const atn::ModelBase* model = &chara->mModel;
    const atn::Matrix3x4* neck = model->GetNodeMatrix("neck");
    if (neck != 0) {
        return atn::GetTranslation(*neck);
    }
    const atn::Matrix3x4* head = model->GetNodeMatrix("head");
    if (head != 0) {
        return atn::GetTranslation(*head) - atn::Vector3(0.0f, -1.0f, 0.0f);
    }
    const atn::Matrix3x4* body = model->GetNodeMatrix("spine1");
    if (body != 0) {
        return atn::GetTranslation(*body) + atn::Vector3(0.0f, 2.0f, 0.0f);
    }
    return chara->fn_801781B0();
}

const gs::ScriptCommand* GameEventScript::FindLabel(const gs::EventScript* page, int label) const {
    const gs::ScriptCommand* command = page->GetCommands();
    for (unsigned int i = 0; i < page->mCommandCount; i++) {
        if (command->mId == 9 && !command->IsSkipped() && static_cast<const Com009*>(command)->mLabel == label) {
            return command;
        }
        command = fn_8039CCB4(command);
    }
    return 0;
}

// Closes the window, unless the next command is a message as well.
void GameEventScript::CloseMessage(const gs::ScriptCommand* next) {
    if (!fn_8039CCD0(next)) {
        GameUI::instance_->mUnk263C->Close(0);
        PlayerManager::instance_->GetHead()->SetControlMode(1);
    }
}

int GameEventScript::IsKeyPressed() const {
    if (IsKeyDisabled()) {
        return 0;
    }
    return Config::instance_->mUnk48C.fn_801231D0(0);
}

CharaTask* GameEventScript::FindCharaOfType(int type, int id) const {
    CharaTask* chara = 0;
    switch (type) {
    case 0:
        chara = GetLeader();
        break;
    case TRIGGER_NPC:
        chara = NpcManager::instance_->FindByField58(id);
        if (TownTask::instance_ != 0 && chara != 0 && chara->IsDeletedTask()) {
            chara = 0;
        }
        break;
    case TRIGGER_ENEMY:
        chara = EnemyManager::instance_->FindByField58(id);
        break;
    case TRIGGER_FRIEND:
        chara = PlayerManager::instance_->FindByField58(id);
        break;
    }
    return chara;
}

template <typename T>
bool GameEventScript::HasPage(const T& place) {
    for (int i = 0; i < place.mPages.size(); i++) {
        const gs::EventScript* page = fn_8039CC24(place.mPages[i]);
        if (page != 0 && fn_80398530(page)) {
            return true;
        }
    }
    return false;
}
// The pages of a character also need their conditions for global flags, if a flag of the character asks for it.
template <>
bool GameEventScript::HasPage(const gs::NpcSetPoint& point) {
    bool onlyChapter = (point.mFlags & 0x800) != 0x800;
    for (int i = 0; i < point.mPages.size(); i++) {
        const gs::EventScript* page = fn_8039CC24(point.mPages[i]);
        if (page != 0) {
            if ((onlyChapter && fn_80398530(page)) || (!onlyChapter && fn_80398590(page, 1))) {
                return true;
            }
        }
    }
    return false;
}

// 0x803935AC
atn::SoundHandle fn_803935AC(const char* name, float volume) {
    if (atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->mUnk34D0 = 5;
    }
    atn::SoundHandle sound = atn::SE::Play(name, volume, 0, -1);
    if (atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->mUnk34D0 = 0;
    }
    return sound;
}

// 0x803935FC
atn::SoundHandle fn_803935FC(int sound, float volume) {
    return fn_803935AC(sSeNames[sound], volume);
}

// 0x80393610
GameEventScript* GameEventScript::SetTask(GameScene* scene, const char* name, int mapType, int arg3) {
    if (scene != 0) {
        return new (MEMORY_TAG_3, "", "", 0) GameEventScript(scene, name, mapType, arg3);
    }
    return 0;
}

// 0x803936A4
GameEventScript::GameEventScript(GameScene* scene, const char* name, int mapType, int arg3)
    : atn::Task(scene),
      mPageCount(0),
      mScene(scene),
      mUnk8C(0),
      mUnk9C(0),
      mUnkA0(0),
      mUnkA4(0),
      mUnkD0(0),
      mUnkD4(-1),
      mUnkD8(0),
      mUnkDC(0),
      mUnkE0(0),
      mUnkE4(0),
      mUnkE8(0),
      mUnkEC(0),
      mUnkF0(0),
      mUnkF4(0),
      mUnkF8(0),
      mUnk37C(0),
      mUnk380(0) {
    memset(mUnk64, 0, sizeof(mUnk64));
    mFiles[0].VFunc01(name);
    if (mapType == 1 && Config::instance_->mLoadTownSubScript != 0) {
        std::string path = "/game_scene/tw_subquest.sc";
        if (atn::FileExist(path.c_str()) && arg3 != 3) {
            mFiles[1].VFunc01(path.c_str());
        }
        path = "/game_scene/tw_hintnpc.sc";
        if (atn::FileExist(path.c_str())) {
            mFiles[2].VFunc01(path.c_str());
        }
    } else {
        for (int i = 1; i < 3; i++) {
            std::string path = atn::FileGetNameWithoutExtension(name);
            path += "_sub";
            path += fn_80393BEC(i);
            path += ".sc";
            if (atn::FileExist(path.c_str())) {
                mFiles[i].VFunc01(path.c_str());
            }
        }
    }
    memset(mUnk154, 0, sizeof(mUnk154));
}

// 0x8039431F
// Its strings are in the string pool of the file, so it is static. The name is descriptive.
static inline void SetLog(GameEventScript* script, int log) {
    if (script->mUnk37C != log) {
        script->mUnk37C = log;
        if (atn::ErrorMessage::instance_ != 0) {
            if (script->mUnk37C != 0) {
                atn::ErrorMessage::instance_->fn_80069D48("EventScript Log START");
                if (script->mUnk364.size() == 0) {
                    script->mUnk364.Create(script->mScene->mUnk80.size(), MEMORY_TAG_1);
                }
                if (script->mUnk36C.size() == 0) {
                    script->mUnk36C.Create(script->mScene->mUnk88.size(), MEMORY_TAG_1);
                }
                if (script->mUnk374.size() == 0) {
                    script->mUnk374.Create(script->mScene->mUnk90.size(), MEMORY_TAG_1);
                }
                if (script->mUnk354.size() == 0) {
                    script->mUnk354.Create(script->mScene->mUnkE4.size(), MEMORY_TAG_1);
                }
                if (script->mUnk35C.size() == 0) {
                    script->mUnk35C.Create(script->mScene->mUnkEC.size(), MEMORY_TAG_1);
                }
            } else {
                atn::ErrorMessage::instance_->fn_80069D48("EventScript Log END");
            }
        }
    }
}

// 0x80394320
GameEventScript::~GameEventScript() {
    SetLog(this, 0);
}

// 0x80394BA4
bool GameEventScript::Query() {
    for (int i = 0; i < 3; i++) {
        if (mFiles[i].IsLoading()) {
            return false;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (mFiles[i].GetBuffer() != 0) {
            unsigned int size = mFiles[i].GetSize();
            fn_8039BDB4(i, (ScriptFile*)mFiles[i].GetBuffer(), size);
        }
    }
    return true;
}

// 0x80394C68
void GameEventScript::fn_80394C68() {
    mNpcs.Create(mScene->mUnk80.size(), MEMORY_TAG_1);
    mEnemies.Create(mScene->mUnk88.size(), MEMORY_TAG_1);
    mFriends.Create(mScene->mUnk90.size(), MEMORY_TAG_1);
    mBoxes.Create(mScene->mUnkE4.size(), MEMORY_TAG_1);
    mSpheres.Create(mScene->mUnkEC.size(), MEMORY_TAG_1);
    mColliBoxes.Create(mScene->mUnkE4.size(), MEMORY_TAG_1);
    mUnk144.Create(mScene->mUnkE4.size(), MEMORY_TAG_1);
    mUnk14C.Create(mScene->mUnkEC.size(), MEMORY_TAG_1);
    GameScene* scene = mScene;
    for (unsigned int i = 0; i < scene->mUnkE4.size(); i++) {
        const gs::EventBox& box = scene->mUnkE4[i];
        atn::Vector3 position = box.mPosition;
        position.y += box.mSize.y;
        mColliBoxes[i].fn_800575BC(position, atn::Vector3(0.0f, box.mRotationY, 0.0f), box.mSize);
        for (unsigned int j = 0; j < scene->mUnkE4.size(); j++) {
            if (i == j || box.mParent == j || scene->mUnkE4[j].mParent == i ||
                (box.mParent >= 0 && box.mParent == scene->mUnkE4[j].mParent)) {
                mUnk144[i].push_back(j);
            }
        }
    }
    for (unsigned int i = 0; i < scene->mUnkEC.size(); i++) {
        const gs::EventSphere& sphere = scene->mUnkEC[i];
        for (unsigned int j = 0; j < scene->mUnkEC.size(); j++) {
            if (i == j || sphere.mParent == j || scene->mUnkEC[j].mParent == i ||
                (sphere.mParent >= 0 && sphere.mParent == scene->mUnkEC[j].mParent)) {
                mUnk14C[i].push_back(j);
            }
        }
    }
    fn_80395848(1);
    mUnkB0 = 0;
    mUnkD4 = -1;
    mUnkD8 = 0;
}

// 0x803957F0
void GameEventScript::fn_803957F0(int id) {
    for (int i = 0; i < mScene->mUnk80.size(); i++) {
        if (id == mScene->mUnk80[i].mId) {
            mNpcs[i].mFlags &= ~EventPageInfo::FLAG_UNK2;
            return;
        }
    }
}

// 0x80395848
void GameEventScript::fn_80395848(int init) {
    UpdatePages(mScene->mUnk80, mNpcs, mUnk364, NpcManager::instance_, TRIGGER_NPC, init, 0);
    UpdatePages(mScene->mUnk88, mEnemies, mUnk36C, EnemyManager::instance_, TRIGGER_ENEMY, init, 0);
    UpdatePages(mScene->mUnk90, mFriends, mUnk374, FriendManager::instance_, TRIGGER_FRIEND, init,
                PlayerManager::instance_->GetHead());
    GameScene* scene = mScene;
    for (unsigned int i = 0; i < scene->mUnkE4.size(); i++) {
        const gs::EventBox& box = scene->mUnkE4[i];
        if (box.mParent < 0) {
            if (init != 0 && TownTask::instance_ != 0 && !HasPage(box)) {
                mBoxes[i].mFlags |= EventPageInfo::FLAG_NO_PAGE;
            }
            if ((mBoxes[i].mFlags & EventPageInfo::FLAG_NO_PAGE) != EventPageInfo::FLAG_NO_PAGE) {
                int no = GetPageNo(box);
                if (box.mHasTreasure != 0) {
                    const db::TreasureBoxParam* treasure = fn_8021ECD0(box.mTreasureNo);
                    if (treasure != 0 && GameTask::instance_ != 0 &&
                        GameTask::instance_->GetGlobalFlag(treasure->mGlobalFlag) > 0) {
                        no = -1;
                    }
                }
                mBoxes[i].mFlags &= ~EventPageInfo::FLAG_LEFT;
                if (no != mBoxes[i].mPage) {
                    mBoxes[i].mFlags &= ~EventPageInfo::FLAG_ENTERED;
                    mBoxes[i].mFlags &= ~EventPageInfo::FLAG_INSIDE;
                    mBoxes[i].mPage = no;
                    const gs::EventScript* page = no >= 0 ? fn_8039CC24(box.mPages[no]) : 0;
                    if (page != 0 && (page->mUnkB8 & 1) == 1) {
                        mColliBoxes[i].SetFlags(1);
                        mColliBoxes[i].SetAttribute(box.mUnk38);
                        mColliBoxes[i].SetAttributeId(box.mUnk3C);
                        mColliBoxes[i].SetFlag(0x20, (page->mUnkB8 & 4) == 4);
                    } else {
                        mColliBoxes[i].ClearFlags(1);
                    }
                }
                if (mUnk37C != 0) {
                    mUnk354[i].mUnk04 = TRIGGER_EVENT_BOX;
                    mUnk354[i].mUnk08 = box.mId;
                    mUnk354[i].mUnk10 = mBoxes[i].mPage;
                    mUnk354[i].mUnk14 = no;
                }
            }
        }
    }
    GameScene* sphereScene = mScene;
    for (unsigned int i = 0; i < sphereScene->mUnkEC.size(); i++) {
        const gs::EventSphere& sphere = sphereScene->mUnkEC[i];
        if (sphere.mParent < 0) {
            if (init != 0 && TownTask::instance_ != 0 && !HasPage(sphere)) {
                mSpheres[i].mFlags |= EventPageInfo::FLAG_NO_PAGE;
            }
            if ((mSpheres[i].mFlags & EventPageInfo::FLAG_NO_PAGE) != EventPageInfo::FLAG_NO_PAGE) {
                int no = GetPageNo(sphere);
                mSpheres[i].mFlags &= ~EventPageInfo::FLAG_LEFT;
                if (no != mSpheres[i].mPage) {
                    mSpheres[i].mFlags &= ~EventPageInfo::FLAG_ENTERED;
                    mSpheres[i].mFlags &= ~EventPageInfo::FLAG_INSIDE;
                    mSpheres[i].mPage = no;
                }
                if (mUnk37C != 0) {
                    mUnk35C[i].mUnk04 = TRIGGER_EVENT_SPHERE;
                    mUnk35C[i].mUnk08 = sphere.mId;
                    mUnk35C[i].mUnk10 = mSpheres[i].mPage;
                    mUnk35C[i].mUnk14 = no;
                }
            }
        }
    }
}

// 0x80398590, inlined in GetPageNo.
inline bool GameEventScript::fn_80398590(const gs::EventScript* page, int onlyGlobal) {
    bool result = false;
    if (page != 0 && fn_80398530(page)) {
        const gs::ScriptCondition* condition = page->mConditions;
        result = true;
        for (int i = 0; i < page->mConditionCount; i++) {
            if (onlyGlobal == 0 || condition->mType == 1) {
                if (!IsTrue(page->mId, condition)) {
                    result = false;
                    break;
                }
            }
            condition++;
        }
    }
    return result;
}

// 0x80396F44
template <typename T>
int GameEventScript::GetPageNo(const T& place) {
    if (place.mPageMode != 0 && GameTask::instance_ != 0) {
        int isOn;
        if (GameTask::instance_->mUnk5694 != 0) {
            isOn = (place.mPageMode >> 1) & 1;
        } else {
            isOn = place.mPageMode & 1;
        }
        if (isOn == 0) {
            return -1;
        }
    }
    int flag = GameTask::instance_->GetGlobalFlag(0x1B);
    int no = -1;
    for (int i = place.mPages.size() - 1; i >= 0; i--) {
        if (fn_80398590(fn_8039CC24(place.mPages[i]), 0)) {
            no = i;
            break;
        }
    }
    if (flag != 0 && no >= 0) {
        const gs::EventScript* page = fn_8039CC24(place.mPages[no]);
        const gs::ScriptCondition* condition = page->mConditions;
        bool found = false;
        for (int i = 0; i < page->mConditionCount; i++) {
            if (condition->mType == 1 && condition->mIndex == 0x1B) {
                found = true;
                break;
            }
            condition++;
        }
        if (!found) {
            no = -1;
        }
    }
    return no;
}

// 0x80397BEC
template <typename Manager>
void GameEventScript::UpdatePages(const atn::SimpleArray<gs::NpcSetPoint>& points,
                                  atn::SimpleArray<EventPageInfo>& infos, atn::SimpleArray<EventScriptState>& states,
                                  Manager* manager, int type, int init, PlayerTask* player) {
    for (unsigned int i = 0; i < points.size(); i++) {
        const gs::NpcSetPoint& point = points[i];
        if (init != 0 && TownTask::instance_ != 0 && !HasPage(point)) {
            infos[i].mFlags |= EventPageInfo::FLAG_NO_PAGE;
        }
        if ((infos[i].mFlags & EventPageInfo::FLAG_NO_PAGE) != EventPageInfo::FLAG_NO_PAGE) {
            int no = GetPageNo(point);
            CharaTask* chara = FindChara(manager, point);
            const gs::EventScript* page = no >= 0 ? fn_8039CC24(point.mPages[no]) : 0;
            if ((infos[i].mFlags & EventPageInfo::FLAG_UNK2) != EventPageInfo::FLAG_UNK2) {
                if (no >= 0) {
                    if (chara != 0 && !chara->IsDeletedTask()) {
                        const gs::WarpPoint* start = mScene->FindPoint(page->mUnkC0);
                        if (start != 0) {
                            chara->SetPosition(start->mPosition);
                            chara->SetRotation(atn::Vector3(0.0f, start->mRotationY, 0.0f));
                        }
                        chara->fn_80154654(chara->mUnkC50, point.mUnk24);
                        chara->fn_80176ACC();
                        infos[i].mFlags |= EventPageInfo::FLAG_UNK2;
                    }
                } else if (chara != 0 && chara->IsQueriedTask() && !chara->IsFreezeTask()) {
                    chara->fn_801765D8();
                }
            } else if (no != infos[i].mPage && (chara != 0 || player == 0 || point.mId != player->mUnk58)) {
                if (no >= 0) {
                    if ((chara->mUnkC50 != chara->GetType() || point.mUnk24 != chara->mUnkC54) && point.mUnk24 != 0) {
                        chara->fn_80154654(chara->GetType(), point.mUnk24);
                    }
                    if (chara->IsFreezeTask()) {
                        const gs::WarpPoint* start = mScene->FindPoint(page->mUnkC0);
                        if (start != 0) {
                            chara->SetPosition(start->mPosition);
                            chara->SetRotation(atn::Vector3(0.0f, start->mRotationY, 0.0f));
                        } else {
                            chara->SetPosition(point.mPosition);
                            chara->SetRotation(atn::Vector3(0.0f, point.mRotationY, 0.0f));
                        }
                        if (chara->IsUnkG() && chara->IsUnkI()) {
                            bool reset = true;
                            if (infos[i].mPage >= 0 && no >= 0) {
                                MapTask* map = mScene != 0 ? mScene->mMap : 0;
                                // In these maps an enemy keeps its state when its page changes.
                                if (map != 0 && map->mType == 2 &&
                                    ((map->mId == 1 && map->mSubId == 1) || (map->mId == 3 && map->mSubId == 1) ||
                                     (map->mId == 12 && map->mSubId == 3) || (map->mId == 22 && map->mSubId == 1) ||
                                     (map->mId == 22 && map->mSubId == 2) || (map->mId == 36 && map->mSubId == 1) ||
                                     (map->mId == 36 && map->mSubId == 2) || (map->mId == 36 && map->mSubId == 3) ||
                                     (map->mId == 36 && map->mSubId == 4) || (map->mId == 39 && map->mSubId == 3))) {
                                    reset = false;
                                }
                            }
                            if (GimmickManager::instance_ != 0 && fn_803EE45C(GimmickManager::instance_, chara)) {
                                reset = false;
                            }
                            if (reset) {
                                chara->mStatus.ResetHpMp();
                                chara->mStatus.mUnk224 = chara->mStatus.mUnkE8.mUnk98;
                                chara->mActionMode = 0;
                                chara->SetTaskPause(0);
                                if (chara->GetUnk12A4_02()) {
                                    chara->mUnk12A4_02 = 0;
                                }
                                chara->mUnk12A6_80 = 0;
                                chara->Update();
                            }
                        }
                        chara->fn_80176ACC();
                    }
                } else if (!chara->IsFreezeTask()) {
                    chara->fn_801765D8();
                }
            }
            if (chara != 0 && !chara->IsFreezeTask() && page != 0) {
                if ((page->mUnkB8 & 8) == 8) {
                    chara->mUnk54C |= 0x400000;
                } else {
                    chara->mUnk54C &= ~0x400000;
                }
            }
            if (no != infos[i].mPage) {
                infos[i].mFlags &= ~EventPageInfo::FLAG_ENTERED;
                infos[i].mFlags &= ~EventPageInfo::FLAG_INSIDE;
            }
            if (mUnk37C != 0) {
                states[i].mUnk04 = type;
                states[i].mUnk08 = point.mId;
                states[i].mUnk10 = infos[i].mPage;
                states[i].mUnk14 = no;
            }
            infos[i].mPage = no;
        }
    }
}

// 0x80398530
bool GameEventScript::fn_80398530(const gs::EventScript* page) const {
    return page->IsForScene(GameTask::instance_->mSceneNo);
}

// 0x80398704
void GameEventScript::LoopExecute() {
    if (Config::instance_->mPauseScriptExecute != 0) {
        return;
    }
    if (mUnkE4 != 0 && GameTask::instance_ != 0) {
        GameTask::instance_->mCamera.mAttention.mPosition = GetAttentionPosition(mUnkE4);
    }
    if (mUnk8C != 0) {
        static const ExecFunc waitFuncs[] = {
            0,
            &GameEventScript::fn_8039D274,
            0,
            0,
            &GameEventScript::fn_8039D99C,
            &GameEventScript::fn_8039DA00,
            0,
            &GameEventScript::fn_8039DB2C,
            &GameEventScript::fn_8039E328,
            0,
            0,
            0,
            0,
            0,
            0,
            &GameEventScript::fn_8039EBB8,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            &GameEventScript::fn_803A1DB0,
            0,
            &GameEventScript::fn_803A2378,
            &GameEventScript::fn_803A2600,
            &GameEventScript::fn_803A2E20,
            0,
            &GameEventScript::fn_803A362C,
            &GameEventScript::fn_803A36D8,
            0,
            &GameEventScript::fn_803A3AB4,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            &GameEventScript::fn_803A49F4,
            0,
            0,
            0,
            0,
            0,
            &GameEventScript::fn_803A59D4,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            &GameEventScript::fn_803A7D94,
            0,
            0,
            0,
            0,
            0,
            &GameEventScript::fn_803A8470,
            0,
            &GameEventScript::fn_803A914C,
            &GameEventScript::fn_803A956C,
            &GameEventScript::fn_803A98EC,
            &GameEventScript::fn_803A9DBC,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            &GameEventScript::fn_803AB1B0,
            &GameEventScript::fn_803AB26C,
            &GameEventScript::fn_803AB368,
        };
        ExecResult result;
        (this->*waitFuncs[mUnk90->mId])(result, mUnk90);
        bool end;
        if (result.mWait != 0) {
            end = false;
        } else if (result.mNext != 0) {
            end = fn_8039CF8C(mUnk94, result.mNext);
        } else {
            end = true;
        }
        if (!end) {
            return;
        }
    }
    mUnk8C = 0;
    for (unsigned int i = 0; i < mPointMoves.size();) {
        PointMoveInfo info = mPointMoves[i];
        if (info.mChara->mPointMove.mUnk2C != 0) {
            mPointMoves.erase(mPointMoves.begin() + i);
            if (info.mNext != 0 && !fn_8039CF8C(info.mPage, info.mNext)) {
                mUnk8C = 1;
                mUnk9C = info.mTrigger;
                mUnkA0 = info.mId;
                return;
            }
        } else {
            i++;
        }
    }
    if (mUnkF0 != 0) {
        mUnkF0 = 0;
        fn_803ACD08();
    }
    fn_80395848(0);
    if (mUnkD0 != 0) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player->mPointMove.mUnk2C != 0) {
            player->SetControlMode(1);
            mUnkD0 = 0;
        }
    }
    if (mUnk37C != 0 && (mUnk8C == 0 || mUnk380 == 0)) {
        mUnk380 = mUnk8C;
        fn_803AB428(mUnk364);
        fn_803AB428(mUnk36C);
        fn_803AB428(mUnk374);
        fn_803AB428(mUnk35C);
        fn_803AB428(mUnk354);
    }
    mUnkF4 = 0;
    FindKeyPage(NpcManager::instance_, mScene->mUnk80, mNpcs, TRIGGER_NPC);
    FindKeyPage(EnemyManager::instance_, mScene->mUnk88, mEnemies, TRIGGER_ENEMY);
    FindKeyPage(FriendManager::instance_, mScene->mUnk90, mFriends, TRIGGER_FRIEND);
    fn_8039AB10();
    fn_8039AF50();
    GameUI::instance_->mUnkC38 = 0;
    ShowMarks(NpcManager::instance_, mScene->mUnk80, mNpcs, TRIGGER_NPC);
    ShowMarks(EnemyManager::instance_, mScene->mUnk88, mEnemies, TRIGGER_ENEMY);
    ShowMarks(FriendManager::instance_, mScene->mUnk90, mFriends, TRIGGER_FRIEND);
    fn_8039B2BC();
    fn_8039B7B0();
    mUnkF8 = 0;
    if (mUnk8C == 0) {
        StartPages(NpcManager::instance_, mScene->mUnk80, mNpcs, TRIGGER_NPC);
    }
    if (mUnk8C == 0) {
        StartPages(EnemyManager::instance_, mScene->mUnk88, mEnemies, TRIGGER_ENEMY);
    }
    if (mUnk8C == 0) {
        StartPages(FriendManager::instance_, mScene->mUnk90, mFriends, TRIGGER_FRIEND);
    }
    if (mUnk8C == 0) {
        fn_80399148();
    }
    if (mUnk8C == 0) {
        fn_80399734();
    }
    if (mUnkF8 == 0) {
        mUnkD4 = 0;
        mUnkD8 = 0;
    }
    mUnkB0++;
    if (mUnk8C == 0 && mUnkE0 > 0) {
        mUnkE0--;
    }
    fn_803ACD08();
}

// 0x80399148
void GameEventScript::fn_80399148() {
    mUnk98 = 0;
    mUnk9C = TRIGGER_EVENT_BOX;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Sphere playerSphere = GetEventSphere(player);
    GameScene* scene = mScene;
    GameUI::Unk764 help;
    for (unsigned int i = 0; i < scene->mUnkE4.size(); i++) {
        bool end = false;
        const gs::EventBox& place = scene->mUnkE4[i];
        mUnkA0 = place.mId;
        int no = place.mParent >= 0 ? place.mParent : i;
        EventPageInfo& info = mBoxes[no];
        if (info.mPage >= 0) {
            mUnkA4 = info.mPage;
            const gs::EventScript* page = fn_8039CC24(scene->mUnkE4[no].mPages[info.mPage]);
            if (page != 0) {
                bool start = false;
                if (page->mTrigger == gs::EventScript::TRIGGER_KEY) {
                    if ((info.mFlags & EventPageInfo::FLAG_KEY) == EventPageInfo::FLAG_KEY && mUnkF4 == &info) {
                        help.mUnk14 = 1;
                        help.mUnk00 = 6;
                        switch (page->mUnkC4) {
                        case 1:
                            help.mUnk04 = 1;
                            break;
                        case 2:
                            help.mUnk04 = 6;
                            break;
                        case 3:
                            help.mUnk04 = 7;
                            break;
                        case 4:
                            help.mUnk04 = 8;
                            break;
                        case 5:
                            help.mUnk04 = 9;
                            break;
                        case 6:
                            help.mUnk04 = 2;
                            break;
                        case 7:
                            help.mUnk04 = 10;
                            break;
                        case 8:
                            help.mUnk04 = 11;
                            break;
                        case 9:
                            help.mUnk04 = 18;
                            break;
                        case 10:
                            help.mUnk04 = 21;
                            break;
                        case 11:
                            help.mUnk04 = 22;
                            break;
                        default:
                            help.mUnk04 = 1;
                            break;
                        }
                        GameUI::instance_->mUnk764 = help;
                        if (IsKeyPressed()) {
                            mUnkE0 = 36;
                            start = true;
                            if (GameUI::instance_ != 0) {
                                fn_803E3384(GameUI::instance_);
                            }
                        }
                    }
                } else if (page->mTrigger == gs::EventScript::TRIGGER_ENTER) {
                    if (fn_803ACE18(i, playerSphere, 1)) {
                        if ((info.mFlags & EventPageInfo::FLAG_ENTERED) != EventPageInfo::FLAG_ENTERED) {
                            start = true;
                        }
                        info.mFlags |= EventPageInfo::FLAG_ENTERED;
                    } else {
                        info.mFlags &= ~EventPageInfo::FLAG_ENTERED;
                    }
                } else if (page->mTrigger == gs::EventScript::TRIGGER_LEAVE) {
                    if (fn_803ACE18(i, playerSphere, 1)) {
                        info.mFlags |= EventPageInfo::FLAG_INSIDE;
                    } else {
                        if ((info.mFlags & EventPageInfo::FLAG_INSIDE) == EventPageInfo::FLAG_INSIDE) {
                            start = true;
                        }
                        info.mFlags &= ~EventPageInfo::FLAG_INSIDE;
                    }
                } else if (page->mTrigger == gs::EventScript::TRIGGER_OUTSIDE) {
                    if (!fn_803ACE18(i, playerSphere, 1)) {
                        if ((info.mFlags & EventPageInfo::FLAG_LEFT) != EventPageInfo::FLAG_LEFT) {
                            start = true;
                        }
                        info.mFlags |= EventPageInfo::FLAG_LEFT;
                    }
                } else if (page->mTrigger == gs::EventScript::TRIGGER_AUTO) {
                    start = true;
                }
                if (start) {
                    for (int j = 0; j < page->mConditionCount; j++) {
                        if (page->mConditions[j].mType < 0) {
                            mUnk138[page->mId] = true;
                            break;
                        }
                    }
                    if (!fn_8039CF8C(page, page->GetCommands())) {
                        mUnk8C = 1;
                        end = true;
                    }
                }
            }
            if (mUnk8C != 0) {
                end = true;
            }
        }
        if (end) {
            break;
        }
    }
}

// 0x80399734
void GameEventScript::fn_80399734() {
    mUnk98 = 0;
    mUnk9C = TRIGGER_EVENT_SPHERE;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Sphere playerSphere = GetEventSphere(player);
    GameScene* scene = mScene;
    GameUI::Unk764 help;
    for (unsigned int i = 0; i < scene->mUnkEC.size(); i++) {
        bool end = false;
        const gs::EventSphere& place = scene->mUnkEC[i];
        mUnkA0 = place.mId;
        int no = place.mParent >= 0 ? place.mParent : i;
        EventPageInfo& info = mSpheres[no];
        if (info.mPage >= 0) {
            mUnkA4 = info.mPage;
            const gs::EventScript* page = fn_8039CC24(scene->mUnkEC[no].mPages[info.mPage]);
            if (page != 0) {
                bool start = false;
                switch (page->mTrigger) {
                case gs::EventScript::TRIGGER_KEY:
                    if ((info.mFlags & EventPageInfo::FLAG_KEY) == EventPageInfo::FLAG_KEY && mUnkF4 == &info) {
                        help.mUnk14 = 1;
                        help.mUnk00 = 6;
                        switch (page->mUnkC4) {
                        case 1:
                            help.mUnk04 = 1;
                            break;
                        case 2:
                            help.mUnk04 = 6;
                            break;
                        case 3:
                            help.mUnk04 = 7;
                            break;
                        case 4:
                            help.mUnk04 = 8;
                            break;
                        case 5:
                            help.mUnk04 = 9;
                            break;
                        case 6:
                            help.mUnk04 = 2;
                            break;
                        case 7:
                            help.mUnk04 = 10;
                            break;
                        case 8:
                            help.mUnk04 = 11;
                            break;
                        case 9:
                            help.mUnk04 = 18;
                            break;
                        case 10:
                            help.mUnk04 = 21;
                            break;
                        case 11:
                            help.mUnk04 = 22;
                            break;
                        default:
                            help.mUnk04 = 1;
                            break;
                        }
                        GameUI::instance_->mUnk764 = help;
                        if (IsKeyPressed()) {
                            mUnkE0 = 36;
                            start = true;
                            if (GameUI::instance_ != 0) {
                                fn_803E3384(GameUI::instance_);
                            }
                        }
                    }
                    break;
                case gs::EventScript::TRIGGER_ENTER:
                    if (fn_803ACF88(i, playerSphere, 1)) {
                        if ((info.mFlags & EventPageInfo::FLAG_ENTERED) != EventPageInfo::FLAG_ENTERED) {
                            start = true;
                        }
                        info.mFlags |= EventPageInfo::FLAG_ENTERED;
                    } else {
                        info.mFlags &= ~EventPageInfo::FLAG_ENTERED;
                    }
                    break;
                case gs::EventScript::TRIGGER_LEAVE:
                    if (fn_803ACF88(i, playerSphere, 1)) {
                        info.mFlags |= EventPageInfo::FLAG_INSIDE;
                    } else {
                        if ((info.mFlags & EventPageInfo::FLAG_INSIDE) == EventPageInfo::FLAG_INSIDE) {
                            start = true;
                        }
                        info.mFlags &= ~EventPageInfo::FLAG_INSIDE;
                    }
                    break;
                case gs::EventScript::TRIGGER_OUTSIDE:
                    if (!fn_803ACF88(i, playerSphere, 1)) {
                        if ((info.mFlags & EventPageInfo::FLAG_LEFT) != EventPageInfo::FLAG_LEFT) {
                            start = true;
                        }
                        info.mFlags |= EventPageInfo::FLAG_LEFT;
                    }
                    break;
                case gs::EventScript::TRIGGER_AUTO:
                    start = true;
                    break;
                case gs::EventScript::TRIGGER_LOOK: {
                    GameCamera* camera = &GameTask::instance_->mCamera;
                    atn::Sphere target;
                    target.mCenter = place.mPosition;
                    target.mRadius = place.mRadius;
                    if (CanLook(camera)) {
                        atn::ColliSegment line = GetLookLine(camera, 1200.0f);
                        atn::Sphere sphere = target;
                        if (atn::fn_80051B70(line, sphere) &&
                            fn_803ABE54(line.mStart, sphere.mCenter, sphere.mRadius) && IsLookKey(1)) {
                            start = true;
                        }
                    }
                    break;
                }
                case gs::EventScript::TRIGGER_LOOK_LONG: {
                    GameCamera* camera = &GameTask::instance_->mCamera;
                    bool isLookedAt = false;
                    atn::Sphere target;
                    target.mCenter = place.mPosition;
                    target.mRadius = place.mRadius;
                    if (CanLook(camera)) {
                        atn::ColliSegment line = GetLookLine(camera, 80.0f);
                        atn::Sphere sphere = target;
                        if (atn::fn_80051B70(line, sphere) &&
                            fn_803ABE54(line.mStart, sphere.mCenter, sphere.mRadius) && IsLookKey(1)) {
                            isLookedAt = true;
                            if (mUnkD4 != page->mId) {
                                mUnkD8 = 0;
                            }
                            mUnkD4 = page->mId;
                            if (mUnkF8 == 0) {
                                mUnkF8 = page->mId;
                            }
                            mUnkD8++;
                            if (mUnkD8 > sWaitTimes[GameTask::instance_->GetGlobalFlag(0x121)]) {
                                mUnkD8 = 0;
                                start = true;
                                fn_803935FC(5, 1.0f);
                            }
                        }
                    }
                    if (!isLookedAt && mUnkD4 == page->mId) {
                        mUnkD8 = 0;
                    }
                    break;
                }
                case gs::EventScript::TRIGGER_LOOK_MARK: {
                    atn::Sphere target;
                    target.mCenter = place.mPosition;
                    target.mRadius = place.mRadius;
                    GameCamera* camera = &GameTask::instance_->mCamera;
                    if (CanLook(camera)) {
                        atn::ColliSegment line = GetLookLine(camera, 1200.0f);
                        atn::Sphere sphere = target;
                        float distance = GetDistance(sphere.mCenter, camera->mCamera.GetPosition());
                        atn::Vector3 corner0(-target.mRadius, -target.mRadius, 0.0f);
                        atn::Vector3 corner1(target.mRadius, target.mRadius, 0.0f);
                        atn::Matrix3x4 matrix = atn::GetRotationMatrix(camera->mCamera.mInverseViewMtx);
                        corner0.fn_80011410(matrix);
                        corner1.fn_80011410(matrix);
                        atn::Vector3 screen0 = target.mCenter + corner0;
                        screen0 = atn::RenderManager::instance_->GetScreenPosition(screen0);
                        atn::Vector3 screen1 = target.mCenter + corner1;
                        screen1 = atn::RenderManager::instance_->GetScreenPosition(screen1);
                        atn::Vector2 center(0.5f * (screen0.x + screen1.x), 0.5f * (screen0.y + screen1.y));
                        atn::Vector2 size(0.5f * (float)__fabs(screen0.x - screen1.x),
                                          0.5f * (float)__fabs(screen0.y - screen1.y));
                        size.x += 12.0f;
                        size.y += 12.0f;
                        bool isLockOn = false;
                        if (atn::fn_80051B70(line, sphere) &&
                            fn_803ABE54(line.mStart, sphere.mCenter, sphere.mRadius) && IsLookKey(1)) {
                            isLockOn = true;
                            fn_803E6ADC(GameUI::instance_, target.mCenter + corner0, target.mCenter + corner1);
                            start = true;
                            camera->fn_8037F690(target.mCenter);
                            fn_803935FC(5, 1.0f);
                        }
                        if (!isLockOn && distance < 1200.0f) {
                            if (fn_803ABE54(line.mStart, sphere.mCenter, sphere.mRadius) || (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xCE) != 0)) {
                                atn::Vector3 screen(center.x, center.y, screen0.z);
                                fn_803E3050(GameUI::instance_, target.mCenter, screen, size, distance);
                            }
                        }
                    }
                    break;
                }
                }
                if (start) {
                    for (int j = 0; j < page->mConditionCount; j++) {
                        if (page->mConditions[j].mType < 0) {
                            mUnk138[page->mId] = true;
                            break;
                        }
                    }
                    if (!fn_8039CF8C(page, page->GetCommands())) {
                        mUnk8C = 1;
                        end = true;
                    }
                }
            }
            if (mUnk8C != 0) {
                end = true;
            }
        }
        if (end) {
            break;
        }
    }
}

// 0x8039AB10
void GameEventScript::fn_8039AB10() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Sphere playerSphere = GetEventSphere(player);
    GameScene* scene = mScene;
    for (unsigned int i = 0; i < scene->mUnkE4.size(); i++) {
        const gs::EventBox& box = scene->mUnkE4[i];
        int no = box.mParent >= 0 ? box.mParent : i;
        EventPageInfo& info = mBoxes[no];
        if (info.mPage >= 0) {
            info.mFlags &= ~EventPageInfo::FLAG_KEY;
            const gs::EventScript* page = fn_8039CC24(scene->mUnkE4[no].mPages[info.mPage]);
            if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_KEY) {
                int canStart = 1;
                if (box.mUnk40 != 0) {
                    atn::Vector3 boxDirection(0.0f, 0.0f, 1.0f);
                    boxDirection.fn_80011410(atn::RotMatrix('y', (float)M_PI + box.mRotationY));
                    atn::Vector3 playerDirection = GetLookDirection(player);
                    canStart = boxDirection.fn_801A03E8(playerDirection) > 0.70710677f;
                }
                canStart &= fn_803ACE18(i, playerSphere, 0);
                if (canStart && CanAct(player) && !IsKeyDisabled()) {
                    info.mFlags |= EventPageInfo::FLAG_KEY;
                    info.mLength = -1.0f;
                    if (mUnkF4 == 0 || info.mLength < mUnkF4->mLength) {
                        mUnkF4 = &info;
                    }
                }
            }
        }
    }
}

// 0x8039AF50
void GameEventScript::fn_8039AF50() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Sphere playerSphere = GetEventSphere(player);
    GameScene* scene = mScene;
    for (unsigned int i = 0; i < scene->mUnkEC.size(); i++) {
        const gs::EventSphere& sphere = scene->mUnkEC[i];
        int no = sphere.mParent >= 0 ? sphere.mParent : i;
        EventPageInfo& info = mSpheres[no];
        if (info.mPage >= 0) {
            info.mFlags &= ~EventPageInfo::FLAG_KEY;
            const gs::EventScript* page = fn_8039CC24(scene->mUnkEC[no].mPages[info.mPage]);
            if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_KEY) {
                if (fn_803ACF88(i, playerSphere, 0) && CanAct(player) && !IsKeyDisabled()) {
                    info.mFlags |= EventPageInfo::FLAG_KEY;
                    info.mLength = -1.0f;
                    if (mUnkF4 == 0 || info.mLength < mUnkF4->mLength) {
                        mUnkF4 = &info;
                    }
                }
            }
        }
    }
}

// 0x8039B2BC
void GameEventScript::fn_8039B2BC() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Sphere playerSphere;
    playerSphere.mCenter = player->mUnk614;
    playerSphere.mRadius = player->mUnk620;
    atn::Sphere nearSphere = playerSphere;
    nearSphere.mRadius = 150.0f;
    atn::Sphere actionSphere;
    actionSphere.mCenter = player->mUnk614;
    actionSphere.mRadius = 30.0f;
    atn::Sphere farSphere = actionSphere;
    farSphere.mRadius = 170.0f;
    GameScene* scene = mScene;
    for (unsigned int i = 0; i < scene->mUnkE4.size(); i++) {
        const gs::EventBox& box = scene->mUnkE4[i];
        int no = box.mParent >= 0 ? box.mParent : i;
        EventPageInfo& info = mBoxes[no];
        if (info.mPage >= 0) {
            atn::ColliBoxBound bound;
            bound.mHalfSize = box.mSize;
            bound.mMatrix = atn::TransMatrix(box.mPosition);
            bound.mMatrix.fn_80149624(box.mRotationY);
            const gs::EventScript* page = fn_8039CC24(scene->mUnkE4[no].mPages[info.mPage]);
            if (page != 0 && (mUnk8C == 0 || page->mTrigger != gs::EventScript::TRIGGER_KEY) &&
                atn::fn_80051CD8(farSphere, bound) && !IsKeyDisabled() &&
                (CanAct(player) || page->mTrigger != gs::EventScript::TRIGGER_KEY)) {
                EventMark mark;
                if (page->mUnkC8 <= 0) {
                    if (page->mTrigger != gs::EventScript::TRIGGER_KEY) {
                        continue;
                    }
                    mark.mKind = 0;
                } else {
                    mark.mKind = page->mUnkC8;
                }
                mark.mPosition = box.mPosition + atn::Vector3(0.0f, 15.0f, 0.0f);
                mark.mIsNearest = mUnkF4 == &info;
                mark.mIsFar = !atn::fn_80051CD8(nearSphere, bound);
                mark.mAlpha = (GetDistance(player->mPosition, mark.mPosition) - 30.0f) / 120.0f;
                mark.mAlpha = 1.0f - CLAMP_RATE(mark.mAlpha);
                mark.mChara = 0;
                fn_803E3C78(GameUI::instance_, &mark);
            }
        }
    }
}

// 0x8039B7B0
void GameEventScript::fn_8039B7B0() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Sphere playerSphere;
    playerSphere.mCenter = player->mUnk614;
    playerSphere.mRadius = player->mUnk620;
    atn::Sphere nearSphere = playerSphere;
    nearSphere.mRadius = 150.0f;
    atn::Sphere actionSphere;
    actionSphere.mCenter = player->mUnk614;
    actionSphere.mRadius = 30.0f;
    atn::Sphere farSphere = actionSphere;
    farSphere.mRadius = 170.0f;
    GameScene* scene = mScene;
    for (unsigned int i = 0; i < scene->mUnkEC.size(); i++) {
        const gs::EventSphere& place = scene->mUnkEC[i];
        int no = place.mParent >= 0 ? place.mParent : i;
        EventPageInfo& info = mSpheres[no];
        if (info.mPage >= 0) {
            atn::Sphere sphere;
            sphere.mCenter = place.mPosition;
            sphere.mRadius = place.mRadius;
            const gs::EventScript* page = fn_8039CC24(scene->mUnkEC[no].mPages[info.mPage]);
            if (page != 0 && (mUnk8C == 0 || page->mTrigger != gs::EventScript::TRIGGER_KEY) &&
                atn::fn_80051A88(farSphere, sphere) && !IsKeyDisabled() &&
                (CanAct(player) || page->mTrigger != gs::EventScript::TRIGGER_KEY)) {
                EventMark mark;
                if (page->mUnkC8 <= 0) {
                    if (page->mTrigger != gs::EventScript::TRIGGER_KEY) {
                        continue;
                    }
                    mark.mKind = 0;
                } else {
                    mark.mKind = page->mUnkC8;
                }
                mark.mPosition = place.mPosition + atn::Vector3(0.0f, 15.0f, 0.0f);
                mark.mIsNearest = mUnkF4 == &info;
                mark.mIsFar = !atn::fn_80051A88(nearSphere, sphere);
                mark.mAlpha = (GetDistance(player->mPosition, mark.mPosition) - 30.0f) / 120.0f;
                mark.mAlpha = 1.0f - CLAMP_RATE(mark.mAlpha);
                mark.mChara = 0;
                fn_803E3C78(GameUI::instance_, &mark);
            }
        }
    }
}

// 0x8039BC6C
void GameEventScript::Draw() {
    if (Config::instance_->mDebugSceneFlag != 0) {
        atn::DrawHelper::instance_->DrawD2Rect(320.0f, 240.0f, 0.0f, 300.0f, 28.0f, 0x80000000);
        if (mUnk8C != 0) {
            char text[0x100];
            sprintf(text, "%s  ID:%d  PAGE:%d", sTriggerNames[mUnk9C], mUnkA0, mUnkA4 + 1);
            atn::DrawHelper::instance_->DrawFont(330.0f, 240.0f, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF, false, 0, 0.0f, false);
            if (mUnk94 != 0 && mUnk90 != 0) {
                sprintf(text, "COM:%s", sCommandNames[mUnk90->mId]);
                atn::DrawHelper::instance_->DrawFont(330.0f, 254.0f, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF, true, 1, 0.0f, false);
            }
        }
    }
}

// 0x8039BDB4
void GameEventScript::fn_8039BDB4(int index, ScriptFile* file, unsigned int size) {
    int count = file->mCount;
    mUnk64[index] = file;
    mPageCount += count;
    mUnk70[index] = file->mIdAddresses;
    for (int i = 0; i < count; i++) {
        int id = mUnk70[index][i].mId + index * PAGE_ID_FILE;
        mAddresses[id] = mUnk70[index][i].mAddress;
    }
}

// 0x8039BF04
bool GameEventScript::fn_8039BF04(int type, int index, int op, int valueType, int value) {
    if (GameTask::instance_ == 0) {
        return false;
    }
    int oldValue = GetFlag(type, index);
    int newValue = 0;
    switch (op) {
    case OPERATOR_SET:
        newValue = GetValue(valueType, value);
        break;
    case OPERATOR_ADD:
        newValue = GetFlag(type, index) + GetValue(valueType, value);
        break;
    case OPERATOR_SUBTRACT:
        newValue = GetFlag(type, index) - GetValue(valueType, value);
        break;
    case OPERATOR_MULTIPLY:
        newValue = GetFlag(type, index) * GetValue(valueType, value);
        break;
    case OPERATOR_DIVIDE:
        newValue = GetFlag(type, index) / GetValue(valueType, value);
        break;
    }
    bool result = SetFlag(type, index, newValue);
    if (mUnk37C != 0) {
        char text[0x100];
        sprintf(text, "%d,%s,%d,コマンド,Page%d,%s,%s%d %s %s%d,%s%d: %d -> %d,\0", mUnkB0, sTriggerNames[mUnk9C], mUnkA0,
                mUnkA4 + 1, sCommandNames[mUnk90->mId], sFlagTypeNames[type], index, sOperatorNames[op],
                sValueTypeNames[valueType], value, sFlagTypeNames[type], index, oldValue, newValue);
        mLog.push_back(text);
    }
    return result;
}

// 0x8039C7F0
bool GameEventScript::fn_8039C7F0(int type, int index, int op, int valueType, int value) {
    if (GameTask::instance_ == 0) {
        return false;
    }
    bool result = false;
    switch (op) {
    case OPERATOR_EQUAL:
        result = GetFlag(type, index) == GetValue(valueType, value);
        break;
    case OPERATOR_NOT_EQUAL:
        result = GetFlag(type, index) != GetValue(valueType, value);
        break;
    case OPERATOR_LESS:
        result = GetFlag(type, index) < GetValue(valueType, value);
        break;
    case OPERATOR_LESS_EQUAL:
        result = GetFlag(type, index) <= GetValue(valueType, value);
        break;
    case OPERATOR_GREATER:
        result = GetFlag(type, index) > GetValue(valueType, value);
        break;
    case OPERATOR_GREATER_EQUAL:
        result = GetFlag(type, index) >= GetValue(valueType, value);
        break;
    }
    return result;
}

// 0x8039CC24
const gs::EventScript* GameEventScript::fn_8039CC24(int id) {
    std::map<int, int>::iterator address = mAddresses.find(id);
    if (address != mAddresses.end()) {
        return (const gs::EventScript*)((const char*)mUnk64[id / PAGE_ID_FILE] + address->second);
    }
    return 0;
}

// 0x8039CCB4
const gs::ScriptCommand* GameEventScript::fn_8039CCB4(const gs::ScriptCommand* command) const {
    return (const gs::ScriptCommand*)((const char*)command + sCommandSizes[command->mId]);
}

// 0x8039CCD0
bool GameEventScript::fn_8039CCD0(const gs::ScriptCommand* command) {
    if (command != 0) {
        const gs::ScriptCommand* end = mUnk94->GetCommands();
        for (unsigned int i = 0; i < mUnk94->mCommandCount; i++) {
            end = fn_8039CCB4(end);
        }
        if (command < end) {
            if (command->IsSkipped() || command->mId == 9) {
                return fn_8039CCD0(fn_8039CCB4(command));
            }
            switch (command->mId) {
            case 7:
            case 8:
                return true;
            }
            return Config::instance_->mUnk0B8 != 0 && command->mId == 15;
        }
    }
    return false;
}

// 0x8039CF8C
bool GameEventScript::fn_8039CF8C(const gs::EventScript* page, const gs::ScriptCommand* command) {
    mUnk94 = page;
    const gs::ScriptCommand* end = GetEnd(page);
    unsigned int count = page->mCommandCount;
    for (unsigned int i = 0; i < count; i++) {
        if (command == 0 || command >= end) {
            break;
        }
        ExecResult result;
        mUnk90 = command;
        if (command->IsSkipped()) {
            result.mNext = fn_8039CCB4(command);
            result.mWait = 0;
        } else {
            switch (command->mId) {
            case 1:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 13:
            case 15:
            case 16:
            case 17:
            case 20:
            case 25:
            case 28:
            case 29:
            case 30:
            case 31:
            case 36:
            case 39:
            case 40:
            case 41:
            case 43:
            case 44:
            case 45:
            case 46:
            case 56:
            case 57:
            case 58:
            case 60:
            case 61:
            case 62:
            case 79:
            case 83:
            case 86:
            case 91:
            case 92:
            case 93:
            case 94:
            case 95:
            case 96:
            case 97:
            case 101:
            case 106:
            case 108:
            case 109:
                fn_803ACD08();
                break;
            }
            (this->*sExecFuncs[command->mId])(result, command);
        }
        if (result.mWait != 0) {
            return false;
        }
        command = result.mNext;
    }
    return true;
}

// 0x8039D178: command 0, 変数セット
void GameEventScript::fn_8039D178(ExecResult& result, const gs::ScriptCommand* command) {
    const Com000* com = static_cast<const Com000*>(command);
    fn_8039BF04(com->mType, com->mIndex, com->mOperator, com->mValueType, com->mValue);
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x8039D1E8: command 1, ウェイト
void GameEventScript::fn_8039D1E8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com001* com = static_cast<const Com001*>(command);
    mUnkB4 = 0;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (com->mType == 0 && mUnkD0 != 0) {
        player->SetControlMode(0);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 1;
}

// 0x8039D274: command 1, wait
void GameEventScript::fn_8039D274(ExecResult& result, const gs::ScriptCommand* command) {
    const Com001* com = static_cast<const Com001*>(command);
    mUnkB4++;
    result.mWait = 1;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (com->mType == 0) {
        if (mUnkB4 >= com->mTime) {
            result.mWait = 0;
            if (mUnkD0 != 0) {
                player->SetControlMode(1);
            }
        }
    } else if (com->mType == 1) {
        if (mUnkD0 != 0 && player->mPointMove.mUnk2C != 0) {
            result.mWait = 0;
        }
    } else if (com->mType == 2) {
        if (TownTask::instance_ != 0 && GameBgm::instance_ != 0 && GameBgm::instance_->GetState() == 2) {
            GameBgm::instance_->fn_8037D3E8(1, 4, 15);
        }
        if (TownTask::instance_ == 0 || TownTask::instance_->IsChildTaskAllQueried()) {
            result.mWait = 0;
            if (TownTask::instance_ != 0 && GameBgm::instance_ != 0) {
                GameBgm::instance_->fn_8037D3E8(0, 4, 30);
            }
        } else {
            fn_8046ECDC(atn::Loader::sInstance, 0);
        }
    }
    result.mNext = fn_8039CCB4(com);
}

// 0x8039D3E0: command 2, フェード
void GameEventScript::fn_8039D3E0(ExecResult& result, const gs::ScriptCommand* command) {
    const Com002* com = static_cast<const Com002*>(command);
    switch (com->mType) {
    case 0:
        GameTask::instance_->fn_80370B78(com->mColor, com->mTime, 0, -9.0f);
        break;
    case 2:
        GameTask::instance_->fn_80370B78(com->mColor, com->mTime, 0, -1.0f);
        break;
    case 1:
        fn_80370BD0(GameTask::instance_, com->mTime, 0, -9.0f);
        break;
    case 3:
        fn_80370BD0(GameTask::instance_, com->mTime, 0, -1.0f);
        break;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x8039D4C4: command 3, ワープ
void GameEventScript::fn_8039D4C4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com003* com = static_cast<const Com003*>(command);
    const gs::WarpPoint* point = mScene->FindPoint(com->mPointId);
    if (com->mType == 0) {
        Warp(PlayerManager::instance_->GetHead(), point);
        fn_8037EF30(&GameTask::instance_->mCamera, 1, 1, -1.0f);
    } else if (com->mType == 1) {
        for (NpcTask* npc = NpcManager::instance_->GetHead(); npc != 0; npc = npc->GetNext()) {
            if (com->mId2 == npc->mUnk58) {
                Warp(npc, point);
                break;
            }
        }
    } else if (com->mType == 2) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (com->mId2 == enemy->mUnk58) {
                Warp(enemy, point);
                break;
            }
        }
    } else if (com->mType == 3) {
        for (PlayerTask* player = FriendManager::instance_->GetFriendTop(); player != 0; player = player->GetNext()) {
            if (com->mId2 == player->mUnk58) {
                Warp(player, point);
                break;
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x8039D930: command 4, マップチェンジ
void GameEventScript::fn_8039D930(ExecResult& result, const gs::ScriptCommand* command) {
    const Com004* com = static_cast<const Com004*>(command);
    GameTask::instance_->fn_8036F268(com->mMapType, com->mMapId, com->mMapSubId, com->mPointId, com->mUnk18, 0, 18, 0);
    result.mNext = 0;
    result.mWait = 1;
}

// 0x8039D99C: command 4, wait
void GameEventScript::fn_8039D99C(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = 0;
    result.mWait = 1;
}

// 0x8039D9B0: command 5, ゲームオーバー
void GameEventScript::fn_8039D9B0(ExecResult& result, const gs::ScriptCommand* command) {
    fn_80370C6C(GameTask::instance_);
    PlayerManager::instance_->GetHead()->SetControlMode(0);
    result.mNext = 0;
    result.mWait = 1;
}

// 0x8039DA00: command 5, wait
void GameEventScript::fn_8039DA00(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = 0;
    result.mWait = 0;
}

// 0x8039DA10: command 6, コメント
void GameEventScript::fn_8039DA10(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x8039DA38: command 7, メッセージ
void GameEventScript::fn_8039DA38(ExecResult& result, const gs::ScriptCommand* command) {
    const Com007* com = static_cast<const Com007*>(command);
    PlayerTask* player = PlayerManager::instance_->GetHead();
    GameMessage* message = mScene->fn_803CC6B4(com->mMessageId);
    GameMessageWindow* window = GameUI::instance_->mUnk263C;
    if (message != 0) {
        if (window->IsOpen()) {
            window->ChangeMessage(message, 0);
        } else {
            window->Open(message, 0);
        }
        mUnkB4 = 0;
        if ((com->mUnk0C & 1) != 1) {
            mUnkA8 = 1;
            player->SetControlMode(5);
            result.mWait = 1;
        } else {
            result.mWait = 1;
        }
    } else {
        result.mWait = 0;
    }
    result.mNext = fn_8039CCB4(com);
}

// 0x8039DB2C: command 7, wait
void GameEventScript::fn_8039DB2C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com007* com = static_cast<const Com007*>(command);
    GameMessageWindow* window = GameUI::instance_->mUnk263C;
    if (mUnkA8 != 0) {
        result.mNext = fn_8039CCB4(com);
        result.mWait = 1;
        mUnkB4++;
        if (window->IsDecided() || (mUnkB4 >= com->mTime && com->mTime > 0)) {
            fn_803935FC(2, 1.0f);
            mUnkB4 = com->mTime;
            mUnkA8 = 0;
            CloseMessage(result.mNext);
        }
    } else {
        if (mUnkB4 >= com->mTime) {
            result.mNext = fn_8039CCB4(com);
            result.mWait = !(window->IsOpen() || window->IsClosed());
            return;
        }
        result.mNext = fn_8039CCB4(com);
        result.mWait = 1;
        mUnkB4++;
        if (mUnkB4 >= com->mTime) {
            CloseMessage(result.mNext);
        }
    }
}

// 0x8039E280: command 8, 選択肢
void GameEventScript::fn_8039E280(ExecResult& result, const gs::ScriptCommand* command) {
    const Com008* com = static_cast<const Com008*>(command);
    GameMessageWindow* window = GameUI::instance_->mUnk263C;
    GameMessage* message = mScene->fn_803CC6B4(com->mMessageId);
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (message != 0) {
        window->OpenChoice(message);
        player->SetControlMode(5);
        mUnkB4 = 0;
        mUnkA8 = 1;
        result.mWait = 1;
    } else {
        result.mWait = 0;
    }
    result.mNext = fn_8039CCB4(com);
}

// 0x8039E328: command 8, wait
void GameEventScript::fn_8039E328(ExecResult& result, const gs::ScriptCommand* command) {
    const Com008* com = static_cast<const Com008*>(command);
    GameMessageWindow* window = GameUI::instance_->mUnk263C;
    if (mUnkA8 != 0) {
        int answer = -1;
        result.mNext = fn_8039CCB4(com);
        result.mWait = 1;
        mUnkB4++;
        if (window->GetChoice()->IsAnswered()) {
            answer = window->GetChoice()->GetAnswer();
            fn_803935FC(0, 1.0f);
        }
        if (mUnkB4 >= com->mTime && com->mTime > 0) {
            answer = window->GetChoice()->mUnk80 - 1;
        }
        if (answer >= 0) {
            if (com->mJumpTypes[answer] == 0) {
                mUnkAC = fn_8039CCB4(com);
            } else if (com->mJumpTypes[answer] == 1) {
                mUnkAC = 0;
            } else {
                mUnkAC = FindLabel(mUnk94, com->mLabels[answer]);
            }
            mUnkA8 = 0;
            window->CloseChoice();
            CloseMessage(mUnkAC);
        }
    } else {
        result.mNext = mUnkAC;
        result.mWait = !(window->IsOpen() || window->IsClosed());
    }
}

// 0x8039E80C: command 9, ラベル
void GameEventScript::fn_8039E80C(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x8039E834: command 10, ラベルジャンプ
void GameEventScript::fn_8039E834(ExecResult& result, const gs::ScriptCommand* command) {
    const Com010* com = static_cast<const Com010*>(command);
    result.mNext = FindLabel(mUnk94, com->mLabel);
    result.mWait = 0;
}

// 0x8039E8A8: command 11, 条件分岐
void GameEventScript::fn_8039E8A8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com011* com = static_cast<const Com011*>(command);
    int jumpType;
    int label;
    if (fn_8039C7F0(com->mType, com->mIndex, com->mOperator, com->mValueType, com->mValue)) {
        jumpType = com->mTrueType;
        label = com->mTrueLabel;
    } else {
        jumpType = com->mFalseType;
        label = com->mFalseLabel;
    }
    if (jumpType == 0) {
        result.mNext = fn_8039CCB4(com);
    } else if (jumpType == 1) {
        result.mNext = 0;
    } else {
        result.mNext = FindLabel(mUnk94, label);
    }
    result.mWait = 0;
}

// 0x8039E9C4: command 12, スクリプト終了
void GameEventScript::fn_8039E9C4(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = 0;
    result.mWait = 0;
}

// 0x8039E9D4: command 13, 視点操作開始
void GameEventScript::fn_8039E9D4(ExecResult& result, const gs::ScriptCommand* command) {
    PlayerManager::instance_->GetHead()->mUnk12AB_04 = 1;
    PlayerManager::instance_->GetHead()->fn_80155DAC(1);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x8039EA50: command 14, 視点操作終了
void GameEventScript::fn_8039EA50(ExecResult& result, const gs::ScriptCommand* command) {
    PlayerManager::instance_->GetHead()->mUnk12AB_04 = 0;
    PlayerManager::instance_->GetHead()->fn_80155DAC(0);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x8039EACC: command 15, 分岐ゲート
void GameEventScript::fn_8039EACC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com015* com = static_cast<const Com015*>(command);
    GameUI::instance_->mUnk263C->OpenChoice(com->mMessageId);
    fn_803935FC(1, 1.0f);
    if (Config::instance_->mUnk0B8 == 0 || !GameUI::instance_->mUnk263C->IsOpen()) {
        PlayerManager::instance_->GetHead()->SetControlMode(5);
    }
    mUnkB8 = 0;
    mUnkBC = 20;
    result.mNext = fn_8039CCB4(com);
    result.mWait = 1;
}

// 0x8039EBB8: command 15, wait
void GameEventScript::fn_8039EBB8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com015* com = static_cast<const Com015*>(command);
    GameMessageWindow* window = GameUI::instance_->mUnk263C;
    bool end = false;
    if (mUnkB8 == 0) {
        mUnkBC--;
        if (mUnkBC <= 0 && window->GetChoice()->IsAnswered()) {
            if (window->GetChoice()->GetAnswer() == 0) {
                mUnkB8 = 1;
                mUnkC0 = com->mJumpType0;
                mUnkC4 = com->mLabel0;
                window->CloseChoice();
            } else {
                mUnkB8 = 1;
                mUnkC0 = com->mJumpType1;
                mUnkC4 = com->mLabel1;
                window->CloseChoice();
            }
            fn_803935FC(0, 1.0f);
        }
    } else if (window->GetChoice()->mState == GameChoiceWindow::STATE_CLOSED) {
        end = true;
    }
    if (end) {
        if (mUnkC0 == 0) {
            result.mNext = fn_8039CCB4(com);
        } else if (mUnkC0 == 1) {
            result.mNext = 0;
        } else {
            result.mNext = FindLabel(mUnk94, mUnkC4);
        }
        if (Config::instance_->mUnk0B8 != 0) {
            CloseMessage(result.mNext);
        } else {
            PlayerManager::instance_->GetHead()->SetControlMode(1);
        }
        result.mWait = 0;
        return;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 1;
}

// 0x8039F08C: command 16, ポイント移動
void GameEventScript::fn_8039F08C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com016* com = static_cast<const Com016*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0 && !chara->IsFreezeTask() && (!chara->IsUnkG() || !chara->IsUnkI())) {
        switch (com->mType) {
        case 0:
            chara->fn_8016F824(com->mPointId, 0);
            break;
        case 1:
            chara->fn_8016FDCC(com->mPointId, 0);
            break;
        case 2:
            chara->fn_8017039C(com->mPointId, 0);
            break;
        }
        if (com->mUnk18 != 0) {
            fn_803AB37C(chara);
            mPointMoves.push_back(PointMoveInfo(chara, mUnk94, FindLabel(mUnk94, com->mLabel), mUnk9C, mUnkA0));
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x8039F600: command 17, AI変更
void GameEventScript::fn_8039F600(ExecResult& result, const gs::ScriptCommand* command) {
    const Com017* com = static_cast<const Com017*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        if (chara->IsPlayer()) {
            mUnkD0 = 1;
        }
        fn_803AB37C(chara);
        chara->fn_80154654(chara->mUnkC50, com->mUnk14);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x8039F7D8: command 18, チャプター変更
void GameEventScript::fn_8039F7D8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com018* com = static_cast<const Com018*>(command);
    fn_80370094(GameTask::instance_, com->mSceneNo);
    mUnkF0 = 1;
    GameTask::instance_->SetGlobalFlag(99, 0, 0);
    GameTask::instance_->SetGlobalFlag(285, 0, 0);
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x8039F878: command 19, キャラ情報取得
void GameEventScript::fn_8039F878(ExecResult& result, const gs::ScriptCommand* command) {
    const Com019* com = static_cast<const Com019*>(command);
    fn_8039F9A4(fn_803AD05C(com->mCharaType, com->mCharaId), com);
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x8039F9A4
void GameEventScript::fn_8039F9A4(CharaTask* chara, const gs::ScriptCommand* command) {
    const Com019* com = static_cast<const Com019*>(command);
    if (chara == 0) {
        return;
    }
    int value = 0;
    switch (com->mInfo) {
    case 0:
        value = (int)chara->mStatus.mHP * 100 / chara->mStatus.mUnkE8.mUnk84;
        if (value == 0 && chara->mStatus.mHP > 0.0f) {
            value = 1;
        }
        break;
    case 1:
        value = chara->mMoveSpeed * 100.0f;
        break;
    case 2:
        value = chara->mStatus.mUnkE8.mUnk9C & 1;
        break;
    case 3:
        value = chara->mAIData.mUnkC0;
        break;
    case 4:
        value = chara->mAIData.mUnkB4;
        break;
    case 5:
        value = chara->mAIData.mUnkD8 & 1;
        break;
    case 6:
        value = chara->mUnk674 >= 0;
        break;
    case 7:
        if (chara->mAIData.mPick.mState == 0 || chara->mAIData.mPick.mState == 2) {
            value = 0;
        } else if (chara->mAIData.mPick.mState == 1) {
            value = 2;
        } else {
            value = 1;
        }
        break;
    case 8: {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (player != 0) {
            value = (chara->mPosition - player->mPosition).fn_8000D3A4();
        }
        break;
    }
    case 9:
        value = chara->IsUnkJ();
        break;
    case 10:
        value = chara->mStatus.mUnk224;
        break;
    case 11:
        value = chara->mStatus.mUnk28.mUnk78;
        break;
    case 12:
        value = chara->mStatus.mUnk1C;
        break;
    case 13:
        if (chara->mAIData.mPick.mFirstState == 0 || chara->mAIData.mPick.mFirstState == 2) {
            value = 0;
        } else if (chara->mAIData.mPick.mFirstState == 1) {
            value = 2;
        } else {
            value = 1;
        }
        break;
    case 14:
        value = chara->mUnkF14;
        break;
    case 15:
        value = chara->mParam->mUnk122;
        break;
    case 16:
        if (chara->mAIData.mPick.mState == 0) {
            value = -1;
        } else if (chara->mAIData.mPick.mState == 1) {
            value = ((chara->mAIData.mPick.mFlags >> 2) & 1) + 1;
        } else {
            value = 0;
        }
        break;
    case 17:
        value = chara->mUnk12AA_40;
        break;
    case 18:
        value = chara->mUnk12A4_10;
        break;
    }
    fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
}

// 0x8039FBFC
void GameEventScript::fn_8039FBFC(CharaTask* chara, const gs::ScriptCommand* command) {
    const Com025* com = static_cast<const Com025*>(command);
    if (chara == 0) {
        return;
    }
    int value = GetValue(com->mValueType, com->mValue);
    switch (com->mInfo) {
    case 0:
        chara->mStatus.mHP = value * chara->mStatus.mUnkE8.mUnk84 / 100.0f;
        chara->mStatus.fn_801333E4();
        if (value <= 0.0f && BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_800FDE60(0, chara, atn::Vector3(0.0f, 1.0f, 0.0f));
        }
        if (value > 99.0f && GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0 &&
            GameTask::instance_->GetCurrentMap()->mType == 2 && GameTask::instance_->GetCurrentMap()->mId == 67 &&
            GameTask::instance_->GetCurrentMap()->mSubId == 1) {
            chara->mStatus.ResetHpMp();
        }
        break;
    case 1:
        chara->mMoveSpeed = value / 100.0f;
        break;
    case 2:
        if (value != 0) {
            chara->mStatus.mUnkE8.mUnk9C |= 1;
        } else {
            chara->mStatus.mUnkE8.mUnk9C &= ~1;
        }
        break;
    case 3:
        chara->mAIData.mUnkC0 = value;
        break;
    case 4:
        chara->mAIData.mUnkB4 = value;
        break;
    case 5:
        if (value != 0) {
            chara->mAIData.mUnkD8 |= 1;
        } else {
            chara->mAIData.mUnkD8 &= ~1;
        }
        break;
    case 6:
        if (value != 0 && chara->mArms.size() != 0) {
            chara->ChangeArms(0, 0, 0);
        } else {
            chara->fn_8014EEC4(0);
        }
        break;
    case 7:
        if (chara->IsUnkG()) {
            chara->mAIData.mPick.fn_8011CD84(static_cast<BattleCharaTask*>(chara), value);
        }
        break;
    case 9:
        if (value != 0) {
            chara->mUnk54C |= 0x2000;
        } else {
            chara->mUnk54C &= ~0x2000;
        }
        break;
    case 10:
        chara->mStatus.mUnk224 = value;
        if (value < 5) {
            chara->mStatus.mUnk300 = 0;
        }
        break;
    case 11:
        chara->mStatus.mGrowth.mUnk08 += value - chara->mStatus.mUnk28.mUnk78;
        chara->mStatus.CalcNakedParam();
        chara->mStatus.CalcBaseParam();
        chara->mStatus.ResetHpMp();
        break;
    case 12:
        chara->mStatus.fn_80133B30(value);
        chara->mStatus.ResetHpMp();
        break;
    case 13:
        if (chara->IsUnkG()) {
            if (value == 1) {
                chara->mAIData.mPick.mFirstState = 3;
                if (!chara->IsFreezeTask()) {
                    atn::SE::Play(sSeNames[6], 1.0f, 0, -1);
                }
            } else if (value == 2) {
                chara->mAIData.mPick.mFirstState = 1;
                if (!chara->IsFreezeTask()) {
                    atn::SE::Play(sSeNames[7], 1.0f, 0, -1);
                }
            } else {
                chara->mAIData.mPick.mFirstState = 0;
            }
        }
        break;
    case 14:
        chara->mUnkF18 = chara->mUnkF14;
        chara->mUnkF14 = value;
        break;
    case 17:
        chara->mUnk12AA_40 = value != 0;
        break;
    }
}

// 0x803A0040: command 20, バトル設定
void GameEventScript::fn_803A0040(ExecResult& result, const gs::ScriptCommand* command) {
    const Com020* com = static_cast<const Com020*>(command);
    PlayerTask* player = PlayerManager::instance_->GetHead();
    SetArmsVisible(player, com->mEnable);
    {
        int enable = com->mEnable;
        float length = com->mLength;
        length *= length;
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if ((enemy->mPosition - player->mPosition).GetSquareLength() < length) {
                SetArmsVisible(enemy, enable);
            }
        }
    }
    {
        int enable = com->mEnable;
        float length = com->mLength;
        for (PlayerTask* task = FriendManager::instance_->GetFriendTop(); task != 0; task = task->GetNext()) {
            if ((task->mPosition - player->mPosition).GetSquareLength() < length * length) {
                SetArmsVisible(task, enable);
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A02C8: command 21, ギミック制御
void GameEventScript::fn_803A02C8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com021* com = static_cast<const Com021*>(command);
    GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, com->mGimmickId, com->mNo);
    if (gimmick != 0) {
        if ((com->mUnk14 & 1) != 1) {
            gmk::ScriptParam param(com->mState);
            gimmick->ScriptTrigger(&param);
        } else {
            gimmick->Slot26(com->mState);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A03A0: command 22, バトルエリア設定
void GameEventScript::fn_803A03A0(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A03C8: command 23, ギミック情報取得
void GameEventScript::fn_803A03C8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com023* com = static_cast<const Com023*>(command);
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (com->mGimmickId == gimmick->mId && com->mNo == gimmick->mNo) {
            int value = 0;
            switch (com->mInfo) {
            case 0:
                value = gimmick->mState;
                break;
            case 1:
            case 2:
            case 3:
                value = gimmick->Slot23(com->mInfo);
                break;
            }
            fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
            break;
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A04C0: command 24, ポイント再配置
void GameEventScript::fn_803A04C0(ExecResult& result, const gs::ScriptCommand* command) {
    mScene->fn_803CAABC();
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0520: command 25, キャラ情報設定
void GameEventScript::fn_803A0520(ExecResult& result, const gs::ScriptCommand* command) {
    const Com025* com = static_cast<const Com025*>(command);
    fn_8039FBFC(fn_803AD05C(com->mCharaType, com->mCharaId), com);
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A064C: command 26, ギミック狙う
void GameEventScript::fn_803A064C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com026* com = static_cast<const Com026*>(command);
    CharaTask* chara = 0;
    if (com->mCharaType != 3 || com->mCharaId > 0) {
        chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    } else if (PlayerManager::instance_ != 0) {
        CharaTask* chara4 = 0;
        CharaTask* chara6 = 0;
        CharaTask* chara9 = 0;
        CharaTask* other = 0;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (!player->IsPlayer() && !player->IsFreezeTask() && !player->IsUnkJ()) {
                switch (db::GetPlayerTypeFromCharaId(player->mCharaId)) {
                case 4:
                    chara4 = player;
                    break;
                case 6:
                    chara6 = player;
                    break;
                case 1:
                case 9:
                case 10:
                    chara9 = player;
                    break;
                default:
                    if (player->mParam->mUnk122 == 2) {
                        other = player;
                    }
                    break;
                }
            }
        }
        if (chara4 != 0) {
            chara = chara4;
        } else if (chara6 != 0) {
            chara = chara6;
        } else if (chara9 != 0) {
            chara = chara9;
        } else {
            chara = other;
        }
    }
    if (chara != 0) {
        fn_80017EB0(lbl_8087EE68, chara, com->mGimmickId, com->mNo);
    } else if (atn::ErrorMessage::instance_ != 0) {
        char text[0x100];
        sprintf(text, "ScriptError: ExecComAimGimmick chara not found [gm%03d_%03d_%04d]\0", com->mGimmickId / 1000,
                com->mGimmickId % 1000, com->mNo);
        atn::ErrorMessage::instance_->AddError(text);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A08D4: command 27, キャラクター狙う
void GameEventScript::fn_803A08D4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com027* com = static_cast<const Com027*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    CharaTask* target = fn_803AD05C(com->mTargetType, com->mTargetId);
    fn_80017E90(lbl_8087EE68, chara, target);
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A0AB8: command 28, チーム移動
void GameEventScript::fn_803A0AB8(ExecResult& result, const gs::ScriptCommand* command) {
    fn_805B38B8(TeamAIManager::instance_, command);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0B1C: command 29, チーム隠れる
void GameEventScript::fn_803A0B1C(ExecResult& result, const gs::ScriptCommand* command) {
    fn_805B3A6C(TeamAIManager::instance_, command);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0B80: command 30, チーム合流
void GameEventScript::fn_803A0B80(ExecResult& result, const gs::ScriptCommand* command) {
    fn_805B3CE0(TeamAIManager::instance_, command);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0BE4: command 31, チーム行動初期化
void GameEventScript::fn_803A0BE4(ExecResult& result, const gs::ScriptCommand* command) {
    fn_805B3E68(TeamAIManager::instance_, command);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0C48: command 32, チーム完了処理
void GameEventScript::fn_803A0C48(ExecResult& result, const gs::ScriptCommand* command) {
    fn_805B3C20(TeamAIManager::instance_, command);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0CAC: command 33, チームギミック狙う
void GameEventScript::fn_803A0CAC(ExecResult& result, const gs::ScriptCommand* command) {
    fn_805B3F24(TeamAIManager::instance_, command);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0D10: command 34, チームキャラ狙う
void GameEventScript::fn_803A0D10(ExecResult& result, const gs::ScriptCommand* command) {
    fn_805B3FD4(TeamAIManager::instance_, command);
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A0D74: command 35, チーム情報取得
void GameEventScript::fn_803A0D74(ExecResult& result, const gs::ScriptCommand* command) {
    const Com035* com = static_cast<const Com035*>(command);
    if (com->mTeamId == 0) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (player != 0) {
            switch (com->mInfo) {
            case 4:
                fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, player->mAIData.mUnkC0);
                break;
            case 5:
                fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, player->mAIData.mUnkB4);
                break;
            }
        }
    } else {
        TeamAIManager::Team* team = fn_805B4D94(TeamAIManager::instance_, com->mUnk08, com->mTeamId);
        if (team != 0) {
            int value;
            switch (com->mInfo) {
            case 0:
                value = fn_805AE458(team);
                if (value == 0 && fn_805AE458(team) > 0.0f) {
                    value = 1;
                }
                break;
            case 1:
                value = fn_805AE5EC(team);
                break;
            case 2:
                value = fn_805AE750(team);
                break;
            case 3:
                value = team->mUnk23F;
                break;
            case 4:
                value = team->mUnk240;
                break;
            case 5:
                value = team->mUnk241;
                break;
            case 6:
                value = team->mUnk242;
                break;
            default:
                return;
            }
            fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A0F4C: command 36, チーム情報設定
void GameEventScript::fn_803A0F4C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com036* com = static_cast<const Com036*>(command);
    if (com->mTeamId == 0) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (player != 0) {
            switch (com->mInfo) {
            case 4:
                player->mAIData.mUnkC0 = GetValue(com->mValueType, com->mValue);
                break;
            case 5:
                player->mAIData.mUnkB4 = GetValue(com->mValueType, com->mValue);
                break;
            }
        }
    } else {
        TeamAIManager::Team* team = fn_805B4D94(TeamAIManager::instance_, com->mUnk08, com->mTeamId);
        if (team != 0) {
            int value = GetValue(com->mValueType, com->mValue);
            switch (com->mInfo) {
            case 0:
                fn_805AE868(team, value);
                break;
            case 3:
                fn_805AE9BC(team, value);
                break;
            case 4:
                fn_805AE9D4(team, value);
                break;
            case 5:
                fn_805AEA0C(team, value);
                break;
            case 6:
                fn_805AEA44(team, value);
                break;
            default:
                return;
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A11D8
bool fn_803A11D8(int id, int arg1, int pointId, const EventInfo* info) {
    bool started = false;
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
    if (fn_8047F420(Event::Manager::s_Instance, id)) {
        if (Event::Manager::s_Instance->mSequence != 0) {
            fn_8047EFD8(Event::Manager::s_Instance, Event::Manager::s_Instance->mSequence->mUnk190, 0);
        }
        if (ChaseManager::sInstance != 0) {
            ChaseManager::sInstance->SetState3();
        }
        fn_80371334(GameTask::instance_);
        if (id == 3781) {
            atn::RenderConfig::instance_->mUnk144 = 0;
        }
        if (id == 5406) {
            atn::RenderManager::instance_->mLayers[4]->SetEnabled(0);
        }
        if (id == 9201) {
            EnemyTask* enemy = EnemyManager::instance_->FindByField58(400004);
            if (enemy != 0) {
                PlayerTask* player = PlayerManager::instance_->GetHead();
                atn::Vector3 direction = enemy->mPosition - player->mPosition;
                if (direction.GetSquareLength() > 0.01f) {
                    atn::DirectionToRotation(direction);
                    float side = rand() % 2 == 0 ? 1.0f : -1.0f;
                    direction.y = atn::NormalizeAngle((float)M_PI / 5.0f * side + direction.y);
                    PlayerManager::instance_->GetHead()->SetRotation(direction);
                }
            }
        }
        started = true;
    }
    atn::Vector3 position = lbl_807C7030;
    float rotationY = 0.0f;
    const gs::WarpPoint* point = scene != 0 ? scene->FindPoint(pointId) : 0;
    if (point != 0) {
        position = point->mPosition;
        rotationY = point->mRotationY;
    }
    if (started && GameVoice::instance_ != 0) {
        fn_803EBAC8(GameVoice::instance_, 15, 1);
        if ((fn_8047F420(Event::Manager::s_Instance, id) || fn_8047F498(Event::Manager::s_Instance, id)) &&
            !fn_8047F510(Event::Manager::s_Instance, id)) {
            GameVoice::instance_->mUnk10C = 2;
        } else {
            GameVoice::instance_->mUnk10C = 1;
        }
    }
    fn_8047EA34(Event::Manager::s_Instance, id, position, arg1, rotationY);
    Event::Manager::s_Instance->mAutoLightFix = info->mAutoLightFix;
    if (info->mStartType == 2) {
        Event::Camera* camera = &Event::Manager::s_Instance->mCameras[Event::Manager::s_Instance->mActiveCamera];
        camera->mUnk444 = GameTask::instance_->mCamera.mCamera;
        camera->mUnk63C = 30.0f;
        camera->mUnk638 = 0.0f;
    }
    if (GameTask::instance_->mFadeState == 1) {
        int color = 3;
        if (id == 507) {
            color = 15;
        }
        fn_80370BD0(GameTask::instance_, 20, color, -9.0f);
    }
    return started;
}

// 0x803A19B4
bool fn_803A19B4(int id, int arg1, int arg2) {
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (arg1 != 0 && player != 0) {
        player->mUnk54C &= ~0x10;
    }
    player->fn_80164DCC(0);
    fn_8047EFD8(Event::Manager::s_Instance, id, arg2);
    if (fn_8047F420(Event::Manager::s_Instance, id)) {
        fn_80371674(GameTask::instance_);
        if (GameVoice::instance_ != 0) {
            fn_803EBAC8(GameVoice::instance_, 15, 0);
            if (GameTask::instance_->GetCurrentMap() != 0 && GameTask::instance_->GetCurrentMap()->mType == 1) {
                GameVoice::instance_->mUnk10C = 2;
            } else {
                GameVoice::instance_->mUnk10C = 1;
            }
        }
        if (id == 3781) {
            atn::RenderConfig::instance_->mUnk144 = 1;
        }
        if (id == 5406) {
            atn::RenderManager::instance_->mLayers[4]->SetEnabled(1);
        }
        if (id == 1316) {
            for (PlayerTask* task = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0; task != 0;
                 task = task->GetNext()) {
                task->fn_8016F634();
            }
        }
    }
    if (ChaseManager::sInstance != 0) {
        ChaseManager::sInstance->Restart();
    }
    return true;
}

// 0x803A1B20: command 37, イベント起動/停止
void GameEventScript::fn_803A1B20(ExecResult& result, const gs::ScriptCommand* command) {
    const Com037* com = static_cast<const Com037*>(command);
    bool wait = false;
    mUnkB4 = 0;
    const EventInfo* info = fn_8020F71C(fn_8020F130(), com->mEventId);
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (info != 0 && (info->mStartType == 1 || info->mStartType == 3)) {
        if ((com->mFlags & 2) != 2 && (com->mFlags & 0x40000000) != 0x40000000 &&
            fn_8047F420(Event::Manager::s_Instance, com->mEventId)) {
            mUnkB4 = -1;
            GameTask::instance_->mUnk563C = 18;
            fn_80373118(GameTask::instance_);
            wait = true;
            if ((info->mFlags & 0x10) == 0x10 && player != 0) {
                mUnkC4 = player->fn_8017C9A0();
                player->mUnk54C |= 0x10;
            }
        }
    }
    if (mUnkB4 != -1) {
        if ((com->mFlags & 2) == 2) {
            fn_8047E964(Event::Manager::s_Instance, com->mEventId, 1);
        } else if ((com->mFlags & 0x40000000) != 0x40000000) {
            if (info != 0) {
                wait = fn_803A11D8(com->mEventId, com->mUnk18, com->mPointId, info);
                if ((info->mFlags & 0x10) == 0x10 && player != 0) {
                    mUnkC4 = player->fn_8017C9A0();
                    player->mUnk54C |= 0x10;
                }
                mUnkC0 = 0;
                Event::Sequence* sequence = Event::Manager::s_Instance->mSequence;
                if (wait && sequence != 0 && sequence->mUnk98Bit23 == 1 && player != 0) {
                    player->mUnk54C |= 0x10;
                    mUnkC0 = 1;
                }
            } else {
                char text[0x100];
                sprintf(text, "Event not found! ev%04d\0", com->mEventId);
                if (atn::ErrorMessage::instance_ != 0) {
                    atn::ErrorMessage::instance_->AddError(text);
                }
            }
        } else {
            int id = com->mEventId;
            if (id <= 0 && Event::Manager::s_Instance->mSequence != 0) {
                id = Event::Manager::s_Instance->mSequence->mUnk190;
            }
            fn_8047EFD8(Event::Manager::s_Instance, id, 0);
        }
        if (wait) {
            Event::Sequence* sequence = Event::Manager::s_Instance->mSequence;
            if (sequence != 0 && sequence->mUnk194 != 10) {
                fn_80373118(GameTask::instance_);
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A1DB0: command 37, wait
void GameEventScript::fn_803A1DB0(ExecResult& result, const gs::ScriptCommand* command) {
    const Com037* com = static_cast<const Com037*>(command);
    const EventInfo* info = fn_8020F71C(fn_8020F130(), com->mEventId);
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    result.mNext = fn_8039CCB4(com);
    result.mWait = 1;
    if (mUnkB4 == -1) {
        fn_803A11D8(com->mEventId, com->mUnk18, com->mPointId, info);
        if (info->mStartType == 1) {
            fn_8037529C(GameTask::instance_, -1, 0xFFFFFF, 0, 0, 15);
        }
        mUnkC0 = 0;
        Event::Sequence* sequence = Event::Manager::s_Instance->mSequence;
        if (sequence != 0 && sequence->mUnk98Bit23 == 1 && player != 0) {
            player->mUnk54C |= 0x10;
            mUnkC0 = 1;
        }
        fn_80373118(GameTask::instance_);
        mUnkB4++;
        return;
    }
    mUnkB4++;
    if (info != 0 && mUnkB4 > 15 && info->mStartType != 3) {
        bool ready = Event::Manager::s_Instance->mUnk1AA0 == 0;
        if (Event::Manager::s_Instance->mUnk1AA0 == 2 &&
            (com->mEventId == 9007 || com->mEventId == 4803 || com->mEventId == 1508)) {
            ready = true;
        }
        if (ready) {
            GameTask::instance_->mUnk563C = 18;
        }
    }
    if (fn_8047F364(Event::Manager::s_Instance, com->mEventId)) {
        const EventInfo* endInfo = fn_8020F71C(fn_8020F130(), com->mEventId);
        if (endInfo != 0) {
            switch (endInfo->mEndType) {
            case 1:
                fn_8037EF30(&GameTask::instance_->mCamera, 1, 1, -1.0f);
                fn_8037529C(GameTask::instance_, -1, 0xFFFFFF, 0, 0, 30);
                break;
            case 2:
                fn_8037529C(GameTask::instance_, -1, 0xFFFFFF, 5, 0, 10);
                GameTask::instance_->mCamera.fn_80392D2C(Event::Manager::s_Instance->mCameras[Event::Manager::s_Instance->mActiveCamera],
                                                              0.05f);
                fn_8037EF30(&GameTask::instance_->mCamera, 1, 1, -1.0f);
                break;
            default:
                fn_8037EF30(&GameTask::instance_->mCamera, 1, 1, -1.0f);
                break;
            }
            if ((endInfo->mFlags & 0x10) == 0x10 && player != 0) {
                if (mUnkC4 != 0) {
                    player->mUnk54C |= 0x10;
                } else {
                    player->mUnk54C &= ~0x10;
                }
            }
        }
        fn_803A19B4(com->mEventId, mUnkC0 == 1, Config::instance_->mProcessSuccessiveEvent);
        if (Config::instance_->mProcessSuccessiveEvent != 0) {
            mUnkE8 = com->mEventId;
        }
        mUnkE0 = 36;
        result.mWait = 0;
    } else if (Event::Manager::s_Instance->mSequence != 0) {
        if (Event::Manager::s_Instance->mSequence->mUnk194 != 10) {
            fn_80373118(GameTask::instance_);
        } else if (com->mEventId == 804 || com->mEventId == 1248) {
            for (PlayerTask* task = PlayerManager::instance_->GetHead(); task != 0; task = task->GetNext()) {
                if (task->fn_8016E484() && (task->mStatus.mUnk0C & 0x20) == 0x20) {
                    task->mStatus.ResetHpMp();
                    task->mActionMode = 0;
                }
            }
        }
    }
}

// 0x803A2154: command 38, BGM変更
void GameEventScript::fn_803A2154(ExecResult& result, const gs::ScriptCommand* command) {
    const Com038* com = static_cast<const Com038*>(command);
    if (GameBgm::instance_ != 0 && (com->mNumber > 0 || GameBgm::instance_->GetNumber() != 103)) {
        if (!GameTask::instance_->fn_803761FC()) {
            GameBgm::instance_->ChangeBgm(com->mNumber, com->mVolume, com->mFrame, 1, 0);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A2210: command 39, モーション設定
void GameEventScript::fn_803A2210(ExecResult& result, const gs::ScriptCommand* command) {
    const Com039* com = static_cast<const Com039*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    int wait = 0;
    if (chara != 0) {
        char name[0x20];
        memcpy(name, com->mMotionName, sizeof(name));
        chara->fn_80161570(db::GetMotionIdFromMotionName(name), 0, 0, -1.0f, -1.0f);
        if ((com->mFlags & 1) == 1) {
            wait = 1;
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A2378: command 39, wait
void GameEventScript::fn_803A2378(ExecResult& result, const gs::ScriptCommand* command) {
    const Com039* com = static_cast<const Com039*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    int wait = 0;
    if (chara != 0 && chara->mCtrlMode == 6 && chara->mUnk560 == 0x27) {
        wait = 1;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A24A4: command 40, ゲームクリア
void GameEventScript::fn_803A24A4(ExecResult& result, const gs::ScriptCommand* command) {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk5694 != 0) {
        if (GameUI::instance_ != 0) {
            fn_803E58E4(GameUI::instance_);
            PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
            if (player != 0) {
                mUnkC0 = player->fn_8017C9A0();
                player->mUnk54C |= 0x10;
            }
        }
        result.mNext = fn_8039CCB4(command);
        result.mWait = 1;
        return;
    }
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
    if (GameTask::instance_->GetCurrentMap() != 0 && GameTask::instance_->GetCurrentMap()->mType == 2 &&
        GameTask::instance_->GetCurrentMap()->mId == 54 && GameTask::instance_->GetCurrentMap()->mSubId == 1) {
        SequenceRegister::instance_->SetNext("Title");
        GameTask::instance_->DeleteTask();
    }
}

// 0x803A2600: command 40, wait
void GameEventScript::fn_803A2600(ExecResult& result, const gs::ScriptCommand* command) {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk5694 != 0) {
        int wait;
        if (GameUI::instance_ != 0 && fn_803E5940(GameUI::instance_)) {
            wait = 1;
        } else {
            wait = 0;
            PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
            if (player != 0) {
                if (mUnkC0 != 0) {
                    player->mUnk54C |= 0x10;
                } else {
                    player->mUnk54C &= ~0x10;
                }
            }
        }
        result.mNext = fn_8039CCB4(command);
        result.mWait = wait;
        return;
    }
    result.mNext = 0;
    result.mWait = 0;
}

// 0x803A26F4: command 41, キャラコントロール
void GameEventScript::fn_803A26F4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com041* com = static_cast<const Com041*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    int wait = 0;
    if (chara != 0) {
        mUnkBC = 0;
        wait = 1;
        int noWait = com->mFlags & 1;
        int warp = (com->mFlags >> 1) & 1;
        int push = (com->mFlags >> 2) & 1;
        if (warp && chara->GetCharaId() == 600802 && chara->GetCtrlMode() == 6) {
            chara->fn_8016EB48(0, 0, 0);
        }
        switch (com->mType) {
        case 0:
            if (!warp) {
                float rotationY = com->mRotationY + chara->GetDirection().y;
                chara->fn_80170F20(chara->GetPosition(), 0, rotationY, -1.0f);
            } else {
                chara->SetRotation(chara->GetDirection() + atn::Vector3(0.0f, com->mRotationY, 0.0f));
            }
            break;
        case 1:
            if (!warp) {
                chara->fn_80170F20(chara->GetPosition(), 0, com->mRotationY, -1.0f);
            } else {
                atn::Vector3 rotation(chara->GetDirection());
                rotation.y = com->mRotationY;
                chara->SetRotation(rotation);
            }
            break;
        case 2: {
            CharaTask* target = fn_803AD05C(com->mTargetType, com->mTargetId);
            float distance = com->mDistance > 5.0f + (chara->GetUnk5B0() + target->GetUnk5B0())
                                 ? com->mDistance
                                 : 5.0f + (chara->GetUnk5B0() + target->GetUnk5B0());
            if (!warp) {
                chara->fn_80170A20(target, distance, 0);
            } else {
                atn::Vector3 direction = chara->GetPosition() - target->GetPosition();
                if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                    direction.fn_800F7FF0();
                }
                direction *= distance;
                chara->SetPosition(target->GetPosition() + direction);
            }
            break;
        }
        case 3: {
            CharaTask* target = fn_803AD05C(com->mTargetType, com->mTargetId);
            if (target != 0) {
                atn::Vector3 direction = target->GetPosition() - chara->GetPosition();
                if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                    direction.fn_800F7FF0();
                }
                if (!warp) {
                    chara->fn_80170F20(chara->GetPosition(), 0, atn::fn_80011034(direction).y, -1.0f);
                } else {
                    atn::Vector3 rotation(chara->GetDirection());
                    rotation.y = atn::fn_80011034(direction).y;
                    chara->SetRotation(rotation);
                }
            }
            break;
        }
        case 4: {
            GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
            if (scene != 0) {
                atn::Vector3 position;
                atn::Vector3 rotation;
                if (scene->fn_803CCA84(chara, &position, &rotation)) {
                    if (!warp) {
                        chara->fn_80170F20(position, 0, rotation.y, -1.0f);
                    } else {
                        chara->SetPosition(position);
                        chara->SetRotation(rotation);
                    }
                }
            }
            break;
        }
        case 5: {
            float distance =
                com->mDistance > 5.0f + chara->GetUnk5B0() ? com->mDistance : 5.0f + chara->GetUnk5B0();
            if (!warp) {
                chara->fn_8017039C(com->mPointId, 0);
            } else {
                GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
                const gs::WarpPoint* point = scene != 0 ? scene->FindPoint(com->mPointId) : 0;
                if (point != 0) {
                    chara->SetPosition(point->mPosition);
                    chara->SetRotation(atn::Vector3(0.0f, point->mRotationY, 0.0f));
                }
            }
            break;
        }
        case 6: {
            GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
            const gs::WarpPoint* point = scene != 0 ? scene->FindPoint(com->mPointId) : 0;
            if (point != 0) {
                atn::Vector3 direction = point->mPosition - chara->GetPosition();
                if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                    direction.fn_800F7FF0();
                }
                if (!warp) {
                    chara->fn_80170F20(chara->GetPosition(), 0, atn::fn_80011034(direction).y, -1.0f);
                } else {
                    atn::Vector3 rotation(chara->GetDirection());
                    rotation.y = atn::fn_80011034(direction).y;
                    chara->SetRotation(rotation);
                }
            }
            break;
        }
        case 7: {
            GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
            const gs::AttentionPoint* point = scene != 0 ? scene->fn_803A2DD8(com->mPointId) : 0;
            if (point != 0) {
                atn::Vector3 direction = point->mPosition - chara->GetPosition();
                if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                    direction.fn_800F7FF0();
                }
                if (!warp) {
                    chara->fn_80170F20(chara->GetPosition(), 0, atn::fn_80011034(direction).y, -1.0f);
                } else {
                    atn::Vector3 rotation(chara->GetDirection());
                    rotation.y = atn::fn_80011034(direction).y;
                    chara->SetRotation(rotation);
                }
            }
            break;
        }
        }
        if (noWait || warp) {
            wait = 0;
        }
        if (wait != 0 && push) {
            mUnkB8 = chara->fn_8013C404(0x200);
            chara->fn_803396EC(0x200);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A2E20: command 41, wait
void GameEventScript::fn_803A2E20(ExecResult& result, const gs::ScriptCommand* command) {
    const Com041* com = static_cast<const Com041*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    int wait = 0;
    if (chara != 0) {
        wait = 1;
        switch (com->mType) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (chara->mUnk570 > 0.1f && (chara->mUnk13B8[1] - chara->mUnk13B8[0]).GetSquareLength() < 1.0f) {
                mUnkBC++;
                if (mUnkBC > 45 && !chara->fn_8013C404(0x200)) {
                    mUnkB8 = chara->fn_8013C404(0x200);
                    chara->mUnk54C |= 0x200;
                }
                if (mUnkBC > 90) {
                    switch (com->mType) {
                    case 2: {
                        CharaTask* target = fn_803AD05C(com->mTargetType, com->mTargetId);
                        float distance = com->mDistance > 5.0f + (chara->GetUnk5B0() + target->GetUnk5B0())
                                             ? com->mDistance
                                             : 5.0f + (chara->GetUnk5B0() + target->GetUnk5B0());
                        atn::Vector3 direction = chara->GetPosition() - target->GetPosition();
                        if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                            direction.fn_800F7FF0();
                        }
                        direction *= distance;
                        chara->SetPosition(target->GetPosition() + direction);
                        chara->fn_80171DB0();
                        break;
                    }
                    case 4: {
                        GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
                        if (scene != 0) {
                            atn::Vector3 position;
                            atn::Vector3 rotation;
                            if (scene->fn_803CCA84(chara, &position, &rotation)) {
                                chara->SetPosition(position);
                                chara->SetRotation(rotation);
                            }
                        }
                        chara->fn_80171DB0();
                        break;
                    }
                    case 5: {
                        GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
                        const gs::WarpPoint* point = scene != 0 ? scene->FindPoint(com->mPointId) : 0;
                        if (point != 0) {
                            chara->SetPosition(point->mPosition);
                            chara->SetRotation(atn::Vector3(0.0f, point->mRotationY, 0.0f));
                        }
                        chara->fn_80171DB0();
                        break;
                    }
                    }
                }
            } else {
                mUnkBC = 0;
            }
            if (chara->mPointMove.mUnk2C != 0) {
                wait = 0;
                if (mUnkB8 == 0) {
                    chara->mUnk54C &= ~0x200;
                }
            }
            break;
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A330C: command 42, モーションセット設定
void GameEventScript::fn_803A330C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com042* com = static_cast<const Com042*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        if (com->mMotion == 0) {
            chara->fn_8014C468();
        } else {
            chara->fn_8014C0B4(0, com->mMotion + 213);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A3444: command 43, 地面揺れる
void GameEventScript::fn_803A3444(ExecResult& result, const gs::ScriptCommand* command) {
    const Com043* com = static_cast<const Com043*>(command);
    GameTask::instance_->SetShake(90, 1.0f, 1.0f);
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (player->IsUnkD()) {
            player->fn_8016CDB8(90, com->mUnk08);
        }
    }
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (enemy->IsUnkD()) {
            enemy->fn_8016CDB8(90, com->mUnk08);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 1;
}

// 0x803A362C: command 43, wait
void GameEventScript::fn_803A362C(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A3654: command 44, バトル状態
void GameEventScript::fn_803A3654(ExecResult& result, const gs::ScriptCommand* command) {
    const Com044* com = static_cast<const Com044*>(command);
    int wait = 0;
    if (GameTask::instance_ != 0) {
        fn_80374964(GameTask::instance_, com->mUnk08);
        if (com->mUnk08 == 3) {
            wait = 1;
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A36D8: command 44, wait
void GameEventScript::fn_803A36D8(ExecResult& result, const gs::ScriptCommand* command) {
    int wait = 0;
    if (GameTask::instance_ != 0 && (GameTask::instance_->mUnk54E4 == 9 || GameTask::instance_->mUnk54E4 == 10 ||
                                     GameTask::instance_->mUnk54E4 == 13)) {
        wait = 1;
    }
    result.mNext = fn_8039CCB4(command);
    result.mWait = wait;
}

// 0x803A372C: command 45, 地形インタラクション
void GameEventScript::fn_803A372C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com045* com = static_cast<const Com045*>(command);
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (player != 0) {
        if ((com->mFlags & 1) != 1) {
            switch (com->mType) {
            case 5:
                player->fn_8016939C(com->mId, com->mFlags, com->mUnk14);
                break;
            case 10: {
                const gs::InteractionPoint* place = mScene->FindInteractionPoint(com->mId);
                if ((com->mFlags & 0x20) != 0x20) {
                    const gs::InteractionPoint* other = mScene->FindConnectSecond(place);
                    player->fn_80162A08(place->mPosition, other->mPosition);
                } else {
                    const gs::InteractionPoint* other = mScene->FindConnectFirst(place);
                    player->fn_80162A08(place->mPosition, other->mPosition);
                }
                break;
            }
            case 13: {
                const gs::InteractionPoint* place = mScene->FindInteractionPoint(com->mId);
                if (place != 0) {
                    const gs::InteractionPointConnect* pair = mScene->fn_803C18DC(13, place->mId);
                    if (pair != 0) {
                        const gs::InteractionPoint* other = &mScene->mUnkC4[pair->mTo];
                        player->fn_80163B88(player->mPosition, player->mPosition + (other->mPosition - place->mPosition));
                    }
                }
                break;
            }
            }
        } else if (com->mType == 5) {
            player->fn_801696E0();
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A39F8: command 46, バードビュー
void GameEventScript::fn_803A39F8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com046* com = static_cast<const Com046*>(command);
    int wait = 0;
    if (GameTask::instance_ != 0) {
        if (com->mType == 0) {
            if (GameTask::instance_->mCamera.mMode == 6) {
                fn_803748E0(GameTask::instance_, 1);
            }
            fn_80374710(GameTask::instance_, com->mUnk0C);
        } else if (GameTask::instance_->mCamera.mMode == 6) {
            if (com->mType == 2) {
                fn_805AA4E8(lbl_8087F9F8);
            }
            wait = 1;
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A3AB4: command 46, wait
void GameEventScript::fn_803A3AB4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com046* com = static_cast<const Com046*>(command);
    int wait = 0;
    if (GameTask::instance_ != 0) {
        if (com->mType == 2) {
            if (lbl_8087F9F8->mUnkA70 == 0) {
                fn_805AA738(lbl_8087F9F8);
                fn_803748E0(GameTask::instance_, 1);
                wait = 0;
            } else {
                wait = 1;
            }
        } else {
            if (GameUI::instance_ != 0) {
                GameUI::instance_->mUnk764 = GameUI::Unk764(6, com->mType == 3 ? 13 : 12);
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                atn::SE::Play(sSeNames[8], 1.0f, 0, -1);
                fn_803748E0(GameTask::instance_, 1);
                wait = 0;
            } else {
                wait = 1;
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A3BF4: command 47, カメラ変更
void GameEventScript::fn_803A3BF4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com047* com = static_cast<const Com047*>(command);
    MapTask* map = GameTask::instance_ != 0 ? GameTask::instance_->GetCurrentMap() : 0;
    if (map != 0) {
        map->fn_804A04AC(com->mLevel, com->mFade != 0 ? 10 : 0, -1, 0);
        map->mUnk0E8 = com->mLevel;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A3CA8: command 48, チェックポイント
void GameEventScript::fn_803A3CA8(ExecResult& result, const gs::ScriptCommand* command) {
    if (GameTask::instance_ != 0 && SetConfig::instance_->mUnk10 != 0) {
        fn_80376730(GameTask::instance_);
    }
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A3D20: command 49, キャラ行動取得
void GameEventScript::fn_803A3D20(ExecResult& result, const gs::ScriptCommand* command) {
    const Com049* com = static_cast<const Com049*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        int value = 0;
        int mode = chara->mCtrlMode;
        int subMode = chara->mUnk560;
        switch (com->mInfo) {
        case 0:
            value = chara->mUnk12A4_80;
            break;
        case 1:
            value = chara->mUnk12A4_80 && chara->mUnkC48 != 0;
            break;
        case 2:
            value = mode == 6 && subMode == 0x17;
            break;
        case 3:
            value = mode == 6 && subMode == 0x3B;
            break;
        case 4: {
            bool attack = mode == 6 && subMode >= 4 && subMode < 0xC;
            if (attack) {
                value = 1;
            }
            break;
        }
        case 5:
            value = mode == 6 && subMode == 0x16;
            break;
        case 6:
            if (mode == 6 && (subMode == 0x1D || subMode == 0x1E)) {
                value = 1;
            }
            break;
        case 7:
            value = chara->mUnk12A7_40;
            break;
        case 8:
            value = mode == 6 && subMode == 0x62;
            break;
        case 9:
            value = mode == 6 && subMode == 0x44;
            break;
        case 10:
            if (chara->fn_8016D3F8()) {
                value = 1;
            }
            break;
        case 11:
            value = mode == 6 && subMode == 0x2A;
            break;
        case 12:
            value = mode == 6 && subMode == 0x3D;
            break;
        }
        fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A3FFC: command 50, アイテム制御
void GameEventScript::fn_803A3FFC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com050* com = static_cast<const Com050*>(command);
    int id = com->mItemId;
    if (db::GetItem(id) == 0) {
        id = 1;
    }
    Inventory::instance_->mUnkDB0C = 0;
    if ((com->mFlags & 1) == 1) {
        Inventory::instance_->fn_8044441C(id, GetValue(com->mValueType, com->mValue));
    } else {
        int success = 1;
        Inventory::instance_->fn_804439FC(id, GetValue(com->mValueType, com->mValue), 0, 1, &success, 1, 1);
        if (db::IsWeaponItemId(com->mItemId) && success == 0) {
            BattleTask::instance_->fn_801092C8(2, 0, com->mItemId, GetValue(com->mValueType, com->mValue));
            fn_803E5E64(GameUI::instance_, id, GetValue(com->mValueType, com->mValue), 0);
        } else {
            BattleTask::instance_->fn_801092C8(1, 0, id, GetValue(com->mValueType, com->mValue));
            fn_803E5E64(GameUI::instance_, id, GetValue(com->mValueType, com->mValue), 1);
        }
        atn::SE::Play(sSeNames[4], 1.0f, 0, -1);
    }
    Inventory::instance_->mUnkDB0C = 1;
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A4400: command 51, 仲間の作戦
void GameEventScript::fn_803A4400(ExecResult& result, const gs::ScriptCommand* command) {
    const Com051* com = static_cast<const Com051*>(command);
    if (GameTask::instance_ != 0) {
        fn_80375194(GameTask::instance_, com->mUnk1C, com->mUnk14, com->mUnk18);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A4474: command 52, アイテム情報取得
void GameEventScript::fn_803A4474(ExecResult& result, const gs::ScriptCommand* command) {
    const Com052* com = static_cast<const Com052*>(command);
    if (com->mInfo == 0) {
        fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, Inventory::instance_->GetItemNum(com->mItemId));
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A450C: command 53, カメラ揺れる
void GameEventScript::fn_803A450C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com053* com = static_cast<const Com053*>(command);
    GameTask::instance_->SetShake(com->mFrame, com->mShakeX, com->mShakeY);
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A4568: command 54, オプションパーツ
void GameEventScript::fn_803A4568(ExecResult& result, const gs::ScriptCommand* command) {
    const Com054* com = static_cast<const Com054*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        atn::Model* model = &chara->mModel;
        char name[0x20];
        memcpy(name, com->mName, sizeof(name));
        if (name[0] == '@') {
            if (strncmp(name, "@eq", 3) == 0) {
                EquipItemData* protector = chara->GetProtector(atoi(&name[3]));
                if (protector != 0) {
                    protector->SetUnk3DC_80(com->mVisible == 0);
                } else {
                    char text[0x100];
                    sprintf(text, "OptionParts not found! <%s>", name);
                    atn::ErrorMessage::instance_->AddError(text);
                }
            }
        } else if (model->GetNodeNoByName(name, 0) >= 0) {
            fn_80093B88(model, name);
            model->fn_8009373C(name, com->mVisible == 0);
        } else {
            char text[0x100];
            sprintf(text, "OptionParts not found! <%s>", name);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A47A4: command 55, SE再生/停止
void GameEventScript::fn_803A47A4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com055* com = static_cast<const Com055*>(command);
    char name[0x20];
    memcpy(name, com->mName, sizeof(name));
    if (atn::SoundManager::instance_ != 0) {
        if ((com->mFlags & 1) != 1) {
            if (strncmp(com->mName, "SE_VOTWN_041", 12) == 0) {
                fn_800CFD18(atn::SoundManager::instance_, GameTask::instance_, 15);
            }
            atn::SoundManager::instance_->mUnk34D8 = GameTask::instance_;
            fn_803935AC(name, com->mVolume);
            atn::SoundManager::instance_->mUnk34D8 = 0;
        } else {
            fn_800CFD18(atn::SoundManager::instance_, GameTask::instance_, 15);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A48A8: command 56, チーム仲間を呼ぶ
void GameEventScript::fn_803A48A8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com056* com = static_cast<const Com056*>(command);
    int wait = 0;
    if (com->mUnk08 == 2) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        TeamAIManager::Team* team = fn_805B4D94(TeamAIManager::instance_, com->mUnk08, com->mTeamId);
        if (team != 0) {
            CharaTask* farthest = 0;
            float maxLength = 0.0f;
            CharaTask** member = team->mUnk250;
            for (int i = 0; i < team->mUnk24C; i++, member++) {
                CharaTask* chara = *member;
                if (chara->mAIData.mUnkC0 > 0) {
                    float length = (player->mPosition - chara->mPosition).GetSquareLength();
                    if (length > maxLength) {
                        maxLength = length;
                        farthest = chara;
                    }
                }
            }
            if (farthest != 0) {
                farthest->fn_80161570(106, 0, 0, -1.0f, -1.0f);
                mUnkB4 = 0;
                wait = 1;
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A49F4: command 56, wait
void GameEventScript::fn_803A49F4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com056* com = static_cast<const Com056*>(command);
    int wait = 1;
    mUnkB4++;
    if (mUnkB4 >= 30) {
        fn_805AE9D4(fn_805B4D94(TeamAIManager::instance_, com->mUnk08, com->mTeamId), 1);
        wait = 0;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A4A7C: command 57, スキル発動
void GameEventScript::fn_803A4A7C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com057* com = static_cast<const Com057*>(command);
    TeamAIManager::Team* team = fn_805B4D94(TeamAIManager::instance_, com->mUnk10, com->mTeamId);
    const db::Skill* skill = db::GetSkill(com->mSkillId);
    if (team != 0) {
        switch (com->mType) {
        case 0:
        case 1:
            if (skill != 0) {
                CharaTask** member = team->mUnk250;
                for (int i = 0; i < team->mUnk24C; i++, member++) {
                    CharaTask* chara = *member;
                    if (chara->IsUnkD()) {
                        if (com->mType == 0) {
                            DamageResult damage;
                            fn_8003EA3C(&damage, skill, chara, chara, 0, &lbl_807C6B90, 0, 0);
                        } else if (com->mType == 1) {
                            if (BattleTask::instance_ != 0) {
                                BattleTask::instance_->mUnk3E390[3] = 1;
                                atn::Vector3 offset(0.0f, 0.0f, 1.0f);
                                offset.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
                                atn::Vector3 position = chara->fn_801781B0() + offset;
                                BattleTask* battle = BattleTask::instance_;
                                battle->Explode(chara, skill, battle->GetHitId(), position, chara->mRotation, 0.0f, 0,
                                                30, -1, -1, 1.0f);
                                BattleTask::instance_->mUnk3E390[3] = 0;
                            }
                        }
                    }
                }
            } else {
                CharaTask** member = team->mUnk250;
                for (int i = 0; i < team->mUnk24C; i++, member++) {
                    CharaTask* chara = *member;
                    if (chara->IsUnkD() && SkillEffectManager::instance_ != 0) {
                        fn_8059C2AC(SkillEffectManager::instance_, chara, 0);
                    }
                }
            }
            break;
        default: {
            const atn::EfpFile* efp1 = fn_800EFBC4(com->mSkillId);
            const atn::EfpFile* efp2 = fn_800EFC64(com->mSkillId);
            const atn::EfpFile* efp3 = fn_800EFDA0(com->mSkillId);
            if (efp1 != 0 || efp2 != 0 || efp3 != 0) {
                CharaTask** member = team->mUnk250;
                for (int i = 0; i < team->mUnk24C; i++, member++) {
                    CharaTask* chara = *member;
                    fn_80232B7C(chara, 9997);
                    if (efp1 != 0) {
                        atn::EffectManager::instance_->PlayEfp(*efp1, &chara->mModel, 1.0f);
                    }
                    if (efp2 != 0) {
                        atn::EffectManager::instance_->PlayEfp(*efp2, &chara->mModel, 1.0f);
                    }
                    if (efp3 != 0) {
                        atn::EffectManager::instance_->PlayEfp(*efp3, chara->mPosition, chara->mRotation,
                                                               chara->GetConditionEffScale());
                    }
                }
            } else {
                CharaTask** member = team->mUnk250;
                for (int i = 0; i < team->mUnk24C; i++, member++) {
                    atn::EffectManager::instance_->GroupClear(*member, 9997, 1);
                }
            }
            break;
        }
        }
    } else if (com->mType == 2 && com->mUnk10 == 1) {
        CharaTask* chara = fn_803AD05C(com->mUnk10, com->mTeamId);
        if (chara != 0) {
            const atn::EfpFile* efp = fn_800EFBC4(com->mSkillId);
            if (efp != 0) {
                fn_80232B7C(chara, 999);
                atn::EffectManager::instance_->PlayEfp(*efp, &chara->mModel, 1.0f);
            } else {
                atn::EffectManager::instance_->GroupClear(chara, 999, 1);
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A5118: command 58, 戦闘不能
void GameEventScript::fn_803A5118(ExecResult& result, const gs::ScriptCommand* command) {
    const Com058* com = static_cast<const Com058*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        chara->SetDead();
        switch (com->mType) {
        case 0:
            chara->fn_801765D8();
            break;
        case 1: {
            chara->FreezeTask();
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            direction.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
            chara->fn_8015E7A0(-direction, -1, 0);
            chara->mModel.SetMotionSpeed(0, 1.0f);
            chara->mModel.SetMotionFrame(0, chara->mModel.GetMotionEndFrame(0));
            chara->Update();
            chara->MeltTask();
            break;
        }
        case 2: {
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            direction.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
            chara->fn_8015E7A0(-direction, -1, 0);
            break;
        }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A5384: command 59, バトル勢力設定
void GameEventScript::fn_803A5384(ExecResult& result, const gs::ScriptCommand* command) {
    const Com059* com = static_cast<const Com059*>(command);
    TeamAIManager::Team* team = fn_805B4D94(TeamAIManager::instance_, com->mUnk08, com->mTeamId0);
    if (team != 0) {
        for (int i = 0; i < team->mUnk24C; i++) {
            CharaTask* chara = team->mUnk250[i];
            chara->mUnkF18 = chara->mUnkF14;
            chara->mUnkF14 = 0;
        }
    }
    team = fn_805B4D94(TeamAIManager::instance_, com->mUnk10, com->mTeamId1);
    if (team != 0) {
        for (int i = 0; i < team->mUnk24C; i++) {
            CharaTask* chara = team->mUnk250[i];
            chara->mUnkF18 = chara->mUnkF14;
            chara->mUnkF14 = 1;
        }
    }
    team = fn_805B4D94(TeamAIManager::instance_, com->mUnk18, com->mTeamId2);
    if (team != 0) {
        for (int i = 0; i < team->mUnk24C; i++) {
            CharaTask* chara = team->mUnk250[i];
            chara->mUnkF18 = chara->mUnkF14;
            chara->mUnkF14 = 2;
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A54C0: command 60, 操作キャラ変更
void GameEventScript::fn_803A54C0(ExecResult& result, const gs::ScriptCommand* command) {
    const Com060* com = static_cast<const Com060*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara->IsPlayer() || chara->IsUnkL()) {
        if (GameTask::instance_->mCamera.mMode == 6) {
            fn_803748E0(GameTask::instance_, 0);
        }
        mUnkDC = com->mUnk10;
        PlayerManager::instance_->SetLeader(static_cast<PlayerTask*>(chara), com->mUnk10);
        fn_8037EF30(&GameTask::instance_->mCamera, 1, 1, -1.0f);
        if (GameUI::instance_ != 0) {
            fn_803E0D4C(GameUI::instance_);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A5650: command 61, チームついていく
void GameEventScript::fn_803A5650(ExecResult& result, const gs::ScriptCommand* command) {
    const Com061* com = static_cast<const Com061*>(command);
    TeamAIManager::Team* team = fn_805B4D94(TeamAIManager::instance_, com->mUnk08, com->mTeamId);
    CharaTask* target = fn_803AD05C(com->mTargetType, com->mTargetId);
    if (team != 0 && target != 0) {
        for (int i = 0; i < team->mUnk24C; i++) {
            CharaTask* chara = team->mUnk250[i];
            if (!chara->IsPlayer() && chara != target && !chara->IsFreezeTask() &&
                (!chara->IsUnkG() || !chara->IsUnkI())) {
                if (com->mStop == 0) {
                    chara->fn_80171420(target, 0, com->mDistance);
                } else {
                    chara->fn_80171DB0();
                }
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A5804: command 62, 字幕
void GameEventScript::fn_803A5804(ExecResult& result, const gs::ScriptCommand* command) {
    const Com062* com = static_cast<const Com062*>(command);
    GameMessage* message = mScene->fn_803CC6B4(com->mMessageId);
    GameTextMessageWindow* window = GameUI::instance_->mUnk2640;
    if ((com->mFlags & 2) != 2) {
        if (window != 0 && window->IsReady(5.0f) && message != 0) {
            if (window->mUnk50 == 2) {
                fn_803B6E04(window, message, com->mUnk18, 5.0f);
            } else {
                fn_803B6970(window, message, com->mUnk18, 5.0f);
            }
            window->mUnkB4 = 0;
            if (com->mLastMessageId > com->mMessageId) {
                for (int i = com->mMessageId + 1; i <= com->mLastMessageId; i++) {
                    GameMessage* next = mScene->fn_803CC6B4(i);
                    if (next != 0) {
                        fn_803B78B4(window, next);
                    }
                }
            }
            fn_803B78E8(window);
            if ((com->mFlags & 4) == 4) {
                window->mUnk71 = true;
                window->mUnk74 = com->mUnk08;
                window->mUnk78 = com->mUnk0C;
            }
            mUnkB4 = 0;
            if ((com->mFlags & 1) != 1) {
                result.mWait = 1;
            } else {
                result.mWait = 0;
            }
        } else {
            result.mWait = 0;
        }
    } else {
        if (window->mUnk50 != 0) {
            window->mUnkB4 = 0;
            fn_803B6C88(window, 0);
        }
        result.mWait = 0;
    }
    result.mNext = fn_8039CCB4(com);
}

// 0x803A59D4: command 62, wait
void GameEventScript::fn_803A59D4(ExecResult& result, const gs::ScriptCommand* command) {
    const GameTextMessageWindow* window = GameUI::instance_->mUnk2640;
    result.mNext = fn_8039CCB4(command);
    result.mWait = window->mUnk50 != 0;
}

// 0x803A5A10: command 63, ログ表示
void GameEventScript::fn_803A5A10(ExecResult& result, const gs::ScriptCommand* command) {
    const Com063* com = static_cast<const Com063*>(command);
    const GameMessage* message = mScene->fn_803CC6B4(com->mMessageId);
    if (message != 0) {
        BattleTask::instance_->fn_80109828(message->mText);
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A5A8C: command 64, チェイス情報取得
void GameEventScript::fn_803A5A8C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com064* com = static_cast<const Com064*>(command);
    int value = 0;
    switch (com->mInfo) {
    case 0:
        if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
            value = 1;
        } else if (ChaserNpc::GetInstance() != 0 && ChaserNpc::GetInstance()->GetState() != 5) {
            value = 1;
        }
        break;
    case 1:
        if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
            if (ChaseManager::sInstance->GetState() == ChaseManager::STATE_2) {
                value = 4;
            } else if (ChaseManager::sInstance->GetUnk50() > 0) {
                value = 3;
            } else if (ChaseManager::sInstance->GetUnk4C() > 0) {
                value = 2;
            } else {
                value = 1;
            }
        } else if (ChaserNpc::GetInstance() != 0) {
            value = ChaserNpc::GetInstance()->GetState();
        }
        break;
    case 2:
        if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
            value = ChaseManager::sInstance->GetTargetPointId();
        } else if (ChaserNpc::GetInstance() != 0) {
            value = ChaserNpc::GetInstance()->GetPoint();
        }
        break;
    case 5:
        value = Config::instance_->mChase.mVisSearchDistance;
        break;
    case 6:
        value = Config::instance_->mChase.mVisChaseDistance;
        break;
    case 7:
        value = atn::RadToDeg(Config::instance_->mChase.mVisAngle);
        break;
    case 9:
        value = Config::instance_->mChaseNpc.mPlayerHit;
        break;
    case 10:
        value = Config::instance_->mChaseNpc.mRunnerHit;
        break;
    case 11:
        if (ChaseManager::sInstance != 0) {
            value = ChaseManager::sInstance->GetDirectionDraw();
        }
        break;
    }
    SetFlag(com->mFlagType, com->mFlagIndex, value);
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A5CDC: command 65, チェイス情報設定
void GameEventScript::fn_803A5CDC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com065* com = static_cast<const Com065*>(command);
    int value = GetValue(com->mValueType, com->mValue);
    switch (com->mInfo) {
    case 0:
        if (ChaseManager::sInstance != 0 && value != 0) {
            ChaseManager::sInstance->Start();
        } else {
            ChaseManager::sInstance->End();
        }
        break;
    case 2:
        if (ChaseManager::sInstance != 0) {
            ChaseManager::sInstance->SetTarget(value);
        }
        break;
    case 3:
        if (ChaseManager::sInstance != 0) {
            ChaseManager::sInstance->AddPlayer(value);
        }
        break;
    case 4:
        Config::instance_->mChase.mChaseDelay = value;
        break;
    case 5:
        Config::instance_->mChase.mVisSearchDistance = value;
        break;
    case 6:
        Config::instance_->mChase.mVisChaseDistance = value;
        break;
    case 7:
        Config::instance_->mChase.mVisAngle = atn::math::DegreeToRadian(value);
        break;
    case 8:
        if (ChaserNpc::GetInstance() != 0) {
            if (value == 1) {
                ChaserNpc::GetInstance()->Move();
            } else if (value == 0) {
                ChaserNpc::GetInstance()->Start();
            }
        }
        break;
    case 9:
        Config::instance_->mChaseNpc.mPlayerHit = value;
        break;
    case 10:
        Config::instance_->mChaseNpc.mRunnerHit = value;
        break;
    case 11:
        if (ChaseManager::sInstance != 0) {
            ChaseManager::sInstance->SetDirectionDraw(value);
        }
        break;
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A5F14: command 66, 描画設定
void GameEventScript::fn_803A5F14(ExecResult& result, const gs::ScriptCommand* command) {
    const Com066* com = static_cast<const Com066*>(command);
    atn::IRenderLayer* target = 0;
    switch (com->mType) {
    case 0:
        target = atn::RenderManager::instance_->mLayers[4];
        break;
    case 1:
        target = atn::RenderManager::instance_->mLayers[3];
        atn::RenderConfig::instance_->mShadow.mEnabled = com->mValue;
        break;
    }
    if (target != 0) {
        target->SetEnabled(com->mValue);
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A5F88: command 67, パッド制御
void GameEventScript::fn_803A5F88(ExecResult& result, const gs::ScriptCommand* command) {
    const Com067* com = static_cast<const Com067*>(command);
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player != 0) {
        if (com->mEnable == 0) {
            player->mUnk54C |= 0x10;
        } else {
            player->mUnk54C &= ~0x10;
        }
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A5FF8: command 68, IF開始
void GameEventScript::fn_803A5FF8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com068* com = static_cast<const Com068*>(command);
    result.mWait = 0;
    if (fn_8039C7F0(com->mType, com->mIndex, com->mOperator, com->mValueType, com->mValue)) {
        result.mNext = fn_8039CCB4(com);
        return;
    }
    const gs::ScriptCommand* end = GetEnd(mUnk94);
    int depth = 0;
    const gs::ScriptCommand* next = fn_8039CCB4(com);
    while (next != end) {
        if (!next->IsSkipped()) {
            if (next->mId == 68) {
                depth++;
            } else if (next->mId == 69) {
                if (depth <= 0) {
                    break;
                }
                depth--;
            }
        }
        next = fn_8039CCB4(next);
    }
    result.mNext = next;
}

// 0x803A61CC: command 69, IF終了
void GameEventScript::fn_803A61CC(ExecResult& result, const gs::ScriptCommand* command) {
    result.mWait = 0;
    result.mNext = fn_8039CCB4(command);
}

// 0x803A61F4: command 70, カメラ制御
void GameEventScript::fn_803A61F4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com070* com = static_cast<const Com070*>(command);
    if (GameTask::instance_ != 0) {
        GameTask::instance_->mUnk5664 = com->mUnk08;
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A6230: command 71, イベント情報取得
void GameEventScript::fn_803A6230(ExecResult& result, const gs::ScriptCommand* command) {
    const Com071* com = static_cast<const Com071*>(command);
    int id = com->mEventId;
    int value = 0;
    if (id <= 0 && Event::Manager::s_Instance->mSequence != 0) {
        id = Event::Manager::s_Instance->mSequence->mUnk190;
    }
    if (id > 0) {
        switch (com->mInfo) {
        case 0:
            value = fn_8047F268(Event::Manager::s_Instance, id) != 0;
            break;
        case 1:
            value = fn_8047F2EC(Event::Manager::s_Instance, id) != 0;
            break;
        }
    }
    fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A6324: command 72, アリーナ情報取得
void GameEventScript::fn_803A6324(ExecResult& result, const gs::ScriptCommand* command) {
    const Com072* com = static_cast<const Com072*>(command);
    int value = 0;
    if (ArenaTask::instance_ != 0) {
        switch (com->mInfo) {
        case 0:
            value = ArenaTask::instance_->mState == 1;
            break;
        case 1:
            value = ArenaTask::instance_->mRule;
            break;
        case 2:
            value = ArenaTask::instance_->mUnk5C;
            break;
        case 3:
            value = ArenaTask::instance_->mUnk2A8;
            break;
        case 4:
            value = ArenaTask::instance_->mUnk2AC;
            break;
        case 5:
            value = ArenaTask::instance_->mResult;
            break;
        }
    }
    fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A6410: command 73, アリーナ情報設定
void GameEventScript::fn_803A6410(ExecResult& result, const gs::ScriptCommand* command) {
    const Com073* com = static_cast<const Com073*>(command);
    int value0 = GetValue(com->mValueType0, com->mValue0);
    int value1 = GetValue(com->mValueType1, com->mValue1);
    ArenaTask* arena = ArenaTask::instance_;
    if (arena != 0) {
        switch (com->mInfo) {
        case 0:
            if (value0 != 0) {
                fn_80043B34(arena);
            } else {
                arena->Finish();
            }
            break;
        case 1:
            arena->mRule = value0;
            break;
        case 2:
            arena->mUnk5C = value0;
            break;
        case 3:
            arena->mUnk2A8 = value0;
            break;
        case 4:
            arena->mUnk2AC = value0;
            break;
        case 5:
            arena->mResult = value0;
            arena->mStartLayout = 1;
            break;
        case 6:
            arena->mKillSe = value0;
            break;
        case 7:
            arena->mEnableMessage = value0;
            break;
        case 8:
            arena->mMessages[0].clear();
            break;
        case 9:
            arena->mMessages[0].push_back(ArenaTask::MessageRange(value0, value1));
            break;
        case 10:
            arena->mMessages[1].clear();
            break;
        case 11:
            arena->mMessages[1].push_back(ArenaTask::MessageRange(value0, value1));
            break;
        case 12:
            arena->mMessages[2].clear();
            break;
        case 13:
            arena->mMessages[2].push_back(ArenaTask::MessageRange(value0, value1));
            break;
        case 14:
            arena->mMessages[3].clear();
            break;
        case 15:
            arena->mMessages[3].push_back(ArenaTask::MessageRange(value0, value1));
            break;
        }
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A66B0: command 74, 群集設定
void GameEventScript::fn_803A66B0(ExecResult& result, const gs::ScriptCommand* command) {
    const Com074* com = static_cast<const Com074*>(command);
    int enable = com->mEnable;
    if (CrowdManager::sInstance != 0) {
        if (enable != 0) {
            CrowdManager::sInstance->MeltTask();
        } else {
            CrowdManager::sInstance->FreezeTask();
        }
        fn_801EB8C0(CrowdManager::sInstance, enable);
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A6744: command 75, レーダー設定
void GameEventScript::fn_803A6744(ExecResult& result, const gs::ScriptCommand* command) {
    const Com075* com = static_cast<const Com075*>(command);
    if (TownTask::instance_ != 0) {
        MiniMapTask* miniMap = TownTask::instance_->mMiniMap;
        CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
        switch (com->mType) {
        case 0:
            fn_804AAD68(miniMap, chara, atn::Color(208.0f * (1.0f / 255.0f), 0.0f, 0.0f, 1.0f));
            break;
        case 1:
            fn_804AAFCC(miniMap, chara);
            break;
        }
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A68B8: command 76, マップパーツ設定
void GameEventScript::fn_803A68B8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com076* com = static_cast<const Com076*>(command);
    int value = GetValue(com->mValueType, com->mValue);
    if (MapManager::instance_ != 0) {
        char name[0x20];
        memcpy(name, com->mName, sizeof(name));
        MapPartsState* state = FindMapPartsState(name);
        atn::static_vector<MapTask*, 64>& maps = MapManager::instance_->mMapTasks;
        for (int i = 0; i < maps.size(); i++) {
            MapTask* map = maps[i];
            switch (com->mType) {
            case 0:
                map->fn_804A0E18(name, value);
                if (state != 0) {
                    if (value != 0) {
                        state->mFlags |= MapPartsState::FLAG_VALUE0;
                    } else {
                        state->mFlags &= ~MapPartsState::FLAG_VALUE0;
                    }
                    state->mFlags |= MapPartsState::FLAG_SET0;
                }
                break;
            case 1: {
                MapPartsLocatorSet* parts = static_cast<MapPartsLocatorSet*>(map->fn_804A06B4(4, name));
                if (parts != 0) {
                    int flags = parts->GetModelFlags();
                    parts->SetModelFlags(value != 0 ? flags | 0x400 : flags & ~0x400);
                }
                if (state != 0) {
                    if (value != 0) {
                        state->mFlags |= MapPartsState::FLAG_VALUE1;
                    } else {
                        state->mFlags &= ~MapPartsState::FLAG_VALUE1;
                    }
                    state->mFlags |= MapPartsState::FLAG_SET1;
                }
                break;
            }
            }
        }
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A6B9C: command 77, 宝箱アイテム入手
void GameEventScript::fn_803A6B9C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com077* com = static_cast<const Com077*>(command);
    Inventory::instance_->mUnkDB0C = 0;
    if ((com->mFlags & 1) != 1) {
        int itemId;
        int num;
        int success;
        if (Inventory::instance_->fn_80444020(com->mTreasureId, 1, -1, 0, 0, &itemId, &num, &success)) {
            fn_803E5E64(GameUI::instance_, itemId, num, success);
            atn::SE::Play(sSeNames[4], 1.0f, 0, -1);
        }
    } else if (lbl_8087F040 != 0 && lbl_8087F040->mTreasures.size() < 2) {
        lbl_8087F040->mTreasures.push_back(com->mTreasureId);
    }
    Inventory::instance_->mUnkDB0C = 1;
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A6CDC: command 78, タイマー設定
void GameEventScript::fn_803A6CDC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com078* com = static_cast<const Com078*>(command);
    int value = GetValue(com->mValueType, com->mValue);
    if (GameTimer::instance_ != 0) {
        switch (com->mType) {
        case 0:
        case 1:
            GameTimer::instance_->fn_803CE688(value, com->mType == 0);
            break;
        case 2:
            GameTimer::instance_->fn_803CE6BC(value != 0);
            break;
        case 3:
            GameTimer::instance_->fn_803CE6FC();
            break;
        case 4:
            GameTimer::instance_->fn_803CE708(value);
            break;
        case 5:
            GameTimer::instance_->fn_803CE738(value);
            break;
        }
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A6E24: command 79, キャラギミック操作
void GameEventScript::fn_803A6E24(ExecResult& result, const gs::ScriptCommand* command) {
    const Com079* com = static_cast<const Com079*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, com->mGimmickId, com->mNo);
        if (gimmick != 0) {
            gimmick->Slot17(chara);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A6F68: command 80, 装備品制御
void GameEventScript::fn_803A6F68(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = fn_8039CCB4(command);
    result.mWait = 0;
}

// 0x803A6F90: command 81, キャラ状態異常取得
void GameEventScript::fn_803A6F90(ExecResult& result, const gs::ScriptCommand* command) {
    const Com081* com = static_cast<const Com081*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        unsigned int mask = 1 << com->mCondition;
        SetFlag(com->mFlagType, com->mFlagIndex, (chara->mStatus.mUnk0C & mask) == mask);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A7124: command 82, カメラ注目
void GameEventScript::fn_803A7124(ExecResult& result, const gs::ScriptCommand* command) {
    const Com082* com = static_cast<const Com082*>(command);
    GameTask* game = GameTask::instance_;
    if (game != 0) {
        if ((com->mFlags & 1) == 1) {
            game->mCamera.fn_80266174((com->mFlags & 2) == 2);
            game->mCamera.SetTarget(0);
            mUnkE4 = 0;
        } else {
            GameScene* scene = game->mUnk10D8;
            switch (com->mTargetType) {
            case 0: {
                const gs::AttentionPoint* point = scene != 0 ? scene->fn_803A2DD8(com->mTargetId) : 0;
                if (point != 0) {
                    game->mCamera.fn_8026610C(point->mPosition, (com->mFlags & 2) == 2,
                                              atn::math::DegreeToRadian(com->mAngle));
                    mUnkE4 = 0;
                }
                break;
            }
            case 1: {
                NpcTask* npc = NpcManager::instance_ != 0 ? NpcManager::instance_->FindByField58(com->mTargetId) : 0;
                if (npc != 0) {
                    game->mCamera.SetTarget(npc);
                    game->mCamera.fn_8026610C(GetAttentionPosition(npc), (com->mFlags & 2) == 2,
                                              atn::math::DegreeToRadian(com->mAngle));
                    mUnkE4 = npc;
                }
                break;
            }
            case 2: {
                EnemyTask* enemy =
                    EnemyManager::instance_ != 0 ? EnemyManager::instance_->FindByField58(com->mTargetId) : 0;
                if (enemy != 0) {
                    game->mCamera.SetTarget(enemy);
                    game->mCamera.fn_8026610C(GetAttentionPosition(enemy), (com->mFlags & 2) == 2,
                                              atn::math::DegreeToRadian(com->mAngle));
                    mUnkE4 = enemy;
                }
                break;
            }
            case 3: {
                PlayerTask* player =
                    FriendManager::instance_ != 0 ? PlayerManager::instance_->FindByField58(com->mTargetId) : 0;
                if (player != 0) {
                    game->mCamera.SetTarget(player);
                    game->mCamera.fn_8026610C(GetAttentionPosition(player), (com->mFlags & 2) == 2,
                                              atn::math::DegreeToRadian(com->mAngle));
                    mUnkE4 = player;
                }
                break;
            }
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A7954: command 83, キャラペアアクション
void GameEventScript::fn_803A7954(ExecResult& result, const gs::ScriptCommand* command) {
    const Com083* com = static_cast<const Com083*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    CharaTask* target = fn_803AD05C(com->mTargetType, com->mTargetId);
    int value = GetValue(com->mValueType, com->mValue);
    if (com->mType == 0) {
        if (value == 1) {
            chara->fn_8017A33C(target, 1);
        } else {
            chara->fn_8017A33C(0, 1);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A7BB0: command 84, カメラリセット
void GameEventScript::fn_803A7BB0(ExecResult& result, const gs::ScriptCommand* command) {
    const Com084* com = static_cast<const Com084*>(command);
    if (GameTask::instance_ != 0) {
        fn_8037EF30(&GameTask::instance_->mCamera, com->mUnk08, 1, -1.0f);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803A7C28: command 85, 海泳ぎ
void GameEventScript::fn_803A7C28(ExecResult& result, const gs::ScriptCommand* command) {
    const Com085* com = static_cast<const Com085*>(command);
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player != 0) {
        if (com->mEnable != 0) {
            player->fn_8017A504();
        } else {
            player->mUnk54C &= ~0x200000;
        }
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A7CC0: command 86, ショップ
void GameEventScript::fn_803A7CC0(ExecResult& result, const gs::ScriptCommand* command) {
    const Com086* com = static_cast<const Com086*>(command);
    if ((com->mFlags & 2) == 2) {
        if (GameUI::instance_ != 0) {
            fn_803E627C(GameUI::instance_, com->mUnk14);
        }
    } else if ((com->mFlags & 4) == 4) {
        if (GameUI::instance_ != 0) {
            fn_803E65F8(GameUI::instance_);
        }
    } else if (GameTask::instance_ != 0) {
        if (com->mUnk08 == 3) {
            fn_8036EA04(GameTask::instance_);
        } else if (com->mUnk08 != 5) {
            fn_8036E6D4(GameTask::instance_, com->mUnk08, com->mUnk0C, com->mUnk14);
        }
    }
    result.mWait = 1;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A7D94: command 86, wait
void GameEventScript::fn_803A7D94(ExecResult& result, const gs::ScriptCommand* command) {
    const Com086* com = static_cast<const Com086*>(command);
    int wait = 1;
    if ((com->mFlags & 2) == 2) {
        if (GameUI::instance_ != 0 && fn_803E644C(GameUI::instance_) == 0) {
            fn_803E64F0(GameUI::instance_);
            fn_803E656C(GameUI::instance_);
            wait = 0;
            if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
                TownTask::instance_->mMiniMap->mUnk4C = 0;
            }
        }
    } else if ((com->mFlags & 4) == 4) {
        if (GameUI::instance_ != 0 && GameUI::instance_->mUnk2638 == 0) {
            fn_803E63D0(GameUI::instance_);
            wait = 0;
            if (TownTask::instance_ != 0 && TownTask::instance_->mMiniMap != 0) {
                TownTask::instance_->mMiniMap->mUnk4C = 1;
            }
        }
    } else if (GameTask::instance_->mUnk54E4 != 3) {
        wait = 0;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A7EB8: command 87, 歌制御取得
void GameEventScript::fn_803A7EB8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com087* com = static_cast<const Com087*>(command);
    int value = 0;
    if (SongManager::instance_ != 0) {
        switch (com->mInfo) {
        case 0:
            value = SongManager::instance_->mState;
            break;
        case 1:
            value = SongManager::instance_->mUnk4C;
            break;
        case 3:
            value = SongManager::instance_->mUnk90.mEnd;
            break;
        case 4:
            value = 100.0f * SongManager::instance_->mUnkB0.mEnd;
            break;
        case 5:
            value = 100.0f * SongManager::instance_->mUnkD0.mEnd;
            break;
        }
    }
    fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A7FBC: command 88, 歌制御設定
void GameEventScript::fn_803A7FBC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com088* com = static_cast<const Com088*>(command);
    int value = GetValue(com->mValueType, com->mValue);
    if (SongManager::instance_ != 0) {
        switch (com->mType) {
        case 0:
            fn_805A2FD8(SongManager::instance_, value);
            break;
        case 1:
            fn_805A32CC(SongManager::instance_, value);
            break;
        case 2: {
            GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
            const gs::WarpPoint* point = scene != 0 ? scene->FindPoint(value) : 0;
            if (point != 0) {
                fn_805A344C(SongManager::instance_, point->mPosition);
            }
            break;
        }
        case 3:
            fn_805A3590(SongManager::instance_, value);
            break;
        case 4:
            fn_805A3664(SongManager::instance_, value / 100.0f);
            break;
        case 5:
            fn_805A3738(SongManager::instance_, value / 100.0f);
            break;
        case 6:
            fn_805A380C(SongManager::instance_, value);
            break;
        }
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A81F8: command 89, インベントリ情報取得
void GameEventScript::fn_803A81F8(ExecResult& result, const gs::ScriptCommand* command) {
    const Com089* com = static_cast<const Com089*>(command);
    int value = 0;
    if (Inventory::instance_ != 0 && com->mInfo == 0) {
        value = Inventory::instance_->mMoney;
    }
    fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, value);
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A8284: command 90, インベントリ情報設定
void GameEventScript::fn_803A8284(ExecResult& result, const gs::ScriptCommand* command) {
    const Com090* com = static_cast<const Com090*>(command);
    int value = GetValue(com->mValueType, com->mValue);
    if (Inventory::instance_ != 0 && com->mType == 0) {
        if (BattleTask::instance_ != 0) {
            int money = value - Inventory::instance_->mMoney;
            if (money >= 0) {
                BattleTask::instance_->fn_801092C8(3, 0, money, 0);
            } else {
                BattleTask::instance_->fn_801092C8(4, 0, -money, 0);
            }
            fn_803E5E64(GameUI::instance_, 10004, money, 1);
            atn::SE::Play(sSeNames[4], 1.0f, 0, -1);
        }
        Inventory::instance_->fn_8044D6E0(value);
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803A83FC: command 91, リプレイ
void GameEventScript::fn_803A83FC(ExecResult& result, const gs::ScriptCommand* command) {
    if (GameTask::instance_ != 0) {
        fn_80373F78(GameTask::instance_);
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(command);
}

// 0x803A8464: command 92, 扉アクション
void GameEventScript::fn_803A8464(ExecResult& result, const gs::ScriptCommand* command) {
    mUnkB8 = 0;
    fn_803A8470(result, command);
}

// 0x803A8470: command 92, wait
void GameEventScript::fn_803A8470(ExecResult& result, const gs::ScriptCommand* command) {
    const Com092* com = static_cast<const Com092*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    GimmickCommon* gimmick =
        GimmickManager::instance_ != 0 ? fn_803EEE10(GimmickManager::instance_, com->mGimmickId, com->mNo) : 0;
    int wait = 1;
    switch (mUnkB8) {
    case 0:
        if (((com->mFlags & 1) == 1 || (com->mFlags & 8) == 8) && chara != 0 && gimmick != 0) {
            if ((com->mFlags & 0x10) == 0x10) {
                chara->fn_8017039C(com->mPointId, 0);
            } else {
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(atn::RotMatrix('y', gimmick->mRotation.y));
                atn::Vector3 side(gimmick->Slot23(9), 0.0f, 0.0f);
                side.fn_80011410(atn::RotMatrix('y', gimmick->mRotation.y));
                atn::Vector3 toChara(chara->mPosition.x - gimmick->mPosition.x, 0.0f,
                                     chara->mPosition.z - gimmick->mPosition.z);
                if (!((float)__fabs(toChara.GetSquareLength()) < FLT_EPSILON)) {
                    toChara.fn_800F7FF0();
                }
                bool front = direction.fn_801A03E8(toChara) >= 0.0f;
                if (!front) {
                    direction.fn_80011410(atn::RotMatrix('y', (float)M_PI));
                }
                float distance = 11.0f;
                switch (com->mType) {
                case 4:
                    distance = 5.0f;
                    break;
                case 5:
                    distance = 7.0f;
                    break;
                }
                atn::Vector3 position = gimmick->mPosition + direction * distance;
                atn::ColliEntry entry;
                atn::Vector3 height(0.0f, 5.0f, 0.0f);
                if ((com->mFlags & 1) == 1) {
                    if (lbl_8087EE98->fn_8004ED34(&entry, gimmick->mPosition + direction * 12.0f + height,
                                                  gimmick->mPosition + height, 0x80000000, 0, 0)) {
                        position = entry.mPosition + direction * distance;
                    }
                    position.y = chara->mPosition.y;
                } else {
                    position = chara->mPosition;
                }
                position += side;
                height = atn::Vector3(0.0f, 12.0f, 0.0f);
                if (lbl_8087EE98->fn_8004ED34(&entry, position + height, position - height * 2.0f, 0x80000000, 0,
                                              0)) {
                    position = entry.mPosition;
                }
                float rotationY = gimmick->mRotation.y;
                if (!front) {
                    rotationY += (float)M_PI;
                }
                chara->fn_80170F20(position, 0x80, (float)M_PI + rotationY, 3.0f);
            }
            mUnkBC = 0;
        }
        if ((com->mFlags & 6) == 6) {
            LockPlayer();
        }
        mUnkB8++;
        // fall through
    case 1:
        if (((com->mFlags & 1) == 1 || (com->mFlags & 8) == 8) && chara != 0 && chara->mPointMove.mUnk2C == 0) {
            mUnkBC++;
            atn::Vector3 move = chara->mPointMove.mUnk30 - chara->mPosition;
            if (0.0f < move.GetSquareLength() && move.GetSquareLength() < 25.0f) {
                chara->mPosition =
                    chara->mPosition + move.GetNormalize() * (chara->mUnk570 < 0.5f ? chara->mUnk570 : 0.5f);
            }
            if (mUnkBC < 90) {
                break;
            }
            chara->fn_80171DB0();
        }
        mUnkB8++;
        // fall through
    case 2:
        if (chara != 0) {
            switch (com->mType) {
            case 1:
                if (chara->mUnk648 != 0) {
                    chara->fn_80161570(9, 0, 0, -1.0f, -1.0f);
                } else {
                    chara->fn_80161570(10, 0, 0, -1.0f, -1.0f);
                }
                break;
            case 2:
                if (chara->mUnk648 != 0) {
                    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                    direction.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
                    chara->fn_80161B70(13, direction * -13.0f);
                } else {
                    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                    direction.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
                    chara->fn_80161B70(14, direction * -13.0f);
                }
                break;
            case 3:
                if (chara->mUnk648 != 0) {
                    chara->fn_80161570(11, 0, 0, -1.0f, -1.0f);
                } else {
                    chara->fn_80161570(12, 0, 0, -1.0f, -1.0f);
                }
                break;
            case 4: {
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
                chara->fn_80161B70(15, direction * 2.5f);
                break;
            }
            case 5: {
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
                chara->fn_80161B70(16, direction * 0.0f);
                break;
            }
            }
        }
        mUnkB8++;
        // fall through
    case 3: {
        int trigger = 0;
        if (chara != 0 && chara->mCtrlMode == 6 && chara->mUnk560 == 0x27) {
            switch (com->mType) {
            case 0:
                trigger = 1;
                break;
            case 1:
                if (chara->mModel.GetMotionFrame(0) >= 16.0f) {
                    trigger = 1;
                }
                break;
            case 2:
                if (chara->mModel.GetMotionFrame(0) >= 23.0f) {
                    trigger = 1;
                }
                break;
            case 3:
                if (chara->mModel.GetMotionFrame(0) >= 23.0f) {
                    trigger = 1;
                }
                break;
            case 4:
            case 5:
                if (chara->mModel.GetMotionFrame(0) >= 5.0f) {
                    trigger = 1;
                }
                break;
            }
        } else {
            trigger = 1;
        }
        if (!trigger) {
            break;
        }
        if (gimmick != 0 && com->mTrigger != 2) {
            gmk::ScriptParam param;
            if (gimmick->mKind == 2) {
                param.mState = 3;
                if (com->mTrigger == 1) {
                    param.mState = 4;
                }
            } else if (gimmick->mKind == 28) {
                param.mState = 3;
                if (gimmick->mId == 28085 || gimmick->mId == 28087) {
                    param.mState = 2;
                }
            } else {
                param.mState = 3;
            }
            gimmick->ScriptTrigger(&param);
        }
        mUnkB8++;
        // fall through
    }
    case 4:
        if (chara != 0 && chara->mCtrlMode == 6 && chara->mUnk560 == 0x27 &&
            chara->mModel.GetMotionFrame(0) < chara->mModel.GetMotionEndFrame(0)) {
            break;
        }
        mUnkB8++;
        // fall through
    case 5:
        if ((com->mFlags & 2) == 2 && com->mTrigger != 2) {
            if (gimmick != 0) {
                if (gimmick->Slot23(0) > 0) {
                    wait = 0;
                }
            } else {
                wait = 0;
            }
        } else {
            wait = 0;
        }
        break;
    }
    if (wait == 0 && (com->mFlags & 6) == 6) {
        UnlockPlayer();
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A90E8: command 93, タイトルに戻る
void GameEventScript::fn_803A90E8(ExecResult& result, const gs::ScriptCommand* command) {
    fn_803712BC(GameTask::instance_);
    PlayerManager::instance_->GetHead()->SetControlMode(0);
    result.mNext = 0;
    result.mWait = 1;
}

// 0x803A9138: command 94, エレベーター開始
void GameEventScript::fn_803A9138(ExecResult& result, const gs::ScriptCommand* command) {
    mUnkB8 = 0;
    mUnkC0 = 60;
    fn_803A914C(result, command);
}

// 0x803A914C: command 94, wait
void GameEventScript::fn_803A914C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com094* com = static_cast<const Com094*>(command);
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    int wait = 1;
    switch (mUnkB8) {
    case 0:
        if ((com->mFlags & 0x80) == 0x80) {
            LockPlayer();
        }
        if ((com->mFlags & 1) != 1 && player != 0) {
            player->fn_8017039C(com->mPointId, 0);
        }
        mUnkB8++;
        // fall through
    case 1:
        if ((com->mFlags & 1) != 1 && player != 0 && player->mPointMove.mUnk2C == 0) {
            break;
        }
        if ((com->mFlags & 0x40) != 0x40 && GameTask::instance_ != 0 &&
            GameTask::instance_->mCamera.mMode != GameTask::instance_->mCamera.mPrevMode) {
            break;
        }
        mUnkB8++;
        // fall through
    case 2:
        if (GameTask::instance_ != 0 && (com->mFlags & 2) != 2) {
            GameTask::instance_->fn_80370B78(0xFF000000, mUnkC0 - 5, 5, -9.0f);
        }
        if ((com->mFlags & 0x10) != 0x10) {
            fn_803935AC(sDoorOpenSeNames[com->mDoorType][com->mSide], 1.0f);
        }
        mUnkBC = 0;
        mUnkB8++;
        // fall through
    case 3:
        if (GameTask::instance_ != 0 && ((com->mFlags & 2) != 2 || (com->mFlags & 4) != 4)) {
            if ((com->mFlags & 4) != 4 && (com->mFlags & 0x20) != 0x20) {
                GameTask* game = GameTask::instance_;
                GameCamera::ProgramOffset offset;
                float rate = (1.0f - (float)cos((float)M_PI * ((float)mUnkBC / mUnkC0) * 0.5f)) * 0.5f;
                float move = game->mCamera.mCamera.mUnk4C / 3.0f;
                if ((com->mFlags & 0x20) != 0x20) {
                    if (com->mSide == 1) {
                        move *= -1.0f;
                    }
                    offset.mTarget.Set(0.0f, rate * move, 0.0f);
                } else {
                    if (com->mSide == 0) {
                        move *= -1.0f;
                    }
                    offset.mPosition.Set(0.0f, 0.7f * (rate * move), 0.0f);
                    offset.mTarget.Set(0.0f, rate * move, 0.0f);
                }
                game->mCamera.mProgramOffset = offset;
            }
            mUnkBC++;
            if (mUnkBC < mUnkC0) {
                break;
            }
        }
        mUnkB8++;
        // fall through
    case 4:
        if (GameTask::instance_ != 0) {
            GameTask::instance_->mCamera.ClearProgramOffset();
        }
        if ((com->mFlags & 0x80) == 0x80) {
            UnlockPlayer();
        }
        wait = 0;
        break;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A9558: command 95, エレベーター終了
void GameEventScript::fn_803A9558(ExecResult& result, const gs::ScriptCommand* command) {
    mUnkB8 = 0;
    mUnkC0 = 60;
    fn_803A956C(result, command);
}

// 0x803A956C: command 95, wait
void GameEventScript::fn_803A956C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com095* com = static_cast<const Com095*>(command);
    int wait = 1;
    switch (mUnkB8) {
    case 0:
        if ((com->mFlags & 0x80) == 0x80) {
            LockPlayer();
        }
        if (GameTask::instance_ != 0 && GameTask::instance_->mFadeState == 1) {
            fn_80370BD0(GameTask::instance_, mUnkC0, 0, 0.00001f);
        }
        mUnkBC = 0;
        mUnkB8++;
        // fall through
    case 1: {
        GameTask* game = GameTask::instance_;
        if (game != 0 && (com->mFlags & 4) != 4 && (com->mFlags & 0x20) != 0x20) {
            GameCamera::ProgramOffset offset;
            float rate = 1.0f - (float)sin((float)M_PI * ((float)mUnkBC / mUnkC0) * 0.5f);
            float move = game->mCamera.mCamera.mUnk4C / 3.0f;
            if ((com->mFlags & 0x20) != 0x20) {
                if (com->mSide == 1) {
                    move *= -1.0f;
                }
                offset.mTarget.Set(0.0f, rate * move, 0.0f);
            } else {
                if (com->mSide == 0) {
                    move *= -1.0f;
                }
                offset.mPosition.Set(0.0f, rate * move, 0.0f);
                offset.mTarget.Set(0.0f, 0.7f * (rate * move), 0.0f);
            }
            game->mCamera.mProgramOffset = offset;
            mUnkBC++;
            if (mUnkBC < mUnkC0) {
                break;
            }
        }
        mUnkB8++;
        // fall through
    }
    case 2:
        GameTask* game = GameTask::instance_;
        if (game != 0) {
            game->mCamera.ClearProgramOffset();
            game->SetShake(30, 0.1f, 0.2f);
        }
        if ((com->mFlags & 0x10) != 0x10) {
            fn_803935AC(sDoorCloseSeNames[com->mDoorType][com->mSide], 1.0f);
        }
        if ((com->mFlags & 0x80) == 0x80) {
            UnlockPlayer();
        }
        wait = 0;
        break;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A98C4: command 96, マップチェンジ準備
void GameEventScript::fn_803A98C4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com096* com = static_cast<const Com096*>(command);
    mUnkB8 = 0;
    mUnkC0 = (com->mFlags & 4) == 4 ? 45 : 25;
    fn_803A98EC(result, command);
}

// 0x803A98EC: command 96, wait
void GameEventScript::fn_803A98EC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com096* com = static_cast<const Com096*>(command);
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    int wait = 1;
    switch (mUnkB8) {
    case 0:
        if ((com->mFlags & 1) != 1 && player != 0) {
            player->fn_8017039C(com->mPointId, 0);
        }
        if ((com->mFlags & 2) != 2 && GameTask::instance_ != 0) {
            GameTask::instance_->fn_80370B78(0xFF000000, mUnkC0 - 5, 5, -9.0f);
        }
        if ((com->mFlags & 4) == 4) {
            mUnkC4 = GameTask::instance_->GetGlobalFlag(3);
            GameTask::instance_->SetGlobalFlag(3, 1, 0);
        }
        if ((com->mFlags & 8) != 8 && GameTask::instance_ != 0) {
            GameTask::instance_->mUnk5664 = 0;
        }
        if (player != 0 && player->mCtrlMode == 6 && (player->mUnk560 == 0x54 || player->mUnk560 == 0x28)) {
            player->mUnk12A7_01 = 1;
        }
        mUnkBC = 0;
        mUnkB8++;
        if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0 && (com->mFlags & 1) != 1) {
            int stopSound = 0;
            const MapTask* map = GameTask::instance_->GetCurrentMap();
            if (map->mType == 1 && ((map->mId == 1 && com->mPointId == 105) ||
                                    (map->mId == 2 && com->mPointId == 25) ||
                                    (map->mId == 3 && com->mPointId == 17) ||
                                    (map->mId == 6 && com->mPointId == 72))) {
                stopSound = 1;
            }
            if (stopSound) {
                if (GameBgm::instance_ != 0) {
                    GameBgm::instance_->ChangeBgm(0, 1.0f, 45, 1, 0);
                }
                if (EnvSeManager::instance_ != 0) {
                    fn_8035E858(EnvSeManager::instance_);
                }
            }
        }
        // fall through
    case 1:
        if ((com->mFlags & 1) != 1 || (com->mFlags & 2) != 2) {
            if ((com->mFlags & 2) != 2) {
                mUnkBC++;
                if (mUnkBC < mUnkC0) {
                    break;
                }
            } else if (player->mPointMove.mUnk2C == 0) {
                break;
            }
        }
        mUnkB8++;
        // fall through
    case 2:
        if ((com->mFlags & 4) == 4 && GameTask::instance_ != 0) {
            GameTask::instance_->SetGlobalFlag(3, mUnkC4, 0);
        }
        if ((com->mFlags & 8) != 8 && GameTask::instance_ != 0) {
            GameTask::instance_->mUnk5664 = 1;
        }
        if ((com->mFlags & 1) != 1 && player != 0) {
            player->fn_80171DB0();
        }
        if (player != 0 && player->mUnk12A7_01) {
            player->mUnk12A7_01 = 0;
        }
        wait = 0;
        break;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803A9C40: command 97, 宝箱アクション
void GameEventScript::fn_803A9C40(ExecResult& result, const gs::ScriptCommand* command) {
    const Com097* com = static_cast<const Com097*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    mUnkB8 = 0;
    mUnkC0 = 0;
    if (chara != 0) {
        mUnkC0 = (chara->mUnk54C & 4) != 0;
        mUnkC4 = (chara->mStatus.mUnk0C & 0x1000) != 0;
        chara->mStatus.ClearCondition(0xFFFFFFFF);
        chara->ClearConditionEffect();
        chara->mUnk54C |= 4;
        chara->mStatus.SetCondition(0x1000, 0);
    }
    fn_803A9DBC(result, command);
}

// 0x803A9DBC: command 97, wait
void GameEventScript::fn_803A9DBC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com097* com = static_cast<const Com097*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    const gs::EventBox* box = mScene->FindEventBox(mUnk9C == TRIGGER_EVENT_BOX ? mUnkA0 : -1);
    if ((box == 0 || box->mHasTreasure == 0 || box->mTreasureNo <= 0) && (com->mFlags & 0x10) != 0x10) {
        box = mScene->FindEventBox(com->mNo);
    }
    const db::TreasureBoxParam* treasure =
        fn_8021ECD0(box != 0 && box->mHasTreasure != 0 ? box->mTreasureNo : -1);
    int gimmickId = 0;
    int no = 0;
    if ((com->mFlags & 0x10) != 0x10) {
        gimmickId = com->mGimmickId;
        no = com->mNo;
    } else if (treasure != 0 && box != 0) {
        gimmickId = 21000 + treasure->mUnk04;
        no = box->mId;
    }
    GimmickCommon* gimmick =
        GimmickManager::instance_ != 0 ? fn_803EEE10(GimmickManager::instance_, gimmickId, no) : 0;
    int wait = 1;
    switch (mUnkB8) {
    case 0:
        if (((com->mFlags & 2) == 2 || (com->mFlags & 4) == 4) && chara != 0 && gimmick != 0) {
            float distance = 6.0f;
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            direction.fn_80011410(atn::RotMatrix('y', gimmick->mRotation.y));
            atn::Vector3 position = gimmick->mPosition + direction * distance;
            if ((com->mFlags & 2) == 2) {
                atn::ColliEntry entry;
                atn::Vector3 height(0.0f, 5.0f, 0.0f);
                if (lbl_8087EE98->fn_8004ED34(&entry, gimmick->mPosition + direction * 20.0f + height,
                                              gimmick->mPosition + height, 0x80000000, 0, 0)) {
                    position = entry.mPosition + direction * distance;
                }
                position.y = chara->mPosition.y;
            } else {
                position = chara->mPosition;
            }
            chara->fn_80170F20(position, 0, (float)M_PI + gimmick->mRotation.y, 3.0f);
            mUnkBC = 0;
        }
        if ((com->mFlags & 8) == 8) {
            LockPlayer();
        }
        mUnkB8++;
        // fall through
    case 1:
        if (((com->mFlags & 2) == 2 || (com->mFlags & 4) == 4) && chara != 0 && chara->mPointMove.mUnk2C == 0) {
            if (++mUnkBC < 90) {
                break;
            }
            chara->fn_80171DB0();
        }
        mUnkB8++;
        // fall through
    case 2:
        if (gimmick != 0 && com->mTrigger != 2) {
            gmk::ScriptParam param(3);
            if (com->mTrigger == 1) {
                param.mState = 5;
            }
            gimmick->ScriptTrigger(&param);
        }
        if (chara != 0 && com->mType == 1) {
            chara->fn_80161570(0x65, 0, 0, -1.0f, -1.0f);
        }
        mUnkB8++;
        // fall through
    case 3:
        if (chara != 0 && chara->mCtrlMode == 6 && chara->mUnk560 == 0x27 &&
            chara->mModel.GetMotionFrame(0) < chara->mModel.GetMotionEndFrame(0)) {
            break;
        }
        mUnkB8++;
        // fall through
    case 4:
        if (gimmick != 0) {
            if (gimmick->mState == 1 || gimmick->mState == 4) {
                wait = 0;
            }
        } else {
            wait = 0;
        }
        break;
    }
    if (wait == 0) {
        int found = 0;
        if ((com->mFlags & 1) == 1) {
            int itemId;
            int num;
            int success;
            found = Inventory::instance_->fn_80444020(com->mTreasureId, 1, -1, 0, 0, &itemId, &num, &success);
            if (found) {
                fn_803E5E64(GameUI::instance_, itemId, num, success);
            }
        } else if (treasure != 0) {
            found = 1;
            gimmick->Slot24(1, 0);
        }
        if (found) {
            atn::SE::Play(sSeNames[4], 1.0f, 0, -1);
        }
        if (treasure != 0 && treasure->mGlobalFlag > 0 && GameTask::instance_ != 0) {
            GameTask::instance_->SetGlobalFlag(treasure->mGlobalFlag, 1, 0);
        }
        if ((com->mFlags & 8) == 8) {
            UnlockPlayer();
        }
        if (chara != 0) {
            if (mUnkC0 != 0) {
                chara->mUnk54C |= 4;
            } else {
                chara->mUnk54C &= ~4;
            }
            if (mUnkC4 != 0) {
                chara->mStatus.SetCondition(0x1000, 0);
            } else {
                chara->mStatus.ClearCondition(0x1000);
            }
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803AA5E4: command 98, モデルコンストレイン
void GameEventScript::fn_803AA5E4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com098* com = static_cast<const Com098*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
    if (chara != 0 && scene != 0) {
        gs::ConstrainModel* model = scene->fn_803CC6D0(com->mModelId);
        char name[0x100];
        if (model != 0) {
            if (com->mRelease == 0) {
                memset(name, 0, sizeof(name));
                memcpy(name, com->mNodeName, sizeof(com->mNodeName));
                int nodeNo = chara->mModel.GetNodeNoByName(name, 0);
                if (nodeNo < 0) {
                    char text[0x100];
                    sprintf(text, "ConstrainModel node not found! <%s>", name);
                    atn::ErrorMessage::instance_->AddError(text);
                }
                model->mVisible = !chara->IsFreezeTask();
                model->mTask = chara;
                model->mMatrix = nodeNo < 0 ? 0 : &chara->mModel.mUnk008.mNodeMtx[nodeNo];
                model->mRotation = com->mOffset;
            } else {
                model->mVisible = 0;
                model->mTask = 0;
                model->mMatrix = 0;
            }
        } else {
            char text[0x100];
            sprintf(text, "ConstrainModel model not found! <%s>", name);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803AA82C: command 99, キャラクター読み込み
void GameEventScript::fn_803AA82C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com099* com = static_cast<const Com099*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        chara->mUnk12A9_10 = 1;
        fn_8008B978(&chara->mModel, 0);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803AA954: command 100, キャラクター解放
void GameEventScript::fn_803AA954(ExecResult& result, const gs::ScriptCommand* command) {
    const Com100* com = static_cast<const Com100*>(command);
    CharaTask* chara = fn_803AD05C(com->mCharaType, com->mCharaId);
    if (chara != 0) {
        chara->mUnk12A9_40 = 1;
        chara->mUnk12A9_10 = 0;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803AAA74: command 101, マップリンク開く
void GameEventScript::fn_803AAA74(ExecResult& result, const gs::ScriptCommand* command) {
    const Com101* com = static_cast<const Com101*>(command);
    if (GameTask::instance_ != 0) {
        fn_8036E430(GameTask::instance_, 2, com->mUnk08);
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803AAAE4: command 102, 経験値
void GameEventScript::fn_803AAAE4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com102* com = static_cast<const Com102*>(command);
    if (GameTask::instance_ != 0 && !fn_803754F0(GameTask::instance_)) {
        const CharaIdTable* table = db::GetCharaIdTableFromCharaId(com->mCharaId);
        const CharaParam* param = table != 0 ? db::GetCharaParam(table->mParamName) : 0;
        if (param != 0) {
            const ChapterTable* chapter = GameTask::instance_ != 0 ? GameTask::instance_->mChapter : 0;
            int bonus = 0;
            if (Config::instance_->mPlayer.mUnk40 != 0 && db::GetGrowthCurve(param->mUnkC8) != 0 && chapter != 0) {
                const Config::DifficultyInfo& difficulty = Config::instance_->mDifficulty[Config::instance_->mCurrentLevel];
                bonus = (int)(chapter->mUnk58 * difficulty.mLevelMul + 0.2f) + difficulty.mLevelAdd;
            }
            int exp = param->mUnk78;
            int money = param->mUnk80;
            if (GameTask::instance_ != 0 && GameTask::instance_->mChapter != 0) {
                exp = param->mUnk7C + fn_80375D0C(GameTask::instance_);
            }
            Inventory::instance_->fn_80449A18(0, exp + bonus, money, 0, 1.0f);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803AAC60: command 103, マップエリア設定
void GameEventScript::fn_803AAC60(ExecResult& result, const gs::ScriptCommand* command) {
    const Com103* com = static_cast<const Com103*>(command);
    MapTask* map = GameTask::instance_ != 0 ? GameTask::instance_->GetCurrentMap() : 0;
    if (map != 0) {
        int num = map->mAreas.size();
        if (num > 0) {
            int area = com->mArea % num;
            float speed = 1.0f;
            if (com->mFrame > 0) {
                speed /= com->mFrame;
            }
            GameTask::instance_->GetCurrentMap()->fn_804A0F58(area, com->mAlpha, speed);
        }
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803AAD58: command 104, マップ名表示
void GameEventScript::fn_803AAD58(ExecResult& result, const gs::ScriptCommand* command) {
    const Com104* com = static_cast<const Com104*>(command);
    fn_803E44C4(GameUI::instance_, (com->mFlags & 1) != 1, com->mUnk08, 45);
    result.mNext = fn_8039CCB4(com);
    result.mWait = 0;
}

// 0x803AADCC: command 105, チャプターIF開始
void GameEventScript::fn_803AADCC(ExecResult& result, const gs::ScriptCommand* command) {
    const Com105* com = static_cast<const Com105*>(command);
    result.mWait = 0;
    int chapter = GameTask::instance_ != 0 ? GameTask::instance_->mSceneNo : 0;
    if (com->mFirst <= chapter && chapter <= com->mLast) {
        result.mNext = fn_8039CCB4(com);
        return;
    }
    const gs::ScriptCommand* end = GetEnd(mUnk94);
    int depth = 0;
    const gs::ScriptCommand* next = fn_8039CCB4(com);
    while (next != end) {
        if (!next->IsSkipped()) {
            if (next->mId == 68) {
                depth++;
            } else if (next->mId == 69) {
                if (depth <= 0) {
                    break;
                }
                depth--;
            }
        }
        next = fn_8039CCB4(next);
    }
    result.mNext = next;
}

// 0x803AAF74: command 106, PICK情報設定
void GameEventScript::fn_803AAF74(ExecResult& result, const gs::ScriptCommand* command) {
    const Com106* com = static_cast<const Com106*>(command);
    int value = GetValue(com->mValueType, com->mValue);
    if (com->mType == 1 && GameUI::instance_ != 0 && value == 0) {
        fn_803E598C(GameUI::instance_, 0, 30, 0);
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803AB06C: command 107, 2D表示
void GameEventScript::fn_803AB06C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com107* com = static_cast<const Com107*>(command);
    switch (com->mType) {
    case 0:
        fn_803E598C(GameUI::instance_, 1, 0, 0);
        break;
    case 1:
        fn_803E58CC(GameUI::instance_);
        break;
    case 2:
        fn_803E598C(GameUI::instance_, 0, 0, 0);
        break;
    case 3:
        fn_803E58E4(GameUI::instance_);
        break;
    case 4:
        fn_803DF5B4(GameUI::instance_);
        break;
    }
    result.mWait = 0;
    result.mNext = fn_8039CCB4(com);
}

// 0x803AB144: command 108, キャラクター選択
void GameEventScript::fn_803AB144(ExecResult& result, const gs::ScriptCommand* command) {
    const Com108* com = static_cast<const Com108*>(command);
    fn_8036E994(GameTask::instance_, com->mUnk08, com->mUnk0C, com->mUnk10);
    result.mWait = 1;
    result.mNext = fn_8039CCB4(com);
}

// 0x803AB1B0: command 108, wait
void GameEventScript::fn_803AB1B0(ExecResult& result, const gs::ScriptCommand* command) {
    int wait = 1;
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 != 5) {
        wait = 0;
    }
    result.mNext = fn_8039CCB4(command);
    result.mWait = wait;
}

// 0x803AB1F4: command 109, セーブ画面開く
void GameEventScript::fn_803AB1F4(ExecResult& result, const gs::ScriptCommand* command) {
    const Com109* com = static_cast<const Com109*>(command);
    GameTask::instance_->SetGlobalFlag(0x391, com->mUnk14, 0);
    fn_8036E92C(GameTask::instance_, 1);
    result.mWait = 1;
    result.mNext = fn_8039CCB4(com);
}

// 0x803AB26C: command 109, wait
void GameEventScript::fn_803AB26C(ExecResult& result, const gs::ScriptCommand* command) {
    const Com109* com = static_cast<const Com109*>(command);
    int wait = 1;
    if (lbl_8087F068 == 0) {
        if (lbl_8087D990 >= 0) {
            fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, 1);
        } else {
            fn_8039BF04(com->mFlagType, com->mFlagIndex, OPERATOR_SET, 0, 0);
        }
        GameTask::instance_->SetGlobalFlag(0x391, 0, 0);
        wait = 0;
    }
    result.mNext = fn_8039CCB4(com);
    result.mWait = wait;
}

// 0x803AB328: command 110, 街に戻る
void GameEventScript::fn_803AB328(ExecResult& result, const gs::ScriptCommand* command) {
    fn_80371164(GameTask::instance_);
    result.mWait = 1;
    result.mNext = 0;
}

// 0x803AB368: command 110, wait
void GameEventScript::fn_803AB368(ExecResult& result, const gs::ScriptCommand* command) {
    result.mNext = 0;
    result.mWait = 1;
}

// 0x803AB37C
void GameEventScript::fn_803AB37C(const CharaTask* chara) {
    for (unsigned int i = 0; i < mPointMoves.size(); i++) {
        if (mPointMoves[i].mChara == chara) {
            mPointMoves.erase(mPointMoves.begin() + i);
            break;
        }
    }
}

// 0x803AB428
void GameEventScript::fn_803AB428(const atn::SimpleArray<EventScriptState>& states) {
    for (unsigned int i = 0; i < states.size(); i++) {
        const EventScriptState& state = states[i];
        if (state.mUnk10 != state.mUnk14) {
            char text[0x100];
            char change[0x100];
            if (state.mUnk10 == -1) {
                sprintf(change, "START Page%d\0", state.mUnk14 + 1);
            } else if (state.mUnk14 == -1) {
                sprintf(change, "END\0");
            } else {
                sprintf(change, "Page%d -> %d", state.mUnk10 + 1, state.mUnk14 + 1);
            }
            sprintf(text, "%d,%s,%d,ページ切り替え,%s,\0", mUnkB0, sTriggerNames[state.mUnk04], state.mUnk08, change);
            mLog.push_back(std::string(text));
        }
    }
}

// 0x803AB96C
void GameEventScript::fn_803AB96C(int isGlobal, int index, int oldValue, int newValue) {
    if (mUnk37C != 0) {
        char text[0x100];
        sprintf(text, "%d,None,0,外部からフラグ変更,None,None,%s%d = %d,%s%d: %d -> %d,\0", mUnkB0,
                sFlagTypeNames[isGlobal], index, newValue, sFlagTypeNames[isGlobal], index, oldValue, newValue);
        mLog.push_back(std::string(text));
    }
}

// 0x803ABE54
bool fn_803ABE54(const atn::Vector3& start, const atn::Vector3& end, float radius) {
    atn::ColliSegment line;
    line.mStart = start;
    line.mEnd = end;
    float length = GetDistance(line.mEnd, line.mStart);
    if (!(atn::fn_80011220(length) < FLT_EPSILON)) {
        line.mEnd -= line.mStart;
        line.mEnd.fn_800F7FF0();
        line.mEnd *= length - radius;
        line.mEnd += line.mStart;
    }
    if (length > 1.5f * radius &&
        atn::ColliList::GetInstance()->fn_8004ECC0(0, line.mStart, line.mEnd, 0x80000010, 0, 0) == 0) {
        return true;
    }
    return false;
}

// 0x803ABFD4
bool GameEventScript::fn_803ABFD4(const CharaTask* chara) {
    for (unsigned int i = 0; i < mPointMoves.size(); i++) {
        if (mPointMoves[i].mChara == chara) {
            mPointMoves.erase(mPointMoves.begin() + i);
            return true;
        }
    }
    return false;
}

// 0x803AC088
int GameEventScript::fn_803AC088() {
    PlayerTask* player;
    if (PlayerManager::instance_ == 0 || (player = PlayerManager::instance_->GetHead()) == 0 ||
        GameTask::instance_ == 0 || !GameTask::instance_->IsQueriedTask()) {
        return 0;
    }
    // While he crouches, as high as his head is when he stands.
    atn::Vector3 position = player->mColliCapsule.GetEnd();
    if (player->mCtrlMode == 1 && GameTask::instance_->mCamera.mMode == 0) {
        position = player->mColliCapsule.GetStart() + atn::Vector3(0.0f, player->mUnk5B4, 0.0f);
    }
    float length = 500.0f;
    int count = CountCharas(mScene->mUnk80, mNpcs, TRIGGER_NPC, player, position, 0x10, length);
    count += CountCharas(mScene->mUnk88, mEnemies, TRIGGER_ENEMY, player, position, 0x10, length);
    count += CountCharas(mScene->mUnk90, mFriends, TRIGGER_FRIEND, player, position, 0x10, length);
    count += CountPlaces(mScene->mUnkEC, mSpheres, player, position, 0x10, length);
    return count;
}

// 0x803AC230
int GameEventScript::fn_803AC230() {
    PlayerTask* player;
    if (PlayerManager::instance_ == 0 || (player = PlayerManager::instance_->GetHead()) == 0 ||
        GameTask::instance_ == 0 || !GameTask::instance_->IsQueriedTask()) {
        return 0;
    }
    // While he crouches, as high as his head is when he stands.
    atn::Vector3 position = player->mColliCapsule.GetEnd();
    if (player->mCtrlMode == 1 && GameTask::instance_->mCamera.mMode == 0) {
        position = player->mColliCapsule.GetStart() + atn::Vector3(0.0f, player->mUnk5B4, 0.0f);
    }
    float length = 500.0f;
    int count = CountCharas(mScene->mUnk80, mNpcs, TRIGGER_NPC, player, position, 0x30, length);
    count += CountCharas(mScene->mUnk88, mEnemies, TRIGGER_ENEMY, player, position, 0x30, length);
    count += CountCharas(mScene->mUnk90, mFriends, TRIGGER_FRIEND, player, position, 0x30, length);
    count += CountPlaces(mScene->mUnkEC, mSpheres, player, position, 0x30, length);
    return count;
}

// 0x803AC3D8
bool GameEventScript::fn_803AC3D8(const CharaTask* chara, atn::ColliSegment* result, int checkTime, float length) {
    GameCamera* camera = &GameTask::instance_->mCamera;
    atn::ColliSegment line;
    line.mStart = camera->mCamera.GetPosition();
    line.mEnd = camera->mCamera.GetTarget();
    line.mEnd -= line.mStart;
    NormalizeSafe(line.mEnd);
    line.mEnd *= length;
    line.mEnd += line.mStart;
    atn::ColliCapsuleShape shape = chara->mColliCapsule.mShape;
    bool isLookedAt = false;
    if (atn::fn_80051BC4(line, shape) && fn_803ABE54(line.mStart, shape.mEnd, shape.mRadius) && IsLookKey(checkTime)) {
        isLookedAt = true;
    }
    if (result != 0) {
        *result = line;
    }
    return isLookedAt;
}

// 0x803AC708
bool GameEventScript::fn_803AC708() {
    const atn::Camera& camera = atn::RenderManager::instance_->mCamera;
    atn::Vector3 start = camera.GetPosition();
    atn::Vector3 direction = (camera.GetTarget() - camera.GetPosition()).GetNormalize();
    atn::ColliSegment line;
    line.mStart = start;
    line.mEnd = start + direction * 80.0f;
    GameScene* scene = mScene;
    for (unsigned int i = 0; i < scene->mUnkEC.size(); i++) {
        const gs::EventSphere& place = scene->mUnkEC[i];
        int no = place.mParent >= 0 ? place.mParent : i;
        const EventPageInfo& info = mSpheres[no];
        if (info.mPage >= 0) {
            const gs::EventScript* page = fn_8039CC24(scene->mUnkEC[no].mPages[info.mPage]);
            if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_LOOK_LONG && (page->mUnkB8 & 8) == 8) {
                atn::Sphere sphere;
                sphere.mCenter = place.mPosition;
                sphere.mRadius = place.mRadius;
                if (atn::fn_80051B70(line, sphere)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x803AC978
bool GameEventScript::fn_803AC978(const CharaTask* chara) {
    if (chara == 0) {
        return false;
    }
    if (chara->IsUnkF()) {
        for (unsigned int i = 0; i < mScene->mUnk80.size(); i++) {
            const gs::NpcSetPoint& point = mScene->mUnk80[i];
            if (point.mId == chara->mUnk58) {
                int no = mNpcs[i].mPage;
                if (no >= 0 && no < (int)point.mPages.size()) {
                    const gs::EventScript* page = fn_8039CC24(point.mPages[no]);
                    if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_LOOK_LONG) {
                        return true;
                    }
                }
                break;
            }
        }
    }
    if (chara->IsUnkG()) {
        for (unsigned int i = 0; i < mScene->mUnk88.size(); i++) {
            const gs::NpcSetPoint& point = mScene->mUnk88[i];
            if (point.mId == chara->mUnk58) {
                int no = mEnemies[i].mPage;
                if (no >= 0 && no < (int)point.mPages.size()) {
                    const gs::EventScript* page = fn_8039CC24(point.mPages[no]);
                    if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_LOOK_LONG) {
                        return true;
                    }
                }
                break;
            }
        }
    }
    if (chara->IsUnkL()) {
        for (unsigned int i = 0; i < mScene->mUnk90.size(); i++) {
            const gs::NpcSetPoint& point = mScene->mUnk90[i];
            if (point.mId == chara->mUnk58) {
                int no = mFriends[i].mPage;
                if (no >= 0 && no < (int)point.mPages.size()) {
                    const gs::EventScript* page = fn_8039CC24(point.mPages[no]);
                    if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_LOOK_LONG) {
                        return true;
                    }
                }
                break;
            }
        }
    }
    return false;
}

// 0x803ACD08
void GameEventScript::fn_803ACD08() {
    if (mUnkE8 > 0) {
        fn_8047F580(Event::Manager::s_Instance);
        mUnkE8 = 0;
        mUnkEC = 0;
    }
}

// 0x803ACD50
bool GameEventScript::fn_803ACD50(int id) {
    const gs::EventScript* page = fn_8039CC24(id);
    if (page != 0) {
        for (int i = 0; i < page->mConditionCount; i++) {
            if (page->mConditions[i].mType == -2) {
                return true;
            }
        }
    }
    return false;
}

// 0x803ACE18
bool GameEventScript::fn_803ACE18(int index, const atn::Sphere& sphere, int linked) {
    bool result = false;
    const gs::EventBox& box = mScene->mUnkE4[index];
    if (linked != 0) {
        int no = box.mParent >= 0 ? box.mParent : index;
        for (unsigned int i = 0; i < mUnk144[no].size() && !result; i++) {
            result = fn_803ACE18(mUnk144[no][i], sphere, 0);
        }
    } else {
        atn::ColliBoxBound bound;
        bound.mHalfSize = box.mSize;
        bound.mMatrix = atn::TransMatrix(box.mPosition);
        bound.mMatrix.fn_80149624(box.mRotationY);
        result = atn::fn_80051CD8(sphere, bound);
    }
    return result;
}

// 0x803ACF88
bool GameEventScript::fn_803ACF88(int index, const atn::Sphere& sphere, int linked) {
    bool result = false;
    const gs::EventSphere& place = mScene->mUnkEC[index];
    if (linked != 0) {
        int no = place.mParent >= 0 ? place.mParent : index;
        for (unsigned int i = 0; i < mUnk14C[no].size() && !result; i++) {
            result = fn_803ACF88(mUnk14C[no][i], sphere, 0);
        }
    } else {
        atn::Sphere other;
        other.mCenter = place.mPosition;
        other.mRadius = place.mRadius;
        result = atn::fn_80051A88(sphere, other);
    }
    return result;
}

// 0x803AD05C
CharaTask* GameEventScript::fn_803AD05C(int type, int id) {
    CharaTask* chara = 0;
    switch (type) {
    case 0:
        chara = GetLeader();
        break;
    case 1:
        chara = NpcManager::instance_->FindByField58(id);
        if (TownTask::instance_ != 0 && chara != 0 && chara->IsDeletedTask()) {
            chara = 0;
        }
        break;
    case 2:
        chara = EnemyManager::instance_->FindByField58(id);
        break;
    case 3:
        chara = PlayerManager::instance_->FindByField58(id);
        break;
    }
    return chara;
}

// 0x803AE1D4
template <typename Manager>
void GameEventScript::ShowMarks(Manager* manager, const atn::SimpleArray<gs::NpcSetPoint>& points,
                                atn::SimpleArray<EventPageInfo>& infos, int type) {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    for (unsigned int i = 0; i < points.size(); i++) {
        const gs::NpcSetPoint& point = points[i];
        if (infos[i].mPage >= 0) {
            CharaTask* chara = FindCharaById(manager, point.mId);
            if (chara != 0 && !chara->IsFreezeTask()) {
                const gs::EventScript* page = fn_8039CC24(point.mPages[infos[i].mPage]);
                if (page != 0 && (mUnk8C == 0 || page->mTrigger != gs::EventScript::TRIGGER_KEY)) {
                    atn::Vector3 direction = chara->mPosition - player->mPosition;
                    float distance = NormalizeIfNotZero(direction);
                    bool isNear = distance < 170.0f * 170.0f;
                    if (isNear && !IsKeyDisabled() &&
                        (CanAct(player) || page->mTrigger != gs::EventScript::TRIGGER_KEY)) {
                        EventMark mark;
                        if (page->mUnkC8 <= 0) {
                            if (page->mTrigger != gs::EventScript::TRIGGER_KEY) {
                                continue;
                            }
                            mark.mKind = 0;
                        } else {
                            mark.mKind = page->mUnkC8;
                        }
                        const atn::Model& model = chara->mModel;
                        const atn::Matrix3x4* node = model.GetNodeMatrix("head");
                        if (node != 0) {
                            mark.mPosition = atn::GetTranslation(*node) + atn::Vector3(0.0f, 5.0f, 0.0f);
                        } else {
                            mark.mPosition = chara->mPosition + atn::Vector3(0.0f, 15.0f, 0.0f);
                        }
                        if (page->mUnkC8 == 2) {
                            mark.mIsNearest = chara->mStatus.mHP == 0.0f;
                        } else {
                            mark.mIsNearest = mUnkF4 == &infos[i];
                        }
                        mark.mIsFar = !(distance < 150.0f * 150.0f);
                        mark.mAlpha = (GetDistance(player->mPosition, mark.mPosition) - 30.0f) / 120.0f;
                        mark.mAlpha = 1.0f - CLAMP_RATE(mark.mAlpha);
                        mark.mChara = chara;
                        fn_803E3C78(GameUI::instance_, &mark);
                    }
                }
            }
        }
    }
}

// 0x803AE718
template <typename T>
int GameEventScript::CountPlaces(const atn::SimpleArray<T>& places, atn::SimpleArray<EventPageInfo>& infos,
                                 PlayerTask* player, const atn::Vector3& position, int ignore, float length) {
    int count = 0;
    for (unsigned int i = 0; i < places.size(); i++) {
        const T& place = places[i];
        int no = place.mParent >= 0 ? place.mParent : i;
        const EventPageInfo& info = infos[no];
        if (info.mPage >= 0) {
            const gs::EventScript* page = fn_8039CC24(places[no].mPages[info.mPage]);
            if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_LOOK_MARK && !(page->mUnkB8 & ignore)) {
                atn::Vector3 direction = place.mPosition - position;
                float distance = NormalizeIfNotZero(direction);
                if (distance < length * length) {
                    float offset = 5.0f;
                    if (player != 0 && !player->mUnk12A4_80) {
                        offset = 2.0f;
                    }
                    atn::Vector3 start = position + direction * offset;
                    atn::Vector3 end = place.mPosition - direction * place.mRadius * 1.2f;
                    if (atn::ColliList::GetInstance()->fn_8004ECC0(0, start, end, 0x80000010, 0, 0) == 0 ||
                        (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xCE) != 0)) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}

// 0x803AEA24
template <typename T>
int GameEventScript::CountCharas(const atn::SimpleArray<T>& points, atn::SimpleArray<EventPageInfo>& infos, int type,
                                 PlayerTask* player, const atn::Vector3& position, int ignore, float length) {
    int count = 0;
    for (unsigned int i = 0; i < points.size(); i++) {
        const T& point = points[i];
        if (infos[i].mPage >= 0) {
            const gs::EventScript* page = fn_8039CC24(point.mPages[infos[i].mPage]);
            if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_LOOK_MARK && !(page->mUnkB8 & ignore)) {
                CharaTask* chara = FindCharaOfType(type, point.mId);
                if (chara != 0 && chara->IsUnkB() && !chara->IsUnkC()) {
                    atn::Vector3 end = chara->mColliCapsule.GetEnd();
                    if ((end - position).GetSquareLength() < length * length &&
                        (atn::ColliList::GetInstance()->fn_8004ECC0(0, position, end, 0x80000010, 0, 0) == 0 ||
                         (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xCE) != 0))) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}

// 0x803AF49C
template <typename Manager>
void GameEventScript::FindKeyPage(Manager* manager, const atn::SimpleArray<gs::NpcSetPoint>& points,
                                  atn::SimpleArray<EventPageInfo>& infos, int type) {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Vector3 playerDirection = GetLookDirection(player);
    for (unsigned int i = 0; i < points.size(); i++) {
        const gs::NpcSetPoint& point = points[i];
        if (infos[i].mPage >= 0) {
            infos[i].mFlags &= ~EventPageInfo::FLAG_KEY;
            CharaTask* chara = FindChara(manager, point);
            if (chara != 0 && !chara->IsLoading() && !chara->IsFreezeTask()) {
                const gs::EventScript* page = fn_8039CC24(point.mPages[infos[i].mPage]);
                if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_KEY) {
                    atn::Vector3 direction = chara->mPosition - player->mPosition;
                    float distance = NormalizeSafe(direction);
                    bool canStart = false;
                    if (distance < 400.0f && direction.fn_801A03E8(playerDirection) > 0.1f) {
                        canStart = true;
                    }
                    if (canStart && CanAct(player) && !IsKeyDisabled()) {
                        infos[i].mFlags |= EventPageInfo::FLAG_KEY;
                        infos[i].mLength = distance;
                        if (mUnkF4 == 0 || distance < mUnkF4->mLength) {
                            mUnkF4 = &infos[i];
                        }
                    }
                }
            }
        }
    }
}

// 0x803B17C4
template <typename Manager>
void GameEventScript::StartPages(Manager* manager, const atn::SimpleArray<gs::NpcSetPoint>& points,
                                 atn::SimpleArray<EventPageInfo>& infos, int type) {
    mUnk98 = 0;
    mUnk9C = type;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Vector3 playerDirection = GetLookDirection(player);
    GameUI::Unk764 help;
    if (mUnkF8 <= 0) {
        // The characters that the camera points at; the nearest one counts.
        atn::static_vector<LookPage, 8> pages;
        for (unsigned int i = 0; i < points.size(); i++) {
            const gs::NpcSetPoint& point = points[i];
            if (infos[i].mPage >= 0) {
                CharaTask* chara = FindChara(manager, point);
                if (chara != 0 && !chara->IsLoading() && !chara->IsFreezeTask()) {
                    const gs::EventScript* page = fn_8039CC24(point.mPages[infos[i].mPage]);
                    if (page != 0 && page->mTrigger == gs::EventScript::TRIGGER_LOOK_LONG &&
                        CanLook(&GameTask::instance_->mCamera)) {
                        atn::ColliSegment line;
                        if (fn_803AC3D8(chara, &line, 1, 80.0f)) {
                            pages.push_back(LookPage(page->mId, chara));
                        }
                        if (pages.full()) {
                            break;
                        }
                    }
                }
            }
        }
        if (pages.size() != 0) {
            if (pages.size() > 1) {
                GameTask* game = GameTask::instance_;
                float min = 1e16f;
                for (unsigned int i = 0; i < pages.size(); i++) {
                    float distance =
                        (game->mCamera.mCamera.GetPosition() - pages[i].mChara->mPosition).GetSquareLength();
                    if (distance < min) {
                        min = distance;
                        mUnkF8 = pages[i].mPage;
                    }
                }
            } else {
                mUnkF8 = pages[0].mPage;
            }
        }
    }
    for (unsigned int i = 0; i < points.size(); i++) {
        const gs::NpcSetPoint& point = points[i];
        bool end = false;
        mUnkA0 = point.mId;
        if (infos[i].mPage >= 0) {
            mUnkA4 = infos[i].mPage;
            CharaTask* chara = FindChara(manager, point);
            if (chara == 0) {
                infos[i].mFlags &= ~EventPageInfo::FLAG_UNK2;
                continue;
            }
            if (!chara->IsLoading() && !chara->IsFreezeTask()) {
                const gs::EventScript* page = fn_8039CC24(point.mPages[infos[i].mPage]);
                if (page != 0) {
                    atn::Vector3 direction = chara->mPosition - player->mPosition;
                    float distance = NormalizeSafe(direction);
                    bool start = false;
                    bool isNear;
                    switch (page->mTrigger) {
                case gs::EventScript::TRIGGER_KEY:
                    if ((infos[i].mFlags & EventPageInfo::FLAG_KEY) == EventPageInfo::FLAG_KEY && mUnkF4 == &infos[i] &&
                        (chara->mCtrlMode != 6 || chara->mUnk560 != 0x44)) {
                        help.mUnk14 = 1;
                        help.mUnk00 = 6;
                        switch (page->mUnkC4) {
                        case 1:
                            help.mUnk04 = 1;
                            break;
                        case 2:
                            help.mUnk04 = 6;
                            break;
                        case 3:
                            help.mUnk04 = 7;
                            break;
                        case 4:
                            help.mUnk04 = 8;
                            break;
                        case 5:
                            help.mUnk04 = 9;
                            break;
                        case 6:
                            help.mUnk04 = 2;
                            break;
                        case 7:
                            help.mUnk04 = 10;
                            break;
                        case 8:
                            help.mUnk04 = 11;
                            break;
                        case 9:
                            help.mUnk04 = 18;
                            break;
                        case 10:
                            help.mUnk04 = 21;
                            break;
                        case 11:
                            help.mUnk04 = 22;
                            break;
                        default:
                            help.mUnk04 = 2;
                            break;
                        }
                        GameUI::instance_->mUnk764 = help;
                        if (IsKeyPressed()) {
                            mUnkE0 = 36;
                            start = true;
                            if (GameUI::instance_ != 0) {
                                fn_803E3384(GameUI::instance_);
                            }
                        }
                    }
                    break;
                case gs::EventScript::TRIGGER_ENTER:
                    isNear = distance < 100.0f;
                    if (isNear) {
                        if ((infos[i].mFlags & EventPageInfo::FLAG_ENTERED) != EventPageInfo::FLAG_ENTERED) {
                            start = true;
                        }
                        infos[i].mFlags |= EventPageInfo::FLAG_ENTERED;
                    } else {
                        infos[i].mFlags &= ~EventPageInfo::FLAG_ENTERED;
                    }
                    break;
                case gs::EventScript::TRIGGER_LEAVE:
                    isNear = distance < 100.0f;
                    if (isNear) {
                        infos[i].mFlags |= EventPageInfo::FLAG_INSIDE;
                    } else {
                        if ((infos[i].mFlags & EventPageInfo::FLAG_INSIDE) == EventPageInfo::FLAG_INSIDE) {
                            start = true;
                        }
                        infos[i].mFlags &= ~EventPageInfo::FLAG_INSIDE;
                    }
                    break;
                    case gs::EventScript::TRIGGER_OUTSIDE:
                        isNear = distance < 100.0f;
                        if (!isNear) {
                            start = true;
                        }
                        break;
                case gs::EventScript::TRIGGER_AUTO:
                    start = true;
                    break;
                    case gs::EventScript::TRIGGER_LOOK: {
                        atn::ColliSegment line;
                        if (CanLook(&GameTask::instance_->mCamera) && fn_803AC3D8(chara, &line, 1, 80.0f)) {
                            start = true;
                        }
                        break;
                    }
                    case gs::EventScript::TRIGGER_LOOK_LONG:
                        if (mUnkF8 == page->mId) {
                            if (mUnkD4 != page->mId) {
                                mUnkD8 = 0;
                            }
                            mUnkD4 = page->mId;
                            mUnkD8++;
                            if (mUnkD8 > sWaitTimes[GameTask::instance_->GetGlobalFlag(0x121)]) {
                                mUnkD8 = 0;
                                start = true;
                                fn_803935FC(5, 1.0f);
                            }
                        }
                        break;
                    case gs::EventScript::TRIGGER_LOOK_MARK: {
                        GameCamera* camera = &GameTask::instance_->mCamera;
                        if (CanLook(camera)) {
                            atn::ColliSegment line;
                            bool isLockOn = fn_803AC3D8(chara, &line, 1, 1200.0f);
                            atn::ColliCapsuleShape shape = chara->mColliCapsule.mShape;
                            float distance = GetDistance(shape.mEnd, camera->mCamera.GetPosition());
                            atn::Vector3 corner0(-shape.mRadius, -shape.mRadius, 0.0f);
                            atn::Vector3 corner1(shape.mRadius, shape.mRadius, 0.0f);
                            atn::Matrix3x4 matrix = atn::GetRotationMatrix(camera->mCamera.mInverseViewMtx);
                            corner0.fn_80011410(matrix);
                            corner1.fn_80011410(matrix);
                            atn::Vector3 screen0 = shape.mStart + corner0;
                            screen0 = atn::RenderManager::instance_->GetScreenPosition(screen0);
                            atn::Vector3 screen1 = shape.mEnd + corner1;
                            screen1 = atn::RenderManager::instance_->GetScreenPosition(screen1);
                            atn::Vector2 center(0.5f * (screen0.x + screen1.x), 0.5f * (screen0.y + screen1.y));
                            atn::Vector2 size(0.5f * (float)__fabs(screen0.x - screen1.x),
                                              0.5f * (float)__fabs(screen0.y - screen1.y));
                            size.x += 12.0f;
                            size.y += 12.0f;
                            if (isLockOn) {
                                fn_803E6ADC(GameUI::instance_, shape.mStart + corner0, shape.mEnd + corner1);
                                start = true;
                                camera->fn_8037F690((shape.mStart + shape.mEnd) * 0.5f);
                                fn_803935FC(5, 1.0f);
                            }
                            if (!isLockOn && distance < 1200.0f) {
                                if (fn_803ABE54(line.mStart, shape.mEnd, shape.mRadius) || (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xCE) != 0)) {
                                    atn::Vector3 screen(center.x, center.y, screen0.z);
                                    fn_803E3050(GameUI::instance_, (shape.mStart + shape.mEnd) * 0.5f, screen, size,
                                                distance);
                                }
                            }
                        }
                        break;
                    }
                    }
                    if (start) {
                        mUnk98 = chara;
                        for (int j = 0; j < page->mConditionCount; j++) {
                            if (page->mConditions[j].mType < 0) {
                                mUnk138[page->mId] = true;
                                break;
                            }
                        }
                        if (!fn_8039CF8C(page, page->GetCommands())) {
                            mUnk8C = 1;
                            end = true;
                        }
                    }
                }
                if (mUnk8C != 0) {
                    end = true;
                }
            }
        }
        if (end) {
            break;
        }
    }
}
