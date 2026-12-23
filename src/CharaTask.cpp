#include "CharaTask.h"

#include <algorithm>
#include <boost/tokenizer.hpp>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "CharaTaskUnk680.h"
#include "AIManager.h"
#include "Arms.h"
#include "BattleCharaTask.h"
#include "BattleTask.h"
#include "ChaseManager.h"
#include "ChaserNpc.h"
#include "ColliAttrManager.h"
#include "Config.h"
#include "CrowdManager.h"
#include "EnemyManager.h"
#include "EnemyQuarkStand.h"
#include "EnemyTask.h"
#include "EquipItemData.h"
#include "EventHookList.h"
#include "GameEventScript.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "Inventory.h"
#include "MapManager.h"
#include "MapPartsArea.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "Random.h"
#include "SetConfig.h"
#include "SkillEffect.h"
#include "SkillEffectManager.h"
#include "TacView.h"
#include "TownTask.h"
#include "Event/Manager.h"
#include "MP/Manager2.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/ErrorMessage.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/ModelChunk.h"
#include "atn/ModelMaterialSet.h"
#include "atn/Motion.h"
#include "atn/MotionBuffer.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/Scene.h"
#include "atn/StringUtil.h"
#include "atn/static_string.h"
#include "chr/ControlAppear.h"
#include "chr/ControlAttack.h"
#include "chr/ControlAttractHateCharge.h"
#include "chr/ControlBase.h"
#include "chr/ControlCannon.h"
#include "chr/ControlCaught.h"
#include "chr/ControlCdn.h"
#include "chr/ControlCharge.h"
#include "chr/ControlChase.h"
#include "chr/ControlCliffhang.h"
#include "chr/ControlDamage.h"
#include "chr/ControlDetect.h"
#include "chr/ControlDive.h"
#include "chr/ControlDrag.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlGmk.h"
#include "chr/ControlGrapple.h"
#include "chr/ControlInteraction.h"
#include "chr/ControlLadder.h"
#include "chr/ControlLookAround.h"
#include "chr/ControlMagic.h"
#include "chr/ControlMountle.h"
#include "chr/ControlOneMotion.h"
#include "chr/ControlPushed.h"
#include "chr/ControlRide.h"
#include "chr/ControlShoot.h"
#include "chr/ControlSitting.h"
#include "chr/ControlStagger.h"
#include "chr/ControlStickByQuark.h"
#include "chr/ControlTurnQuadruped.h"
#include "chr/ControlUseSkill.h"
#include "chr/ControlWall.h"
#include "db/CharaParam.h"
#include "db/MapTable.h"
#include "db/Skill.h"
#include "gmk/Cannonball.h"
#include "gmk/Ocean.h"
#include "gmk/ScriptParam.h"
#include "gmk/WaitObject.h"

// sizeof 0x90 (0x80135FF4). Its real name is not known.
struct CharaTask::Unk1394 {
    explicit Unk1394(CharaTask* owner);  // 0x80135284
    ~Unk1394();                          // 0x801352F8

    void fn_80135338(const atn::Vector3& a, const atn::Vector3& b);  // copies its arguments
    void fn_8013537C();                                              // empty
    void fn_80135380();                                              // empty

    CharaTask* mOwner;           // +0x00
    unsigned char mUnk04[0x8C];  // +0x04, unknown
};

// Callback for the nodes of the model. (The original is boost::bind(&CharaTask::fn_80148CC4, chara, _1, _2, _3);
// our boost/bind.hpp has no placeholders yet.)
struct NodeCallback {
    explicit NodeCallback(CharaTask* chara) : mChara(chara) {}

    void operator()(atn::Matrix3x4* matrix, const atn::NodeChunk& node, const atn::ModelNodeCallbackContext& context) const {
        mChara->fn_80148CC4(matrix, node, context);
    }

    CharaTask* mChara;  // +0x00
};

// Factors for what a skill does, argument of fn_8003EA3C, sizeof 0x18. The name is descriptive.
struct SkillOption {
    SkillOption(int a = 1) : mUnk00(a), mUnk04(1.0f), mUnk08(1.0f), mUnk0C(0), mUnk10(1.0f), mUnk14(0) {}

    int mUnk00;    // +0x00
    float mUnk04;  // +0x04
    float mUnk08;  // +0x08
    int mUnk0C;    // +0x0C
    float mUnk10;  // +0x10
    int mUnk14;    // +0x14
};

// Argument of the event 14, sizeof 0x24. The name is descriptive.
struct DamageEvent {
    DamageEvent() {}  // 0x80151218

    int mUnk00;               // +0x00
    atn::Vector3 mDirection;  // +0x04
    atn::Vector3 mUnk10;      // +0x10
    int mUnk1C;               // +0x1C
    unsigned int mFlags;      // +0x20
};

namespace MP {

// Piece of armor of a player, sizeof 0x314 (0x804EB654). The name is descriptive.
struct ArmorInfo {
    int mNumber;                      // +0x000, EquipParam::mNumber, or -1
    unsigned short mUnk004_8000 : 1;  // +0x004, has it colours
    unsigned short mUnk004_4000 : 1;
    unsigned short mUnk004_Rest : 14;
    unsigned char mUnk006[0x46];      // +0x006, unknown
    Inventory::Unk8450::Unk00C mUnk04C;  // +0x04C, colours
};

}  // namespace MP

extern const atn::Matrix3x4 lbl_807C7060;  // identity

static const char* const sSoundNames[10] = {
    "SE_BTCOM_027", "SE_BTCOM_029", "SE_BTCOM_028", "SE_BTCOM_012", "SE_BTCOM_008",
    "SE_BTCOM_015", "SE_MB004_002", "SE_BTCOM_095", "SE_UI001_111", "SE_UI001_112",
};

// Methods of atn::Model and atn::ModelBase that are not in their headers yet.
extern "C" {
atn::ModelNodeVariation fn_80089EE4(atn::CsvTab* csv);  // reads one from a line of the file
void fn_80091CFC(atn::ModelBase* model, const char* node);
void fn_80092EC8(atn::ModelBase* model, const char* name);  // model of the shadow
void fn_80092F90(atn::ModelBase* model);                    // drops the levels of detail
void fn_80093014(atn::ModelBase* model, int a);
void fn_80093D98(atn::ModelBase* model, const char* material, int visible);
void fn_80093F1C(atn::ModelBase* model, const char* node, const atn::Vector3& a, const atn::Vector3& b, const atn::Vector3& c, unsigned int d);
void fn_80093F58(atn::ModelBase* model, const atn::ModelNodeVariation* variation);
void fn_80094778(atn::ModelBase* model, const char* node);  // removes the variation of the node
void fn_80094958(atn::ModelBase* model, const char* material, const atn::Color& a, const atn::Color& b, const atn::Color& c);
void fn_80094E2C(atn::ModelBase* model, int a);
void fn_80095D44(atn::ModelBase* model, int a, int b);
void fn_80095F10(atn::ModelBase* model, const atn::ModelBase::Unk208* param);
void fn_800973C0(atn::Model* model, atn::CsvTab* csv);      // creates a PBone from a line of the file
void fn_80097510(atn::Model* model);
int fn_80097E80(atn::Model* model, int a);  // updates the motions; have the nodes changed
void fn_80099E9C(atn::Model* model, const char* node, const char* name, float offset);
}

extern "C" {
float fn_8010CA3C(BattleTask* task, const CharaTask* chara, float speed);
int fn_8010CD3C(BattleTask* task, int kind, const CharaTask* chara, const CharaTask* attacker);
void fn_8010CF28(BattleTask* task, int kind, CharaTask* chara, CharaTask* attacker);
void fn_8010C00C(BattleTask* task, CharaTask* chara);
void fn_8012AD20(CharaSightControl* sight, atn::MindowsFolder* folder);
void fn_803E2110(GameUI* ui, int a, const CharaTask* chara);
// Calculates what a skill does to a character.
int fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int a, int b);
int fn_80041A28(int a, const CharaTask* chara, const CharaTask* attacker);
int fn_8004D314(atn::ColliList* list, atn::Vector3* hit, const atn::Vector3& start, const atn::Vector3& move, float radius,
                unsigned int mask, const atn::ColliBase* ignore, int flag);
extern const SkillOption lbl_807C6B90;  // default options
float fn_801279E8(const CharaPointMove* move);                              // distance to the destination
int fn_8012A288(CharaSightControl* sight, atn::Matrix3x4* matrix, const atn::NodeChunk* node);
void fn_8012E540(CharaStatus* status);
int fn_8012476C(ConfigKeyInput* input, int key);
void fn_8007A7BC(atn::LipSyncControl* control, atn::ModelBase* model);
void fn_8009076C(atn::ModelBase* model, const atn::Matrix3x4* matrix);  // moves the node matrices with the model
void fn_80092A4C(atn::ModelBase* model);                                 // chooses the level of detail
void fn_8009757C(atn::Model* model);
void fn_80098698(atn::Model* model);                                     // only advances the motions
void fn_8012111C(CharaMotionCommand* command);
bool fn_802185FC(const char* name);
void fn_8010A4A8(BattleTask* task, const CharaTask* chara);
bool fn_8021BE98(wchar_t* text, const db::wp::SP* sp);                   // text of a special ability
class Unk80418318* fn_80418318();                                        // the one object of an unknown class, or 0
atn::Vector3 fn_804188A0(const Unk80418318* object, atn::Vector3 position);
atn::Sphere fn_80094F98(const atn::ModelBase* model);
atn::Scene* fn_800C122C(atn::RenderManager* manager, atn::Sphere sphere);
bool fn_80481654(Event::Manager* manager);
void fn_800FC410(BattleTask* task, CharaTask* attacker, CharaTask* target, int a, const db::Skill* skill, int id, int time);
int fn_8013539C();
void fn_8023A098(atn::EffectManager* manager, const atn::Task* owner, int group, unsigned int flags);
void fn_8011D424(CharaFaceControl* face, atn::Model* model);
int fn_8020EE8C(const char* text);                                 // category of a piece of equipment
void fn_80211940(const db::Item* item, int level);                 // creates the upgraded record of an item
const MP::ArmorInfo* fn_804EB654(MP::Manager2* manager, const CharaTask* chara, int kind);  // 0 if there is none
int fn_804EB754(MP::Manager2* manager, const CharaTask* chara, int index);
bool fn_802092C0(char* path, const char* name);                     // path of the .chr file, false without a name
const VoiceTable* fn_8021FC00(const char* name);                   // 0 if there is none
int fn_80218260(int index);                                        // motion of a mouth shape
int fn_80208748(const char* name);                                 // kind of an id name
int fn_8003F440(const CharaTask* chara, const SkillPack* pack);    // can it use the skill now
// Methods of CharaTask that are not in its header yet.
// Finds the edge between two points of GameScene::mUnkAC to go on to, for fn_80141674.
int fn_8036DB24(GameTask* task, GameScene::HideWall* edge, const CharaTask* chara, int from, int to, const atn::Vector3* move);
int fn_805B96AC(TownTask* town, const atn::Vector3& position);
}

// 0x801354B4
// Is the versus or the cooperation mode of the network game running?
static bool IsMpMode01() {
    return MP::Manager2::Instance() != 0 &&
           (MP::Manager2::Instance()->mMode540 == 0 || MP::Manager2::Instance()->mMode540 == 1);
}

static bool IsMpMode1() {
    return MP::Manager2::Instance() != 0 && MP::Manager2::Instance()->mMode540 == 1;
}

static bool IsEvent() {
    return GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 8;
}

static bool HasEventManager() {
    return IsEvent() && Event::Manager::s_Instance != 0;
}

// Is the character in a town: its people have fewer motions.
static bool IsTown() {
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_8036823C()) {
        return true;
    }
    return TownTask::instance_ != 0;
}

// Number of motions that the model gets room for.
static int GetMotionNum(atn::Task* parent, int charaId) {
    if (charaId == 1) {
        return 570;
    }
    if (parent == CrowdManager::sInstance) {
        return 239;
    }
    return IsTown() ? 319 : 570;
}

CharaTask::CharaTask(atn::Task* parent, int type, int charaId)
    : atn::Task(parent), mType(type), mUnk4C(type), mCharaId(charaId), mUnk58(0), mParam(0), mUnk60(0), mUnk64(0),
      mUnk7C(0), mUnk80(0), mUnk8C(db::GetMotionIdFromMotionName), mUnk98(db::GetMotionIdFromMotionName), mUnkAC(0),
      mModel(0x800504, GetMotionNum(parent, charaId)), mUnk480(0), mUnk510(2), mUnk514(1.0f), mUnk518(0),
      mUnk51C(-1.0f), mUnk520(-1), mPosition(0.0f, 0.0f, 0.0f), mRotation(0.0f, 0.0f, 0.0f), mScale(1.0f, 1.0f, 1.0f),
      mUnk54C(0), mUnk550(0.0f, 0.0f, 0.0f), mCtrlMode(0), mUnk560(0), mPrevCtrlMode(0), mMoveSpeed(1.0f),
      mUnk56C(1.0f / 6.0f), mUnk570(0.0f), mUnk574(0.0f, 0.0f, 0.0f), mUnk580(0.0f), mUnk584(0.0f), mUnk588(0.0f),
      mActionMode(0), mUnk590(0), mUnk594(0), mUnk598(0), mUnk59C(0), mUnk59D(0), mUnk59E(0), mUnk59F(0), mUnk5A0(1.0f),
      mUnk610(0), mUnk630(0), mUnk634(-1), mSkill(0), mPrevSkill(0), mUnk640(0), mUnk644(1), mUnk648(0), mUnk64C(0),
      mUnk674(-1), mUnk678(0), mUnk67C(0), mUnk6A0(-1), mUnk6B8(0.0f, 0.0f, 0.0f), mUnkC10(0),
      mUnkC14(0.0f, 0.0f, 0.0f), mUnkC38(0), mUnkC3C(0), mUnkC40(4), mUnkC48(0), mUnkC4C(0), mUnkC50(type), mUnkC54(1),
      mUnkF14(-1), mUnkF18(-1), mUnkF1C(0), mUnkF50(0), mUnkF54(0), mUnkF58(0), mUnkF5C(10000), mUnkF60(0.0f, 0.0f, 0.0f),
      mUnkF6C(0.0f, 0.0f, 0.0f), mUnkF78(0.0f), mUnkF7C(0), mUnkF84(0), mUnkF88(0.0f, 0.0f, 0.0f), mUnkF94(-1),
      mUnkF98(300), mUnkF9C(0), mUnkFA0(0), mUnkFA4(0.0f, 0.0f, 0.0f), mUnkFB0(0), mUnkFB4(0), mUnkFB8(0.0f),
      mUnkFBC(0.0f), mUnkFC0(0), mUnkFC4(0), mUnkFDC(0), mUnkFE0(0), mUnkFE4(0), mAttackedMax(1), mUnk102C(0),
      mUnk1208(0), mUnk1254(0), mUnk1258(1.0f), mUnk12A0(0), mUnk12A4_80(0), mUnk12A4_40(0), mUnk12A4_20(1),
      mUnk12A4_10(0), mUnk12A4_08(0), mUnk12A4_02(0), mUnk12A4_01(1), mUnk12A5_80(0), mUnk12A5_40(0), mUnk12A5_20(0),
      mUnk12A5_10(0), mUnk12A5_08(0), mUnk12A5_04(0), mUnk12A5_02(1), mUnk12A5_01(1), mUnk12A6_80(0), mUnk12A6_40(1),
      mUnk12A6_20(1), mUnk12A6_10(0), mUnk12A6_08(0), mUnk12A6_04(0), mUnk12A6_02(0), mUnk12A6_01(0), mUnk12A7_80(0),
      mUnk12A7_40(0), mUnk12A7_20(0), mUnk12A7_10(0), mUnk12A7_08(0), mUnk12A7_04(0), mUnk12A7_02(0), mUnk12A7_01(0),
      mUnk12A8_80(0), mUnk12A8_40(0), mUnk12A8_20(0), mUnk12A8_10(0), mUnk12A8_08(0), mUnk12A8_04(0), mUnk12A8_02(0),
      mUnk12A8_01(0), mUnk12A9_80(0), mUnk12A9_40(0), mUnk12A9_20(0), mUnk12A9_10(1), mUnk12A9_04(0), mUnk12A9_02(0),
      mUnk12A9_01(0), mUnk12AA_80(0), mUnk12AA_40(1), mUnk12AA_20(0), mUnk12AA_10(0), mUnk12AA_08(0), mUnk12AA_04(1),
      mUnk12AA_02(0), mUnk12AA_01(0), mUnk12AB_80(1), mUnk12AB_40(0), mUnk12AB_20(0), mUnk12AB_10(0), mUnk12AB_08(0),
      mUnk12AB_04(0), mUnk12AB_02(0), mUnk12AB_01(0), mUnk12AC(2), mUnk12B0(0), mUnk12B4(100), mUnk12B8(100),
      mUnk12BC(-1), mUnk12C0(0), mUnk12C4(0), mUnk12C8(0), mUnk12CC(0.0f), mUnk1374(0), mUnk137C(0), mUnk1380(0),
      mUnk1384(0), mUnk1388(0), mUnk138A(0), mUnk138C(0), mUnk1390(rand() % 4), mUnk1398(0), mUnk139C(0), mUnk13AC(0),
      mUnk13B0(0), mUnk13B4(1.0f), mUnk13D8(0.0f, 0.0f, 0.0f), mUnk13E4(0.0f),
      mUnk13E8(0.0f, 0.0f, 0.0f), mUnk13F4(4), mUnk13F8(0), mUnk13FC(0), mUnk1418(0), mUnk141C(0.0f), mUnk1420(20.0f) {
    if (IsUnkF()) {
        mUnkC54 = 0;
    }
    if (type != 5 && charaId != -1) {
        mUnk60 = db::GetCharaIdTableFromCharaId(mCharaId);
        if (mUnk60 == 0) {
            if (atn::ErrorMessage::instance_ != 0) {
                char text[256];
                sprintf(text, "charactor not found! %s", GetCharaIdName());
                atn::ErrorMessage::instance_->AddError(text);
            }
            mUnk60 = db::GetCharaIdTableFromCharaId(0);
        }
        char path[256];
        if (fn_802092C0(path, mUnk60->mUnk10)) {
            mUnkAC = 1;
            mUnk84.VFunc01(path);
        }
        mParam = db::GetCharaParam(mUnk60->mParamName);
    } else {
        mParam = db::GetCharaParam(0);
    }
    mUnk68[0] = fn_80204E04(mUnkC50, mUnkC54);
    if (mUnk60 != 0) {
        mUnk7C = fn_8021FC00(mUnk60->mUnk28);
    }
    mMoveSpeed = mParam->mUnk134;
    mUnkF20.SetIdentity();
    mUnk5B0 = 3.0f;
    mUnk5B4 = 18.0f;
    mUnk5A4.Set(0.0f, 0.0f, 0.0f);
    mColliCapsule.SetFlags(2);
    mColliCapsule.SetFlags(0x80000000);
    mColliCapsule.SetOwner(this);
    mDamageSpheres.clear();
    mUnk614.Set(0.0f, 0.0f, 0.0f);
    mUnk620 = 3.0f;
    mUnk500.Set(0.2f, 0.8f, 1.0f);
    mUnk50C = 0.25f;
    if (mUnk60 != 0 && strcmp(mUnk60->mUnk1C, "") != 0) {
        std::string name("/database/motcmd/");
        name += mUnk60->mUnk1C;
        atn::FileChangeExtension(name, "csv");
        mMotionCommand.LoadRequest(name.c_str());
    }
    if (mUnk60 != 0 && mUnk60->mUnk20[0] != '\0') {
        std::string name("/database/chara/ext/");
        name += mUnk60->mUnk20;
        atn::FileChangeExtension(name, "exchr");
        mUnkA4.VFunc01(name.c_str());
    }
    for (int i = 0; i < 8; i++) {
        mUnk680[i] = 0;
    }
    memset(mUnkFE8, 0, sizeof(mUnkFE8));
    memset(mUnk120C, 0, sizeof(mUnk120C));
    memset(mUnk68, 0, sizeof(mUnk68));
    mLipSyncControl.mUnk30 = fn_80218260;
    mUnk12A4_04 = 1;
    mStatus.mOwner = this;
    mStatus.fn_8013459C();
    mUnk1394 = new (MEMORY_TAG_3, "", "", 0) Unk1394(this);
    mPointMove.mOwner = this;
    mAIData.mPointMove.mOwner = this;
    memset(mUnk13B8, 0, sizeof(mUnk13B8));
    memset(mUnk13D0, 0, sizeof(mUnk13D0));
}

// 0x80136138
CharaTask::~CharaTask() {
    mMotionCommand.fn_80121E14(1);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EBBCC(this);
    }
    for (unsigned int i = 0; i < mArms.size(); i++) {
        delete mArms[i];
    }
    mArms.clear();
    fn_8014F960(1);
    for (unsigned int i = 0; i < 8; i++) {
        if (mUnk680[i] != 0) {
            delete mUnk680[i];
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        delete mProtectors[i];
    }
    mProtectors.clear();
    delete mUnk480;
    delete mUnk1394;
}

// 0x80136544
void CharaTask::fn_80136544(const char* name) {
    mUnkAC = 1;
    mUnk84.VFunc01(name);
}

// 0x8013655C
int CharaTask::IsLoading() {
    int loading = 0;
    switch (mUnkAC) {
        case 1:
            if (mUnk84.IsLoading()) {
                loading = 1;
            }
            if (mUnkA4.IsLoading()) {
                loading = 1;
            }
            if (loading) {
                break;
            }
            fn_801371AC();
            fn_80138528();
            if (mParam != 0) {
                for (int i = 0; i < 5; i++) {
                    if (mParam->mUnk108[i] > 0) {
                        fn_8014FF9C(i, mParam->mUnk108[i], 0);
                    }
                }
                for (int i = 0; i < 4; i++) {
                    SkillPack pack = mParam->mUnkE8[i];
                    mStatus.mUnk2CC.push_back(pack);
                }
            }
            mUnkAC = 2;
            // fall through
        case 2: {
            if (mModel.IsLoading()) {
                loading = 1;
            }
            if (mUnk8C.IsLoading()) {
                loading = 1;
            }
            if (mUnk98.IsLoading()) {
                loading = 1;
            }
            if (IsLoadingArms()) {
                loading = 1;
            }
            int loadingParts = 0;
            for (unsigned int i = 0; i < 8; i++) {
                Unk680*& part = mUnk680[i];
                if (part != 0 && part->fn_80564060()) {
                    loadingParts = 1;
                }
            }
            for (unsigned int i = 0; i < mProtectors.size(); i++) {
                if (mProtectors[i]->fn_8036354C()) {
                    loadingParts = 1;
                }
            }
            if (loadingParts) {
                loading = 1;
            }
            if (mUnk121C && mUnk121C->IsLoading()) {
                loading = 1;
            }
            if (mMotionCommand.IsLoading()) {
                loading = 1;
            }
            if (loading) {
                break;
            }
            mUnk8C.LoadMotion(mModel);
            if ((mUnk54C & 0x4000) != 0x4000) {
                mUnk98.LoadMotion(mModel);
            }
            if (mType == 0 || TownTask::instance_ == 0) {
                mModel.fn_801368A8();
            }
            for (unsigned int i = 0; i < 8; i++) {
                Unk680*& part = mUnk680[i];
                if (part != 0) {
                    part->fn_80566014();
                }
            }
            fn_80137FC0();
            fn_8014C228();
            mModel.fn_800F29D0(NodeCallback(this));
            fn_80091CFC(&mModel, "head");
            fn_80091CFC(&mModel, "neck");
            fn_80091CFC(&mModel, "hips");
            fn_80091CFC(&mModel, "spine1");
            fn_80091CFC(&mModel, "spine");
            fn_80091CFC(&mModel, "rightshoulder");
            fn_80091CFC(&mModel, "leftshoulder");
            fn_80091CFC(&mModel, "eye_L");
            fn_80091CFC(&mModel, "eye_R");
            fn_80091CFC(&mModel, "eyeball_L");
            fn_80091CFC(&mModel, "eyeball_R");
            if (mUnk12A8_08) {
                fn_80091CFC(&mModel, "hair_b");
            }
            if (mCharaId == 1 || mCharaId / 1000 == 100) {
                mUnk12A8_02 = 1;
            }
            mUnk524 = mModel.GetNodeNoByName("reference", 0);
            mUnk520 = mModel.GetNodeNoByName("neck", 0);
            if (mModel.mUnk0B0 < 0) {
                fn_80095D44(&mModel, mModel.GetNodeNoByName("hips", 0), -1);
            }
            if (strstr(mModel.fn_8008B130(), "k00.") != 0 || strstr(mModel.fn_8008B130(), "k01.") != 0) {
                fn_80099E9C(&mModel, "hips", "nk000", 0.532537222f);
            }
            if (mCharaId == 700023) {
                fn_80099E9C(&mModel, "hips", "em003", 1.6f);
            }
            mSightControl.fn_801298EC(this);
            fn_8011D424(&mFaceControl, &mModel);
            mMotionCommand.fn_80121114(this);
            for (unsigned int i = 0; i < mProtectors.size(); i++) {
                mProtectors[i]->fn_80363960(&mModel);
            }
            mModel.SetMotion(0, mUnk484[0], 1.0f, 1, 0, 0.1f, 1);
            if (mUnk12C0 > 0) {
                mModel.SetMotionFrame(0, mUnk12C0 * (rand() % 1001 / 1000.0f));
            }
            fn_80097E80(&mModel, 1);
            mModel.fn_8000D430(atn::Model::MotionCallback());
            fn_80097510(&mModel);
            if (mModel.mUnk20F_20) {
                mModel.mUnk20F_10 = 1;
                for (unsigned int i = 0; i < 8; i++) {
                    Unk680*& part = mUnk680[i];
                    if (part != 0) {
                        part->fn_805663FC();
                    }
                }
            }
            for (int i = 0; i < 2; i++) {
                mUnk13B8[i] = mPosition;
            }
            for (int i = 0; i < 2; i++) {
                mUnk13D0[i] = mRotation.y;
            }
            UpdateCollision();
            InitDamageSphere();
            if (mModel.GetMotion(476) == 0) {
                mStatus.mUnk18 |= 0x80;
            }
            if (mParam->fn_801404E0(0x10000)) {
                mStatus.mUnk18 |= 4;
            }
            if (mModel.GetMotion(69) == 0) {
                mUnkC10 |= 2;
            }
            if (mModel.GetMotion(477) == 0) {
                mUnkC10 |= 4;
            }
            if (mModel.GetMotion(70) == 0) {
                mUnkC10 |= 0x80;
            }
            if (mModel.GetMotion(104) == 0) {
                mUnkC10 |= 0x20;
            }
            if (mModel.GetMotion(478) == 0) {
                mUnkC10 |= 0x2000;
            }
            if ((mUnk137C & 8) == 8) {
                mModel.mAttributes &= ~4;
            }
            if (mUnk12A5_40 == 1 || mModel.GetMotion(142) == 0) {
                mUnk54C |= 0x1000000;
            }
            if (mCharaId == 203001) {
                mStatus.mUnk18 |= 1;
                mStatus.mUnk18 |= 0x400000;
                mStatus.mUnk18 |= 0x100;
                mStatus.mUnk18 |= 0x10000;
            }
            if (mModel.GetMotion(93) == 0) {
                mUnk54C |= 0x4000000;
            }
            mStatus.CalcNakedParam();
            mStatus.CalcBaseParam();
            mStatus.ResetHpMp();
            mStatus.mUnk224 = mStatus.mUnkE8.mUnk98;
            fn_8014FD30();
            mUnkAC = 3;
            break;
        }
    }
    return loading;
}

// 0x801371AC
// Models that have the same skeleton: the second file is used instead of the first one.
static const char* const sModelNames[][2] = {
    {"np011_a00.model", "np011_a01.model"}, {"np031_a00.model", "np031_a01.model"},
    {"np036_b00.model", "np036_b01.model"}, {"np042_a00.model", "np042_a01.model"},
    {"np037_b00.model", "np037_b01.model"}, {"np010_b00.model", "np010_b01.model"},
    {"np034_a00.model", "np034_a01.model"}, {"np038_f00.model", "np038_f01.model"},
    {"np035_k00.model", "np035_k01.model"}, {"np002_c00.model", "np002_c01.model"},
    {"em102_00_bs00.model", "em102_00_bs01.model"},
};

// The rest of a line with a level of detail: the file and the distance.
static void ReadModelLod(atn::Model& model, atn::CsvTab& csv, const char* material) {
    char name[256];
    strcpy(name, csv.GetNextCell());
    if (strcmp(material, "") == 0) {
        model.fn_80092F1C(name, 0, atn::atof(csv.GetNextCell()));
    } else {
        model.fn_80092F1C(name, material, atn::atof(csv.GetNextCell()));
    }
}

void CharaTask::fn_801371AC() {
    atn::CsvTab csv(mUnk84.GetBuffer(), mUnk84.GetSize());
    char material[256] = {0};
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "MODEL") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            strcpy(material, csv.GetNextCell());
            for (unsigned int i = 0; i < sizeof(sModelNames) / sizeof(sModelNames[0]); i++) {
                if (strstr(name, sModelNames[i][0]) != 0) {
                    strcpy(name, sModelNames[i][1]);
                    break;
                }
            }
            if (strcmp(material, "") == 0) {
                mModel.LoadRequest(name, 0);
            } else {
                mModel.LoadRequest(name, material);
            }
            fn_80137E68(&mModel, &csv);
        } else if (strcmp(cell, "MODEL_LOD") == 0) {
            ReadModelLod(mModel, csv, material);
        } else if (strcmp(cell, "MODEL_LOD_BATTLE") == 0) {
            if (!IsTown()) {
                ReadModelLod(mModel, csv, material);
            }
        } else if (strcmp(cell, "MODEL_LOD_TOWN") == 0) {
            if (IsTown()) {
                ReadModelLod(mModel, csv, material);
            }
        } else if (strcmp(cell, "SHADOW_LOD") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            fn_80092EC8(&mModel, name);
        } else if (strcmp(cell, "MOTION") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            mModel.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
        } else if (strcmp(cell, "MOTION_SET") == 0) {
            std::string name(csv.GetNextCell());
            atn::FileChangeExtension(name, "mchr");
            if (name.find("na000_00.mchr") != std::string::npos && IsTown()) {
                name = atn::FileGetBranchPath(name) + "/na000_00_town.mchr";
            }
            mUnk8C.VFunc01(name.c_str());
        } else if (strcmp(cell, "MOTION_SET_EX") == 0) {
            if (mUnk60 == 0 || strcmp(mUnk60->mUnk18, "") == 0) {
                mUnk98.VFunc01(csv.GetNextCell());
            }
        } else if (strcmp(cell, "EFP") == 0) {
            mUnk121C.reset(new (MEMORY_TAG_1, "", "", 0) atn::EfpFile);
            mUnk121C->LoadRequest(csv.GetNextCell());
        } else if (strcmp(cell, "EQUIP") == 0) {
            mProtectors.push_back(new (MEMORY_TAG_1, "", "", 0) EquipItemData(&csv));
        } else if (strcmp(cell, "PROTECTOR") == 0) {
            int kind = fn_8020EE8C(csv.GetNextCell());
            atn::static_string<256, char> model(csv.GetNextCell());
            int keep = atoi(csv.GetNextCell());
            if (Inventory::instance_ != 0 && keep == 0) {
                int flag = 0;
                if (Inventory::instance_ != 0 && fn_8016E484()) {
                    const CharaStatus& status = Inventory::instance_->mStatus[db::GetPlayerTypeFromCharaId(mCharaId)];
                    flag = (status.mUnk230 & (1 << kind)) == (1 << kind);
                }
                fn_8014FF9C(kind, Inventory::instance_->fn_8044D208(kind, mCharaId), flag);
            } else {
                Unk680* parts = new (MEMORY_TAG_0, "", "", 0) Unk680(kind, -1, 0, this, 0, 0, 0, 1, 1);
                std::string name(model.c_str());
                parts->fn_80563A20(name.c_str());
                fn_80150178(kind, parts);
            }
        }
    } while (csv.NextLine());
}

// 0x80137B78
void CharaTask::fn_80137B78() {
    fn_80092F90(&mModel);
    fn_80093014(&mModel, 1);
    atn::CsvTab csv(mUnk84.GetBuffer(), mUnk84.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "MODEL_LOD") == 0) {
            ReadModelLod(mModel, csv, "");
        } else if (strcmp(cell, "MODEL_LOD_BATTLE") == 0) {
            if (!IsTown()) {
                ReadModelLod(mModel, csv, "");
            }
        } else if (strcmp(cell, "MODEL_LOD_TOWN") == 0) {
            if (IsTown()) {
                ReadModelLod(mModel, csv, "");
            }
        }
    } while (csv.NextLine());
}

// 0x80137E68
void CharaTask::fn_80137E68(atn::Model* model, atn::CsvTab* csv) {
    const char* cell = csv->GetNextCell();
    while (cell != 0 && strcmp("", cell) != 0) {
        if (strcmp(cell, "REFLECT") == 0) {
            model->mAttributes |= 0x400;
        } else if (strcmp(cell, "REFRACT") == 0) {
            model->mAttributes |= 0x800;
        } else if (strcmp(cell, "SHADOW_CASTER") == 0) {
            model->mAttributes |= 4;
        } else if (strcmp(cell, "SHADOW_CASTER_OFF") == 0) {
            model->mAttributes &= ~4;
        } else if (strcmp(cell, "SHADOW_RECEIVER") == 0) {
            model->mAttributes |= 8;
        } else if (strcmp(cell, "SHADOW_RECEIVER_OFF") == 0) {
            model->mAttributes &= ~8;
        }
        cell = csv->GetNextCell();
    }
}

// 0x80137FC0
void CharaTask::fn_80137FC0() {
    atn::CsvTab csv(mUnk84.GetBuffer(), mUnk84.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "OPTION_PARTS") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            mModel.fn_8009373C(name, atn::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "MATERIAL_EDIT") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            float r = atn::atof(csv.GetNextCell());
            float g = atn::atof(csv.GetNextCell());
            float b = atn::atof(csv.GetNextCell());
            float a = atn::atof(csv.GetNextCell());
            atn::Color color0(r, g, b, a);
            r = atn::atof(csv.GetNextCell());
            g = atn::atof(csv.GetNextCell());
            b = atn::atof(csv.GetNextCell());
            a = atn::atof(csv.GetNextCell());
            atn::Color color1(r, g, b, a);
            r = atn::atof(csv.GetNextCell());
            g = atn::atof(csv.GetNextCell());
            b = atn::atof(csv.GetNextCell());
            a = atn::atof(csv.GetNextCell());
            atn::Color color2(r, g, b, a);
            fn_80094958(&mModel, name, color0, color1, color2);
        } else if (strcmp(cell, "MATERIAL_HIDE") == 0) {
            fn_80093D98(&mModel, csv.GetNextCell(), 0);
        } else if (strcmp(cell, "NODE_EDIT") == 0) {
            atn::ModelNodeVariation variation = fn_80089EE4(&csv);
            fn_80093F58(&mModel, &variation);
        } else if (strcmp(cell, "COLLISION") == 0) {
            if (mCharaId != 700019) {
                mUnk5B0 = atn::atof(csv.GetNextCell());
                mUnk5B4 = atn::atof(csv.GetNextCell());
                mUnk12A6_20 = atoi(csv.GetNextCell()) == 0;
                mUnk12A6_10 = atoi(csv.GetNextCell());
            }
        } else if (strcmp(cell, "SCALE") == 0) {
            mScale.x = atn::atof(csv.GetNextCell());
            mScale.y = atn::atof(csv.GetNextCell());
            mScale.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "PBONE") == 0) {
            if (lbl_8087F610 == 0) {
                fn_800973C0(&mModel, &csv);
            }
        } else if (strcmp(cell, "BOUND_CENTER_NODE") == 0) {
            const char* node = csv.GetNextCell();
            int no0 = strcmp(node, "") == 0 ? -1 : mModel.GetNodeNoByName(node, 0);
            node = csv.GetNextCell();
            int no1 = strcmp(node, "") == 0 ? -1 : mModel.GetNodeNoByName(node, 0);
            fn_80095D44(&mModel, no0, no1);
        } else if (strcmp(cell, "PRESET_MOTION_SPEED_RATIO") == 0) {
            mUnk514 = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "HAIR_BACK_CONTROL") == 0) {
            mUnk12A8_08 = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "USE_MAP_BRIGHTNESS") == 0) {
            mUnk12A8_02 = atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());
    if (mCharaId == 700017 || mCharaId == 700018) {
        atn::ModelNodeVariation variation("hair_r", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
        fn_80093F58(&mModel, &variation);
    }
}

// 0x80138528
void CharaTask::fn_80138528() {
    if (mUnk60 != 0 && strcmp(mUnk60->mUnk18, "") != 0) {
        std::string name("/database/chara/motion/");
        name += mUnk60->mUnk18;
        atn::FileChangeExtension(name, "mchr");
        mUnk98.VFunc01(name.c_str());
    }
    if (mUnkA4.GetBuffer() != 0) {
        atn::CsvTab csv(mUnkA4.GetBuffer(), mUnkA4.GetSize());
        do {
            const char* cell = csv.GetNextCell();
            if (cell[0] == ';' || cell[0] == '\0') {
                continue;
            }
            if (strcmp(cell, "RANDOM_MOTION") == 0) {
                mUnk12AC = atoi(csv.GetNextCell());
                mUnk12B4 = atoi(csv.GetNextCell());
                mUnk12B8 = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "WAIT_OFFSET") == 0) {
                mUnk12C0 = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "EFP") == 0) {
                mUnk121C.reset(new (MEMORY_TAG_1, "", "", 0) atn::EfpFile);
                mUnk121C->LoadRequest(csv.GetNextCell());
            }
        } while (csv.NextLine());
    }
}

// 0x801388B8
void CharaTask::AnalyzePointUserData(const char* data, const GameScene* scene) {
    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    std::string text(data);
    Tokenizer tokens(text, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "path=", 5) == 0) {
            std::string option(it->c_str());
            int length = option.length();
            atn::Csv csv(option.c_str() + 5, length - 5);
            atn::SimpleVector<int> points;
            int id;
            while ((id = atoi(csv.GetNextCell())) > 0) {
                points.push_back(id);
            }
            fn_8017B1C4(points);
        }
    }
}

// 0x80138D70
atn::Vector3 CharaTask::GetTargetPosition(int a) const {
    atn::Vector3 target = mPosition;
    if (a == 0) {
        target = mPosition;
    } else {
        target = atn::Lerp(mColliCapsule.GetStart(), mColliCapsule.GetEnd(), 0.2f);
    }
    return target;
}

// 0x80138E1C
int CharaTask::fn_80138E1C(int a) {
    int result = 0;
    if (a == 0) {
        switch (mUnk12AC) {
            case 1:
                if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0) - 1.2f &&
                    mModel.GetMotionFrame(0) < mModel.GetMotionEndFrame(0)) {
                    mUnk12B0++;
                }
                if (mUnk12B0 >= mUnk12B4) {
                    mUnk12B0 = 0;
                    int motion = rand() % 4 + 113;
                    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotion(this, motion, 0, 0, -1.0f, -1.0f));
                    result = 1;
                }
                break;
            case 2:
                if (mUnk12B4 > 0 && rand() % mUnk12B4 == 0) {
                    int motion = rand() % 4 + 113;
                    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotion(this, motion, 0, 0, -1.0f, -1.0f));
                    result = 1;
                }
                break;
        }
    } else if (mUnk12B8 > 0 && mUnk12BC == -1 && rand() % mUnk12B8 == 0) {
        mUnk12BC = rand() % 4 + 113;
        mModel.SetMotion(3, mUnk12BC, 0.0f, 0, 0, 0.1f, 1);
        result = 1;
    }
    return result;
}

// 0x80139560
void CharaTask::ControlAction() {
    atn::Vector3 rotation(mRotation);
    float length = 0.0f;
    float speed = 1.0f;
    if (mUnk12A6_08) {
        return;
    }
    mUnk1394->fn_8013537C();
    if (mCtrlMode == 0 || mCtrlMode == 5 || mCtrlMode == 9 || mUnk12A7_04) {
        rotation = mRotation;
    } else if (mCtrlMode == 1) {
        if (fn_8017C974() || mUnk12A7_40 || GetUnk12A4_08()) {
            rotation = mRotation;
        } else {
            length = fn_80178078();
            rotation = fn_80178018();
            if (length >= 0.4f) {
                float rate = (length - 0.4f) / 0.6f;
                length = 0.6f * (rate * rate) + 0.4f;
            }
            if (HasUnk1208()) {
                speed = 1.0f;
                if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x1F)) {
                    fn_801750FC();
                } else if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x20)) {
                    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCannonTarget(this));
                    return;
                }
            } else if (GetUnk12A7_08()) {
                speed = 1.0f;
            } else if (HasUnkF54()) {
                speed = 1.0f;
            } else if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetGlobalFlag(3) == 1) {
                speed = 0.4f;
            } else if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetGlobalFlag(3) == 2) {
                speed = 0.5f;
            } else {
                if (GetUnk12A7_20() || GetUnk12A7_10()) {
                    speed = 0.8f;
                } else {
                    speed = 1.3f;
                    if (GetUnk54C_40()) {
                        speed *= 2.0f;
                    }
                }
                if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetGlobalFlag(3) == 3) {
                    speed *= 0.75f;
                }
            }
        }
    } else if (mCtrlMode == 2) {
        if (AIManager::Instance() != 0) {
            if (!GetUnkC54() && IsUnkF() && !fn_80139F04()) {
                mModel.SetUnk34C(1);
                if (mModel.GetMotionNo(0) != GetUnk484(0)) {
                    mModel.SetMotion(0, GetUnk484(0), 0.0f, 1, 0, 0.1f, 1);
                    mModel.SetMotionSpeed(0, 1.0f);
                }
                fn_80138E1C(0);
                mUnk570 = 0.0f;
                mUnk574.Set(0.0f, 0.0f, 0.0f);
                return;
            }
            if (fn_80139F04() && fn_8017B3C0()) {
                fn_8017B434();
            } else if (!mAIData.mPick.fn_8011D1FC() || mAIData.mPick.fn_8011D21C()) {
                if (mAIData.mUnk00 == 0) {
                    AIManager::Instance()->fn_80017064(this);
                }
                AIManager::Instance()->fn_80017064(this);
                fn_8013A4E8(&length, &rotation, &speed);
            }
        }
    } else if (mCtrlMode == 7) {
        if (mStatus.GetUnk0C_20()) {
            length = 0.0f;
            rotation = mRotation;
        } else {
            mPointMove.fn_80126214();
            atn::Vector3 move(mPointMove.GetUnk58());
            length = move.fn_8000D3A4();
            if (length > 0.0001f) {
                rotation = atn::fn_80011034(move.GetNormalize());
            } else {
                rotation = mRotation;
            }
            if (IsPlayer() && GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetGlobalFlag(3) == 1) {
                speed = 0.4f;
            }
            if (mAIData.mPick.fn_8013A144()) {
                if (mAIData.mPick.mState == 6) {
                    speed *= 0.6f;
                } else {
                    speed *= 0.4f;
                }
            }
        }
    } else if (mCtrlMode == 6) {
        if (mControl) {
            if (mControl->VFunc01()) {
                boost::function<void()> next = mControl->VFunc02();
                mControl.reset();
                if (next) {
                    next();
                }
                if (mCtrlMode == 6 && !mControl) {
                    SetControlMode(GetPrevCtrlMode());
                }
            } else if (mUnk560 == 0x16 || mUnk560 == 0x17) {
                if ((mUnk54C & 0x100) == 0x100) {
                    if (IsUnkG() && !mStatus.fn_8013A16C(0x100) && !mStatus.GetUnk0C_20() &&
                        MP::Manager2::Instance() == 0) {
                        fn_801698E4(atn::fn_80011034(mUnk574));
                    }
                    mUnk54C &= ~0x100;
                } else {
                    fn_80171F3C(mPosition, mUnk6B8);
                }
            } else if (mUnk560 == 0x68) {
                fn_80171F3C(mPosition, mUnk574);
            }
        }
        mUnk580 *= 0.9f;
        mUnk584 *= 0.9f;
        return;
    } else if (mCtrlMode == 10) {
        return;
    }

    if ((mCtrlMode == 5 || mCtrlMode == 1) && HasUnk1208()) {
        if (mUnk1208->GetState() != 2 || !mUnk1208->GetVisible()) {
            mUnk1208 = 0;
        }
    }
    if (!mUnk12A7_04) {
        ControlActionSub(length, rotation, speed, 0);
    } else {
        fn_8013CB68(length, rotation, speed, 0);
    }
    if ((mUnk54C & 0x100) == 0x100) {
        if (mCtrlMode == 1) {
            fn_8016BBCC(mUnk574, 15, -1);
        } else if (mCtrlMode == 2) {
            fn_8016BBCC(mUnk574, 1000, -1);
        }
        mUnk54C &= ~0x100;
    }
    if ((mUnk54C & 0x20000) == 0x20000 || (mUnk54C & 0x40000) == 0x40000) {
        if (BattleTask::GetInstance() != 0) {
            const db::Skill* skill = db::GetSkill(2014);
            mUnk13A0.y += 6.0f;
            BattleTask::GetInstance()->fn_8013A19C(1);
            BattleTask::GetInstance()->Explode(this, skill, BattleTask::GetInstance()->GetHitId(), mUnk13A0, mRotation, 0.0f,
                                               0, 30, 0, -1, 1.0f);
            BattleTask::GetInstance()->fn_8013A19C(0);
        }
        mUnk54C &= ~0x60000;
    }
    if ((mUnk54C & 0x100000) == 0x100000) {
        if (BattleTask::GetInstance() != 0) {
            const db::Skill* skill = db::GetSkill(2024);
            BattleTask::GetInstance()->Explode(0, skill, BattleTask::GetInstance()->GetHitId(), mUnk13A0, mRotation, 0.0f, 0,
                                               30, 0, -1, 1.0f);
        }
        mUnk54C &= ~0x100000;
    }
}

// 0x8013A258
void CharaTask::fn_8013A258() {
    if (mControl && mControl->VFunc01()) {
        boost::function<void()> next = mControl->VFunc02();
        if (next) {
            next();
        } else {
            mControl.reset();
        }
    }
}

// 0x8013A4E8
int CharaTask::fn_8013A4E8(float* length, atn::Vector3* rotation, float* speed) {
    CharaPointMove& pointMove = mAIData.mPointMove;
    if (mAIData.mUnk2B4 > 0) {
        mAIData.mUnk2B4--;
    }
    if (mAIData.mTarget != 0 && mAIData.mUnkE0_0800 && mAIData.mTarget->IsAttackingFrame()) {
        atn::Vector3 direction = mAIData.mTarget->GetPosition() - mPosition;
        direction.y = 0.0f;
        direction = direction.GetNormalize().fn_8013C394(atn::Vector3(0.0f, mAIData.mUnkE0_0400 ? 1.0f : -1.0f, 0.0f));
        fn_80155790(direction);
        mAIData.mUnkE0_0400 = !mAIData.mUnkE0_0400;
        return 0;
    }
    switch (mAIData.mUnkE2) {
        case 0:
            if (mAIData.mUnkBC > 0 && mAIData.mUnk2B4 <= 0) {
                mAIData.mUnkBC--;
            }
            if (mAIData.mUnkBC <= 0) {
                mAIData.mUnkE0_4000 = 1;
            }
            if (GetUnk12A4_80()) {
                if (pointMove.mUnk1C == 1 && fn_80153B44() != 1) {
                    *length = 1.0f;
                    *rotation = atn::fn_80011034(-mUnkC14);
                } else if (pointMove.mUnk1C == 2 && fn_80153B44() != 2) {
                    *length = 1.0f;
                    *rotation = atn::fn_80011034(mUnkC14);
                }
            } else if (mAIData.mTarget != 0) {
                atn::Vector3 direction = mAIData.mTarget->GetPosition() - mPosition;
                if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                    *rotation = atn::fn_80011034(direction);
                }
            }
            if (IsUnkF() && mModel.GetMotionNo(0) == GetUnk484(0) &&
                (mModel.GetUnk34C() == 1 || mModel.GetUnk20(0) > 0.99f)) {
                if (fn_80138E1C(0)) {
                    mAIData.mUnkBC = mAIData.mUnkBC - (int)mModel.GetMotionEndFrame(0) < 1
                                         ? 1
                                         : mAIData.mUnkBC - (int)mModel.GetMotionEndFrame(0);
                }
                return 1;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 18:
        case 19: {
            pointMove.fn_80126214();
            if (pointMove.GetUnk2C()) {
                mAIData.mUnkE0_4000 = 1;
            }
            atn::Vector3 move(pointMove.GetUnk58());
            *length = move.fn_8000D3A4();
            if (*length > 0.0001f) {
                atn::Vector3 direction = move.GetNormalize();
                *rotation = atn::fn_80011034(direction);
                mUnk1394->fn_80135338(pointMove.GetUnk70(), direction);
            } else {
                *rotation = mRotation;
            }
            if (fn_8013C404(0x20) && Config::GetInstance()->GetUnk418() && pointMove.GetUnk94()) {
                mUnk1394->fn_80135380();
            }
            if (IsUnkF()) {
                fn_80138E1C(1);
            }
            break;
        }
        case 4:
            if (mAIData.mTarget != 0) {
                if (mAIData.mUnkBC > 0) {
                    mAIData.mUnkBC--;
                    if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8015061C(this)) {
                        mAIData.mUnkBC -= 2;
                        if (mAIData.mUnkBC < 0) {
                            mAIData.mUnkBC = 0;
                        }
                    }
                }
                if (mAIData.mUnkBC <= 0) {
                    bool attack = (mStatus.mUnk14 & 0x2000) == 0x2000 || mAIData.mTarget->fn_8016F4D8(this) ||
                                  mAIData.mTarget->fn_8016F530(0);
                    if (attack) {
                        mAIData.mUnkE0_4000 = 1;
                        mAIData.mTarget->fn_8016F530(this);
                    }
                }
                atn::Vector3 direction = mAIData.mTarget->GetPosition() - mPosition;
                if (atn::fn_80122560(direction.y) > 30.0f) {
                    direction.y = 0.0f;
                }
                *length = direction.fn_8000D3A4();
                if (mAIData.mTarget->GetUnk5B0() > 20.0f) {
                    *length -= mAIData.mTarget->GetUnk5B0();
                }
                if (*length < 0.00001f) {
                    *length = 0.0f;
                    *rotation = mRotation;
                    break;
                }
                direction.fn_800F7FF0();
                float distance = mUnk64->mUnk30;
                if (*length < 0.8f * distance) {
                    if (*length < 20.0f) {
                        *length = 1.0f;
                    } else {
                        *length = 0.75f;
                    }
                    *rotation = atn::fn_80011034(-direction);
                } else if (*length > 1.2f * distance) {
                    *length = 1.0f;
                    *rotation = atn::fn_80011034(direction);
                } else if (Config::GetInstance()->GetSurround().mEnabled) {
                    atn::Vector3 position = BattleTask::GetInstance()->fn_80109950(this);
                    atn::Vector3 move = position - mPosition;
                    *length = move.fn_8000D3A4();
                    if (*length > 0.0f) {
                        move.fn_800F7FF0();
                    }
                    if (*length < 3.0f) {
                        if (*length > 0.0f) {
                            *rotation = atn::fn_80011034(move);
                        } else {
                            *rotation = mRotation;
                        }
                        *length = 0.0f;
                    } else if (*length > 10.0f) {
                        if (*length > 40.0f && rand() % 50 < 1) {
                            fn_80155790(move.GetNormalize());
                        } else if (direction.fn_8013C394(move).y >= 0.0f) {
                            *rotation = atn::fn_80011034(atn::Vector3(0.0f, 1.0f, 0.0f).fn_8013C394(direction));
                        } else {
                            *rotation = atn::fn_80011034(direction.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f)));
                        }
                    } else {
                        *rotation = atn::fn_80011034(move);
                    }
                    *speed = Config::GetInstance()->GetSurround().mMoveSpeedRatio;
                } else {
                    *length = 0.0f;
                    *rotation = atn::fn_80011034(direction);
                }
            } else {
                mAIData.mUnkE0_4000 = 1;
            }
            break;
        case 5:
            if (mAIData.mTarget != 0) {
                if (mAIData.mUnkE6 == 0) {
                    pointMove.fn_80126214();
                    if (pointMove.mUnk04 == pointMove.mUnk08) {
                        pointMove.fn_80127D8C(0, 0, 0);
                    } else {
                        atn::Vector3 move(pointMove.GetUnk58());
                        *length = move.fn_8000D3A4();
                        if (*length > 0.0001f) {
                            *rotation = atn::fn_80011034(move.GetNormalize());
                        } else {
                            *rotation = mRotation;
                        }
                    }
                    if (pointMove.GetUnk2C()) {
                        mAIData.mUnkE6 = 1;
                    }
                } else if (mAIData.mUnkE6 == 1) {
                    mAIData.mUnkE8++;
                    atn::Vector3 direction = mAIData.fn_8011BF3C(0) - mPosition;
                    if (atn::fn_80122560(direction.y) > 30.0f) {
                        direction.y = 0.0f;
                    }
                    *length = direction.fn_8000D3A4();
                    *length -= mAIData.mTarget->GetUnk5B0();
                    if (*length > GetStatus()->mUnkE8.mUnk28) {
                        *rotation = atn::fn_80011034(direction);
                    } else {
                        *length = 0.0f;
                        *rotation = mRotation;
                        mAIData.mUnkE6 = 2;
                    }
                    if (mAIData.mUnkE8 > 60) {
                        mAIData.mUnkE6 = 0;
                        mAIData.mUnkE8 = 0;
                        pointMove.fn_80128930(mAIData.mTarget, mPosition, 0);
                        pointMove.fn_801255C8();
                    }
                } else if (mAIData.mUnkE6 == 2) {
                    mAIData.mUnkE6 = 3;
                    mAIData.mUnkE0_4000 = 1;
                    mAIData.mTarget->fn_8016F5EC(this);
                }
            } else {
                if (mAIData.mUnkE6 == 2) {
                    mAIData.mUnkE6 = 3;
                }
                mAIData.mUnkE0_4000 = 1;
            }
            break;
        case 6:
            if (mAIData.mTarget != 0 || mAIData.mUnkD0 != 0) {
                if (!GetUnk12A4_80()) {
                    int kind = 2;
                    if (mUnk648->GetCategory() == 1) {
                        kind = 1;
                    }
                    atn::Vector3 direction = mAIData.fn_8011BF3C(kind) - mPosition;
                    if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                        direction.fn_800F7FF0();
                        *rotation = atn::fn_80011034(direction);
                    }
                }
                if (mAIData.mUnkE6 == 0) {
                    mAIData.mUnkE6 = 1;
                } else if (mAIData.mUnkE6 == 1) {
                    if (mAIData.mUnkE8 < (int)(mUnk64 != 0 ? mUnk64->mUnk54 : 0.0f)) {
                        mAIData.mUnkE8++;
                    } else if (fn_8013C444()) {
                        mAIData.mUnkE6 = 2;
                    }
                } else {
                    if (mAIData.mUnkEC > 0) {
                        mAIData.mUnkEC--;
                    }
                    if (mAIData.mUnkEC > 0) {
                        mAIData.mUnkE6 = 1;
                    } else {
                        mAIData.mUnkE0_4000 = 1;
                    }
                }
            } else {
                mAIData.mUnkE6 = 0;
                mAIData.mUnkE0_4000 = 1;
            }
            break;
        case 7:
            if (mAIData.mUnk2B4 <= 0) {
                if (mAIData.mUnkDC != 0 && fn_8003F440(this, mAIData.mUnkDC)) {
                    const db::Skill* skill = db::GetSkill(mAIData.mUnkDC->mUnk00);
                    if (skill != 0 && skill->mId == 315) {
                        fn_8016125C(mAIData.mUnkDC, mAIData.mUnk10C, 106, "righthand", 122.0f);
                    } else if (skill != 0 && skill->mId == 116) {
                        fn_8016125C(mAIData.mUnkDC, mAIData.mUnk10C, 319, "head", 21.0f);
                    } else if (skill != 0 && ((6021 <= skill->mId && skill->mId <= 6024) || skill->mId == 6033)) {
                        StartCharge(skill, 0, 0);
                    } else {
                        if (skill != 0 && skill->mUnk02 == 4) {
                            mAIData.mUnk10C = this;
                        }
                        atn::Vector3 position(lbl_807C7030);
                        if (mAIData.mUnk10C != 0) {
                            position = mAIData.mUnk10C->GetPosition();
                        }
                        fn_8015F568(position, mAIData.mUnk10C, skill);
                    }
                    return 1;
                }
                mAIData.mUnkE0_4000 = 1;
            }
            break;
        case 8:
        case 9:
        case 15: {
            float nearLength = 0.8f * mAIData.mUnk108;
            float farLength = 1.2f * mAIData.mUnk108;
            if (mAIData.mUnkE6 == 0) {
                if (!GetUnk12A7_20() && GetUnk648() != 0 && GetUnk648()->GetCategory() == 0) {
                    SetUnk12A7_20(1);
                    SetUnkFC0(mAIData.mTarget);
                }
                if (GetUnkFC0() == 0) {
                    SetUnkFC0(mAIData.mTarget);
                }
                atn::Vector3 direction;
                if (mAIData.mTarget != 0) {
                    direction = mAIData.mTarget->GetPosition() - mAIData.mUnkF8;
                } else {
                    direction = mPosition - mAIData.mUnkF8;
                }
                farLength = direction.fn_8000D3A4();
                if (farLength > 0.0f) {
                    direction.fn_800F7FF0();
                }
                float distance = farLength * 0.5f;
                if (distance > nearLength) {
                    distance = nearLength;
                }
                atn::Vector3 position = mAIData.mUnkF8 + direction * distance;
                position.y = mPosition.y;
                atn::Vector3 move = position - mPosition;
                *length = move.fn_8000D3A4();
                if (*length > 0.0f) {
                    move.fn_800F7FF0();
                }
                if (*length < 0.1f) {
                    *length = 0.0f;
                    *rotation = mRotation;
                } else if (*length < 10.0f) {
                    *length = 0.0f;
                    *rotation = atn::fn_80011034(move);
                } else if (*length < 40.0f) {
                    *rotation = atn::fn_80011034(move);
                } else if (*length < 70.0f) {
                    fn_80155790(move);
                } else {
                    mAIData.mUnkE6 = 1;
                    if (mAIData.mUnkE2 == 9) {
                        pointMove.fn_80128930(mAIData.mUnkCC, mPosition, 0);
                    } else if (mAIData.mUnkE2 == 8) {
                        pointMove.fn_80128818(mAIData.mUnk104, mPosition, 0);
                    } else {
                        pointMove.fn_80128A30(mAIData.mUnkF8, mPosition, 8, 0.0f);
                        pointMove.mUnk28 = mAIData.mUnk108;
                    }
                    pointMove.fn_801255C8();
                }
            } else if (mAIData.mUnkE6 == 1) {
                if (GetUnk12A7_20()) {
                    SetUnk12A7_20(0);
                    SetUnkFC0(0);
                }
                pointMove.fn_80126214();
                atn::Vector3 move(pointMove.GetUnk58());
                if (move.GetSquareLength() > 0.0f) {
                    *length = move.fn_8000D3A4();
                    move.fn_800F7FF0();
                    *rotation = atn::fn_80011034(move);
                }
                if (pointMove.GetUnk2C() || (mPosition - mAIData.mUnkF8).GetSquareLength() < farLength * farLength) {
                    mAIData.mUnkE6 = 0;
                }
            }
            if (mAIData.mUnkE2 == 9) {
                if (mAIData.mUnkCC == 0 || !mAIData.mUnkCC->IsUnkD()) {
                    mAIData.mUnkE6 = -1;
                } else {
                    mAIData.mUnkF8 = mAIData.mUnkCC->GetPosition();
                }
            } else if (mAIData.mUnkE2 == 15) {
                if (AIManager::Instance()->fn_80018BAC(this)) {
                    mAIData.mUnkE6 = -1;
                }
            }
            break;
        }
        case 10:
            if (mAIData.mTarget != 0 && mAIData.mUnkE6 == 0) {
                atn::Vector3 direction = mAIData.mTarget->GetPosition() - mPosition;
                if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                    direction.fn_800F7FF0();
                }
                direction.fn_80011410(atn::RotMatrixY(atn::math::DegreeToRadian(45.0f) * (2.0f * (rand() % 2) - 1.0f)));
                fn_80155790(direction);
                mAIData.mUnkE6 = 1;
            } else {
                mAIData.mUnkE0_4000 = 1;
            }
            break;
        case 11:
            if (mAIData.mUnkE6 == 0) {
                GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
                const GameScene::Point* point = scene != 0 ? scene->FindPoint(mAIData.mUnk104) : 0;
                if (point != 0) {
                    mPosition = point->mPosition;
                    mRotation.y = point->mRotationY;
                }
                mAIData.mUnkE6 = 1;
                mAIData.mUnkE0_4000 = 1;
            }
            break;
        case 12:
            if (mAIData.mUnkE6 == 0) {
                GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
                const GameScene::Point* point = scene != 0 ? scene->FindPoint(mAIData.mUnk104) : 0;
                if (point != 0) {
                    pointMove.fn_80128818(mAIData.mUnk104, mPosition, 0);
                    pointMove.mUnk28 = mAIData.mUnk108;
                    pointMove.fn_801255C8();
                    mAIData.mUnkE6 = 1;
                } else {
                    mAIData.mUnkE6 = 2;
                }
            } else if (mAIData.mUnkE6 == 1) {
                pointMove.fn_80126214();
                atn::Vector3 move(pointMove.GetUnk58());
                if (!(atn::fn_80011220(move.GetSquareLength()) < FLT_EPSILON)) {
                    *length = move.fn_8000D3A4();
                    move.fn_800F7FF0();
                    *rotation = atn::fn_80011034(move);
                }
                if (pointMove.GetUnk2C()) {
                    mAIData.mUnkE6 = 2;
                }
            } else {
                mAIData.mUnkE0_4000 = 1;
            }
            break;
        case 13:
            if (mAIData.mUnkE6 == 0) {
                if (mAIData.mUnk10C != 0 && mAIData.mUnk10C->IsUnkD()) {
                    float distance = (mAIData.mUnk10C->GetPosition() - mPosition).fn_8000D3A4();
                    pointMove.fn_80126214();
                    atn::Vector3 move(pointMove.GetUnk58());
                    if (move.GetSquareLength() > 0.01f) {
                        *length = move.fn_8000D3A4() < 1.0f ? move.fn_8000D3A4() : 1.0f;
                        if (1.2f * mAIData.mUnk108 < distance) {
                            float rate = 1.0f + 0.5f * ((distance - 1.2f * mAIData.mUnk108) / (0.8f * mAIData.mUnk108));
                            *speed *= rate < 2.0f ? rate : 2.0f;
                        } else if (mAIData.mUnk108 < distance) {
                            *speed *= 0.5f + 0.5f * ((distance - mAIData.mUnk108) / (0.2f * mAIData.mUnk108));
                        }
                        move.fn_800F7FF0();
                        *rotation = atn::fn_80011034(move);
                    }
                    if (pointMove.GetUnk2C()) {
                        mAIData.mUnkE6 = 2;
                        mAIData.mUnkE0_4000 = 1;
                    }
                    if (distance > 5.0f * mAIData.mUnk108) {
                        pointMove.fn_80128930(mAIData.mUnk10C, mPosition, 0);
                        pointMove.mUnk28 = mAIData.mUnk108;
                        pointMove.fn_801255C8();
                        mAIData.mUnkE6 = 1;
                    }
                } else {
                    mAIData.mUnkE6 = -1;
                    mAIData.mUnkE0_4000 = 1;
                }
            } else if (mAIData.mUnkE6 == 1) {
                if (mAIData.mUnk10C != 0 && mAIData.mUnk10C->IsUnkD()) {
                    pointMove.fn_80126214();
                    atn::Vector3 move(pointMove.GetUnk58());
                    if (move.GetSquareLength() > 0.01f) {
                        *length = move.fn_8000D3A4();
                        move.fn_800F7FF0();
                        *rotation = atn::fn_80011034(move);
                    }
                    if (pointMove.GetUnk2C()) {
                        mAIData.mUnkE6 = 2;
                        mAIData.mUnkE0_4000 = 1;
                    }
                } else {
                    mAIData.mUnkE6 = -1;
                    mAIData.mUnkE0_4000 = 1;
                }
            } else if (mAIData.mUnkE6 == 2) {
                atn::Vector3 direction = mAIData.mUnk10C->GetPosition() - mPosition;
                *length = direction.fn_8000D3A4();
                if (*length < mAIData.mUnk108) {
                    if (*length > 0.01f) {
                        *rotation = atn::fn_80011034(direction.GetNormalize());
                    }
                    *length = 0.0f;
                } else {
                    mAIData.mUnkE6 = 0;
                    mAIData.mUnkE0_4000 = 0;
                    pointMove.fn_80128930(mAIData.mUnk10C, mPosition, 0);
                    pointMove.mUnk28 = 0.8f * mAIData.mUnk108;
                    pointMove.fn_801255C8();
                }
            }
            break;
        case 14:
            if (mAIData.mUnkE6 == 0) {
                atn::Vector3 position;
                float radius;
                if (AIManager::Instance()->fn_80018240(this, &position, &radius)) {
                    mAIData.mUnkE6 = 1;
                    pointMove.fn_80128A30(position, mPosition, 8, 0.0f);
                    pointMove.mUnk28 = 0.75f * radius;
                    pointMove.fn_801255C8();
                } else {
                    mAIData.mUnkE6 = -1;
                    mAIData.mUnkE0_4000 = 1;
                }
            } else if (mAIData.mUnkE6 == 1) {
                pointMove.fn_80126214();
                atn::Vector3 move(pointMove.GetUnk58());
                *speed *= Config::GetInstance()->GetUnk048();
                if (move.GetSquareLength() > 0.01f) {
                    *length = move.fn_8000D3A4();
                    move.fn_800F7FF0();
                    *rotation = atn::fn_80011034(move);
                }
                if (pointMove.GetUnk2C()) {
                    mAIData.mUnkE6 = 2;
                    mAIData.mUnkE0_4000 = 1;
                }
            }
            break;
        case 16:
            if (mAIData.mUnkE6 == 0) {
                atn::Vector3 position;
                if (AIManager::Instance()->fn_80017F18(this, &position)) {
                    mAIData.mUnkE6 = 1;
                    pointMove.fn_80128A30(position, mPosition, 8, 0.0f);
                    pointMove.mUnk28 = 20.0f;
                    pointMove.fn_801255C8();
                } else {
                    mAIData.mUnkE6 = -1;
                    mAIData.mUnkE0_4000 = 1;
                }
            } else if (mAIData.mUnkE6 == 1) {
                pointMove.fn_80126214();
                atn::Vector3 move(pointMove.GetUnk58());
                if (move.GetSquareLength() > 0.01f) {
                    *length = move.fn_8000D3A4();
                    move.fn_800F7FF0();
                    *rotation = atn::fn_80011034(move);
                }
                if (pointMove.GetUnk2C() || (mAIData.mUnk04 % 15 == 0 && !AIManager::Instance()->fn_80018078(this))) {
                    mAIData.mUnkE6 = 2;
                    mAIData.mUnkE0_4000 = 1;
                }
            }
            break;
        case 17:
            mAIData.mUnkF8 = mPosition;
            mAIData.mUnkCC = mAIData.mUnk10C = BattleTask::GetInstance()->fn_8010C948(this);
            if (mAIData.mUnk110 != 0 && mAIData.mUnk110->fn_8013C514()) {
                mAIData.mUnkF8 = mAIData.mUnk110->fn_8013C53C();
                mAIData.mUnk108 = 0.9f * mAIData.mUnk110->fn_8013C544();
            } else if (mAIData.mUnk10C != 0) {
                mAIData.mUnkF8 = mAIData.mUnk10C->GetPosition();
            }
            mAIData.mUnkF8.y = mPosition.y;
            if (mAIData.mUnkE6 == 0) {
                if (!GetUnk12A7_20()) {
                    SetUnk12A7_20(1);
                    SetUnkFC0(mAIData.mTarget);
                }
                atn::Vector3 direction = mAIData.mUnkF8 - mPosition;
                float squareLength = direction.GetSquareLength();
                if (squareLength > 0.0f) {
                    direction.fn_800F7FF0();
                }
                if (squareLength < 0.8f * (0.8f * (mAIData.mUnk108 * mAIData.mUnk108))) {
                    *rotation = atn::fn_80011034(direction);
                    mAIData.mUnkE0_4000 = 1;
                } else {
                    mAIData.mUnkE6 = 1;
                    mAIData.mUnkE0_4000 = 0;
                }
            } else if (mAIData.mUnkE6 == 1) {
                if (!GetUnk12A7_20()) {
                    SetUnk12A7_20(1);
                    SetUnkFC0(mAIData.mTarget);
                }
                atn::Vector3 direction = mAIData.mUnkF8 - mPosition;
                float squareLength = direction.GetSquareLength();
                if (squareLength > 0.0f) {
                    direction.fn_800F7FF0();
                }
                if (squareLength < 0.7f * (0.7f * (mAIData.mUnk108 * mAIData.mUnk108))) {
                    mAIData.mUnkE6 = 0;
                    mAIData.mUnkE0_4000 = 1;
                    *rotation = atn::fn_80011034(direction);
                } else if (squareLength < mAIData.mUnk108 * mAIData.mUnk108) {
                    *length = 1.0f;
                    *rotation = atn::fn_80011034(direction);
                } else {
                    mAIData.mUnkE6 = 2;
                    mAIData.mUnkE0_4000 = 0;
                    if (mAIData.mUnk110 != 0 && mAIData.mUnk110->fn_8013C514()) {
                        pointMove.fn_80128A30(mAIData.mUnkF8, mPosition, 8, 0.0f);
                    } else if (mAIData.mUnk10C != 0) {
                        pointMove.fn_80128930(mAIData.mUnk10C, mPosition, 0);
                    }
                    pointMove.mUnk28 = 0.8f * mAIData.mUnk108;
                    pointMove.fn_801255C8();
                }
            } else if (mAIData.mUnkE6 == 2) {
                if (GetUnk12A7_20()) {
                    SetUnk12A7_20(0);
                    SetUnkFC0(0);
                }
                pointMove.fn_80126214();
                atn::Vector3 move(pointMove.GetUnk58());
                if (move.GetSquareLength() > 0.01f) {
                    *length = 1.0f;
                    move.fn_800F7FF0();
                }
                *rotation = atn::fn_80011034(move);
                if (pointMove.GetUnk2C()) {
                    float distance = (mAIData.mUnkF8 - mPosition).fn_8000D3A4();
                    if (mAIData.mUnk110 != 0 && mAIData.mUnk110->fn_8013C514()) {
                        if (distance > mAIData.mUnk108) {
                            pointMove.fn_80128A30(mAIData.mUnkF8, mPosition, 8, 0.0f);
                            pointMove.mUnk28 = 0.8f * mAIData.mUnk108;
                            pointMove.fn_801255C8();
                        } else {
                            mAIData.mUnkE6 = 1;
                            mAIData.mUnkE0_4000 = 0;
                        }
                    } else if (distance > 2.0f * mAIData.mUnk108) {
                        pointMove.fn_80128930(mAIData.mUnk10C, mPosition, 0);
                        pointMove.mUnk28 = 0.8f * mAIData.mUnk108;
                        pointMove.fn_801255C8();
                    } else {
                        mAIData.mUnkE6 = 1;
                        mAIData.mUnkE0_4000 = 0;
                    }
                }
            }
            break;
        case 20:
        case 21:
        case 22:
            if (mAIData.mUnkE6 == 0) {
                if (mAIData.mUnkF0[0] != -1) {
                    mAIData.mUnkEC--;
                    mModel.SetUnk34C(1);
                    mModel.SetMotionSpeed(0, 1.0f);
                    mModel.SetUnk20(0, 1.0f);
                    mModel.SetMotion(0, mAIData.mUnkF0[0], 0.0f, mAIData.mUnkE0_2000 && mAIData.mUnkEC <= 0, 0, 0.1f, 1);
                    mAIData.mUnkE6++;
                } else {
                    mAIData.mUnkE6 = -1;
                    mAIData.mUnkE0_4000 = 1;
                }
            } else if (mAIData.mUnkE6 > 0) {
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    if (mAIData.mUnkF0[mAIData.mUnkE6] != -1) {
                        mAIData.mUnkEC--;
                        mModel.SetUnk34C(1);
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetUnk20(0, 1.0f);
                        mModel.SetMotion(0, mAIData.mUnkF0[mAIData.mUnkE6], 0.0f,
                                         mAIData.mUnkE0_2000 && mAIData.mUnkEC <= 0, 0, 0.1f, 1);
                        mAIData.mUnkE6++;
                    } else {
                        mAIData.mUnkE6 = -1;
                        mAIData.mUnkE0_4000 = 1;
                    }
                }
            }
            break;
    }
    return 1;
}

// 0x8013C564
void CharaTask::ControlActionSub(float a, const atn::Vector3& b, float c, int d) {
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    if (BattleTask::instance_ != 0 && !mUnk12A4_80) {
        c = fn_8010CA3C(BattleTask::instance_, this, c);
    }
    c *= mMoveSpeed;
    if ((mStatus.mUnk0C & 0x40) == 0x40) {
        c *= MAX(0.3f, 1.0f - (1.0f - (float)mUnkF94 / (float)mUnkF98));
    }
    if (mStatus.fn_8013A16C(0x8000)) {
        c *= 0.5f;
    }
    c *= mStatus.fn_8012DB04();
    if (mCtrlMode == 7) {
        float distance = fn_801279E8(&mPointMove);
        if (distance >= 0.0f && distance < 20.0f) {
            c = MIN(1.2f, c);
        }
    }
    if (GetUnk12A4_80()) {
        mUnk13AC = 0;
        if (mUnkC48 != 0) {
            atn::ColliEntry entry;
            atn::Vector3 end = mPosition;
            atn::Vector3 start = mPosition;
            end.y -= 5.0f;
            start.y += 5.0f;
            if (fn_801404F8()->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
                mUnk12A7_08 = entry.mTransform != 0 && entry.mTransform->mField00 == 0x1A && (mUnk54C & 0x4000000) != 0x4000000;
                if (mUnk12A7_08) {
                    fn_801539E0();
                }
            }
        } else if (mCtrlMode == 6) {
            fn_8013CB68(a, b, c, 0);
        } else {
            fn_80141674(a, b, c);
        }
    } else if (mUnk12A7_08 || mUnk1208 != 0) {
        mUnk13AC = 0;
        c = MIN(0.52f, c);
        fn_8013CB68(a, b, MAX(0.52f, mMoveSpeed * c), 0);
    } else if (mUnkF54 != 0) {
        fn_8013CB68(a, b, MAX(0.6f, mMoveSpeed * 0.6f), 0);
    } else if (mUnk12A7_20 || mUnk12A7_10) {
        mUnk13AC = 0;
        if (mCtrlMode == 6) {
            fn_8013CB68(a, b, c, d);
        } else {
            c *= 0.675f;
            if (mUnkFC0 != 0) {
                fn_80140588(a, b, c);
            } else {
                fn_801426A4(a, b, c);
            }
        }
    } else {
        fn_8013CB68(a, b, c, d);
    }
    if (mCtrlMode != 6) {
        fn_80171F3C(mPosition, mUnk574);
    }
    if (!(atn::fn_80011220(position.x - mPosition.x) < FLT_EPSILON &&
          atn::fn_80011220(position.y - mPosition.y) < FLT_EPSILON &&
          atn::fn_80011220(position.z - mPosition.z) < FLT_EPSILON)) {
        mUnk12A6_40 = 1;
    }
}

// 0x8013CB68
// Does the character collide with what only holds up the player?
static bool HitsPlayerWall(const CharaTask* chara) {
    if (chara->IsPlayer()) {
        return true;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mOption.mMapType == 2 &&
        GameTask::instance_->mOption.mMapId == 25) {
        return GameTask::instance_->mOption.mMapSubId == 2;
    }
    return false;
}

// Is it one of the people of the town that fall over when they are run into?
static bool IsFallingPerson(const CharaTask* chara) {
    std::string name = atn::FileGetLeaf(chara->mModel.fn_8008B130());
    if (name == "np131_a00.model" || name == "np206_a00.model" || name == "np038_f00.model" ||
        name == "np131_a01.model" || name == "np206_a01.model" || name == "np038_f01.model") {
        return true;
    }
    return false;
}

void CharaTask::fn_8013CB68(float a, const atn::Vector3& direction, float moveSpeed, int b) {
    if (mCtrlMode == 6 && mUnk560 == 2) {
        mUnk54C &= ~0x180;
    }
    if (fn_8013C404(0x80)) {
        moveSpeed *= 0.3f;
    }
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    if (mUnkF54 != 0) {
        rotation.y += (float)M_PI;
    }
    float angle = atn::NormalizeAngle(direction.y - rotation.y);
    float step = atn::RenderConfig::instance_->mFrameStep * mModel.mUnk350;
    moveSpeed *= step;
    float y = rotation.y;
    float turn = GetTurn(angle);
    rotation.y = atn::NormalizeAngle(y + turn);
    mUnk570 *= 0.85f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (a > 1.0f) {
        a = 1.0f;
    }
    float speed;
    if (a > 0.4f) {
        speed = (a - 0.4f) / 0.6f * moveSpeed;
        float limit = 0.25f;
        if (mUnk570 < 0.5f) {
            limit = 0.0f;
        }
        float rate = atn::fn_80011220(angle / (float)M_PI) - limit;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        speed *= 1.0f - 1.5f * (rate / (1.0f - limit));
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else {
        speed = 0.0f;
    }
    mUnk580 += 0.25f * (0.7f * angle) - 0.4f * mUnk580;
    if (atn::fn_80011220(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mUnk570 += 0.26f * speed - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x -= mUnk574.x * MIN(1.0f, 0.7f * step);
    mUnk574.z -= mUnk574.z * MIN(1.0f, 0.7f * step);
    atn::Vector3 velocity;
    velocity.x = mUnk570 * (float)sin(rotation.y);
    velocity.y = 0.0f;
    velocity.z = mUnk570 * (float)cos(rotation.y);
    velocity.x *= MIN(1.0f, step);
    velocity.y *= MIN(1.0f, step);
    velocity.z *= MIN(1.0f, step);
    if (mStatus.mUnkE8.fn_801404E0(0x40)) {
        mUnk574.y -= -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    } else if (!mStatus.mUnkE8.fn_801404E0(1) && !fn_8013C404(0x200000)) {
        if (!(mUnk12A7_04 && mCtrlMode == 6 &&
              ((mUnk560 >= 0xD && mUnk560 <= 0xF) || (mUnk560 >= 0x1D && mUnk560 <= 0x1E) || mUnk560 == 0xB ||
               mUnk560 == 0x32))) {
            mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
            if (mUnk574.y < 0.0f) {
                mUnk574.y = MIN(mUnk574.y, -0.4f);
            }
        }
    }
    velocity.x += mUnk6B8.x * MIN(1.0f, step);
    velocity.z += mUnk6B8.z * MIN(1.0f, step);
    velocity.y += mUnk6B8.y;
    mUnk6B8 -= atn::Vector3(mUnk6B8.x * MIN(1.0f, (1.0f - 0.8f) * step), mUnk6B8.y * MIN(1.0f, (1.0f - 0.8f) * step),
                            mUnk6B8.z * MIN(1.0f, (1.0f - 0.8f) * step));
    mUnk6B8.y = 0.0f;
    if (!(mUnk6B8.fn_8000D3A4() >= 0.1f)) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    velocity += mUnk574 * step;
    if (velocity.y < -6.0f) {
        velocity.y = -6.0f;
    }
    bool collides = true;
    if (IsUnkF() || TownTask::instance_ != 0) {
        if (mUnk12A6_10) {
            collides = false;
        }
        float distance = (atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength();
        if (distance > 450.0f * 450.0f) {
            collides = false;
        } else if (distance > 200.0f * 200.0f && (mUnk80 + mUnk1390) % 2 != 0) {
            collides = false;
        }
    }
    if (mUnk12AA_02) {
        collides = false;
    }
    if (TownTask::instance_ != 0 && collides && !fn_805B96AC(TownTask::instance_, mPosition)) {
        collides = false;
    }
    bool canTurn = true;
    if (collides) {
        if (mUnk610 > 3) {
            atn::Vector3 bottom = position;
            atn::Vector3 top = position;
            top.y += mUnk5B4;
            if (mStatus.mUnkE8.fn_801404E0(0x40)) {
                bottom = top;
                top = position;
            }
            atn::Vector3 ground;
            if (fn_801404F8()->fn_8004ECC0(&ground, top, bottom, fn_80179D44() | 0x80000000, &mColliCapsule, 0)) {
                position.y = ground.y;
            } else if (!mStatus.mUnkE8.fn_801404E0(0x40)) {
                top.y += mUnk5B4;
                if (fn_801404F8()->fn_8004ECC0(&ground, top, bottom, fn_80179D44() | 0x80000000, &mColliCapsule, 0)) {
                    position.y = ground.y;
                }
            }
        }
        atn::ColliEntry entry;
        atn::Vector3 start = position;
        atn::Sphere sphere = fn_80176548(position);
        if (mUnk12AB_01) {
            b = 1;
        }
        unsigned int mask = (b != 0 ? 0x80000000 : 0) | fn_80179D44();
        if (HitsPlayerWall(this)) {
            mask |= 0x2000000;
        }
        int hit = fn_801404F8()->fn_8004D388(&entry, sphere.mCenter, velocity, sphere.mRadius, mask, &mColliCapsule, 0);
        if (fn_8013C404(0x200)) {
            velocity.y = 0.0f;
            position += velocity;
        } else {
            position = entry.mPosition;
            position -= mUnk5A4;
            if (mStatus.mUnkE8.fn_801404E0(0x40)) {
                position.y += sphere.mRadius;
            } else {
                position.y -= sphere.mRadius;
            }
        }
        if (hit) {
            if ((entry.mUnk3C & 1) == 1) {
                velocity.y = 0.0f;
            }
            if (mStatus.mUnkE8.fn_801404E0(0x40) && (entry.mUnk3C & 0x100) == 0x100) {
                velocity.y = 0.0f;
            }
            if ((entry.mUnk3C & 4) == 4) {
                velocity.y = MAX(velocity.y, -3.0f);
                mUnk54C |= 0x80;
                if ((entry.mUnk3C & 8) == 8 && (entry.mUnk3C & 1) == 1 && velocity.GetSquareLength() > 0.1f &&
                    !mStatus.mUnkE8.fn_801404E0(8)) {
                    mUnk54C |= 0x100;
                }
            }
            if ((entry.mUnk3C & 0x40) == 0x40) {
                mUnk54C |= 0x20000;
                mUnk13A0 = entry.mUnk44;
            }
            if ((entry.mUnk3C & 0x80) == 0x80) {
                mUnk54C |= 0x40000;
                mUnk13A0 = entry.mUnk44;
            }
            if ((entry.mUnk3C & 0x200) == 0x200) {
                mUnk54C |= 0x100000;
                mUnk13A0 = entry.mUnk44;
            }
        }
        mUnk12A7_08 = entry.IsAttribute(0x1A) && !fn_8013C404(0x4000000);
        if (fn_8013C404(0x200000)) {
            mUnk12A7_08 = 1;
        }
        mUnk634 = entry.GetAttribute();
        if (hit && (entry.mUnk3C & 2) == 2 && mCtrlMode == 7) {
            mUnk141C = MIN(1.0f + mUnk141C, 90.0f);
            if (!mUnk12AB_01 && mUnk141C > 45.0f) {
                mUnk12AB_01 = 1;
            }
        } else {
            if (mUnk141C > 0.0f) {
                mUnk141C = MAX(mUnk141C - 0.7f, 0.0f);
            }
            if (mUnk12AB_01 && mUnk141C <= 15.0f) {
                mUnk12AB_01 = 0;
            }
        }
        if (hit && (entry.mUnk3C & 2) == 2) {
            CharaTask* other = static_cast<CharaTask*>(entry.mOwner->GetOwner());
            if (mType == 0 && mUnk648 != 0 && mAIData.mUnkC0 == 0 && GameTask::instance_ != 0 && other->mType == 3 &&
                GameTask::instance_->GetGlobalFlag(1000) >= 48) {
                GameTask::instance_->fn_803750E4(306);
            }
            if ((mType == 0 || mType == 2) && mUnk648 == 0) {
                bool push = true;
                int heavy = 0;
                if (other->mCtrlMode == 6 && other->mUnk560 == 0x44 &&
                    !static_cast<chr::ControlPushedDown*>(other->mControl.get())->fn_801C59D4()) {
                    push = false;
                }
                if (mUnk570 < 0.8f) {
                    push = false;
                }
                if (other->mType == 2) {
                    if (other->mUnk60->mUnk24 == 53) {
                        if (!static_cast<ChaserNpc*>(other)->IsPushable()) {
                            push = false;
                        }
                    } else {
                        push = false;
                    }
                }
                if ((other->mUnk137C & 1) == 1 && !(mCtrlMode == 7 && (mPointMove.mUnk48 & 0x80) == 0x80)) {
                    push = false;
                }
                if (mCtrlMode == 6) {
                    push = false;
                }
                if (other->fn_8016D3F8()) {
                    push = false;
                }
                if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
                    if (other->mType == 0 || other->mType == 3) {
                        push = false;
                    }
                    if (other->fn_8016F3D0(this, 1)) {
                        push = false;
                    }
                    if (mType == 0 && other->mType == 3) {
                        if (push) {
                            const atn::Vector3& way = (other->mPosition - start).GetNormalize();
                            if (other->mCtrlMode != 6 || other->mUnk560 == 0x68) {
                                other->mUnk13F8 += 2;
                                if (other->mUnk13F8 > 6) {
                                    other->SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                                                                 chr::ControlPushedAvoid(other, way, this));
                                }
                            }
                        }
                        push = false;
                    }
                }
                if (push && mType == 0 && IsFallingPerson(other) &&
                    !(mCtrlMode == 7 && (mPointMove.mUnk48 & 0x80) == 0x80) &&
                    !(GameTask::instance_ != 0 && GameTask::instance_->fn_803761DC() >= 2)) {
                    if (GameTask::instance_ != 0 && GameTask::instance_->fn_803761DC() == 1) {
                        atn::Vector3 way = (other->mPosition - start).GetNormalize();
                        if (mCtrlMode == 1) {
                            const atn::Vector3& back = (-way + fn_8014052C()).GetNormalize();
                            SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                                                  chr::ControlPushedDown(this, back, 1, 0, 0));
                        }
                    } else {
                        atn::Vector3 way = (other->mPosition - start).GetNormalize();
                        if (mCtrlMode == 1) {
                            const atn::Vector3& back = (-way + fn_8014052C()).GetNormalize();
                            SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                                                  chr::ControlPushedDown(this, back, 1, 0, 0));
                        }
                        return;
                    }
                }
                if (push) {
                    if ((other->IsUnkF() && other->mAIData.mUnkE0_8000) ||
                        (other->IsUnkL() && (other->mUnk137C & 0x8000) == 0x8000)) {
                        heavy = 1;
                    }
                    atn::Vector3 way = (other->mPosition - start).GetNormalize();
                    int isPlayer = IsPlayer();
                    other->SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                                                 chr::ControlPushedDown(other, way, 0, heavy, isPlayer));
                    if (mType == 0 && ChaserNpc::GetInstance() != 0 && ChaserNpc::GetInstance()->GetState() != 0) {
                        if (Config::instance_->mChaseNpc.mPlayerHit) {
                            SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                                                  chr::ControlPushedDown(this, -way, 1, heavy, 0));
                        }
                    } else if (mType == 2 && ChaserNpc::GetInstance() != 0 && ChaserNpc::GetInstance()->GetState() != 0) {
                        if (Config::instance_->mChaseNpc.mRunnerHit) {
                            SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                                                  chr::ControlPushedDown(this, -way, 1, heavy, 0));
                        }
                    } else if (mType == 2 && mUnk60->mUnk24 == 53) {
                        const atn::Vector3& back = (-way + fn_8014052C()).GetNormalize();
                        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlPushedDown(this, back, 1, 0, 0));
                    }
                    return;
                }
            }
        }
        bool fall = false;
        if ((!hit || (entry.mUnk3C & 1) != 1) && !mStatus.mUnkE8.fn_801404E0(0x20) && !fn_8013C404(0x200000) &&
            !IsUnkF() && mCtrlMode != 6) {
            atn::Vector3 top = position;
            atn::Vector3 bottom = position;
            top.y += 3.0f;
            bottom.y -= 7.0f;
            if (!fn_801404F8()->fn_8004ED34(0, top, bottom, 0x80000000, &mColliCapsule, 0)) {
                fall = true;
            }
            if (fn_8013C404(2) && bottom.y < 0.0f) {
                fall = false;
            }
        }
        if (fall) {
            mUnk630++;
            if (mUnk630 > 1) {
                atn::Vector3 center = position;
                atn::Vector3 move(0.0f, -3.0f, 0.0f);
                if (!fn_8004D314(fn_801404F8(), 0, center, move, 3.0f, 0x80000000, 0, 0)) {
                    StartDropDown(velocity);
                } else {
                    mUnk630 = 0;
                }
            }
        } else {
            mUnk630 = 0;
            if (hit && ((entry.mUnk3C & 0x400) == 0x400 || Config::instance_->mPlayer.mWallMountleTest)) {
                if (fn_801749EC(position, velocity)) {
                    canTurn = false;
                }
            }
        }
        atn::Vector3 move = velocity + (position - start);
        float lean = 0.0f;
        if (move.GetSquareLength() > 0.001f && speed > 0.001f) {
            lean = atn::NormalizeAngle(atn::fn_80011034(move.GetNormalize()).y - mRotation.y);
        }
        lean *= 2.0f;
        mUnk584 = MAX(MIN(mUnk584 - 0.5f * lean, (float)M_PI / 3.0f), -(float)M_PI / 3.0f);
        mUnk584 *= 0.9f;
        mUnk610 = 0;
        if (mUnk648 != 0) {
            if (!fn_80172EFC(position, velocity)) {
                if (fn_801720AC(position, velocity)) {
                    canTurn = false;
                } else if (mStatus.fn_8013A16C(0x2000000) && (mCtrlMode == 1 || mCtrlMode == 2) &&
                           !fn_8013C404(0x1000000) && !mUnk12A7_08 &&
                           (mUnk574.GetSquareLength() > 1.0f || mUnk570 > 0.5f)) {
                    if (mUnk1208 != 0) {
                        gmk::ScriptParam param;
                        param.mState = 3;
                        param.mUnk10 = this;
                        mUnk1208->ScriptTrigger(&param);
                        mUnk1208->SetUnk520(0xFF);
                        mUnk1208 = 0;
                    }
                    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSlip(this, 0));
                    return;
                }
            }
        } else if (!(mCtrlMode == 6 && (mUnk560 == 0x3C || mUnk560 == 0x3D))) {
            if (fn_80174104(position, velocity)) {
                return;
            }
            if (fn_801720AC(position, velocity)) {
                canTurn = false;
            }
        }
    } else {
        velocity.y = 0.0f;
        if (mCtrlMode == 2 && mAIData.mPointMove.fn_80125474()) {
            float length = velocity.fn_8000D3A4();
            float distance = mAIData.mPointMove.GetUnk58().fn_801C3910();
            if (length > 0.0001f && distance > 0.0001f) {
                velocity.y = mAIData.mPointMove.GetUnk58().y / (distance / length);
            }
        } else if (mCtrlMode == 7 && mPointMove.fn_80125474()) {
            float length = velocity.fn_8000D3A4();
            float distance = mPointMove.GetUnk58().fn_801C3910();
            if (length > 0.0001f && distance > 0.0001f) {
                velocity.y = mPointMove.GetUnk58().y / (distance / length);
            }
        }
        position += velocity;
        velocity.y = 0.0f;
        mUnk610++;
    }
    if (fn_8013C404(2) && position.y < 0.0f) {
        position.y = 0.0f;
        velocity.y = 0.0f;
    }
    mPosition = position;
    if (canTurn) {
        mRotation = rotation;
        if (mUnkF54 != 0) {
            mRotation.y -= (float)M_PI;
        }
    }
    mUnk574 = velocity;
}

// 0x80140588
void CharaTask::fn_80140588(float a, const atn::Vector3& direction, float moveSpeed) {
    float step = atn::RenderConfig::instance_->mFrameStep * mModel.mUnk350;
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    atn::NormalizeAngle(direction.y - rotation.y);
    mUnk570 *= 0.85f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (a > 1.0f) {
        a = 1.0f;
    }
    float speed;
    if (a > 0.4f) {
        speed = (a - 0.4f) / 0.6f * moveSpeed * 1.5f;
    } else {
        speed = 0.0f;
    }
    atn::Vector3 velocity;
    velocity.x = speed * (float)sin(direction.y);
    velocity.y = 0.0f;
    velocity.z = speed * (float)cos(direction.y);
    velocity *= step;
    mUnk570 += 0.26f * speed - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x -= mUnk574.x * MIN(1.0f, 0.7f * step);
    mUnk574.z -= mUnk574.z * MIN(1.0f, 0.7f * step);
    if (!mStatus.mUnkE8.fn_801404E0(1) && !fn_8013C404(0x200000)) {
        mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    velocity.x += mUnk6B8.x * step;
    velocity.z += mUnk6B8.z * step;
    velocity.y += mUnk6B8.y;
    mUnk6B8 -= atn::Vector3(mUnk6B8.x * MIN(1.0f, (1.0f - 0.8f) * step), mUnk6B8.y * MIN(1.0f, (1.0f - 0.8f) * step),
                            mUnk6B8.z * MIN(1.0f, (1.0f - 0.8f) * step));
    mUnk6B8.y = 0.0f;
    if (!(mUnk6B8.fn_8000D3A4() >= 0.1f)) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    velocity += mUnk574;
    if (velocity.y < -6.0f) {
        velocity.y = -6.0f;
    }
    bool canTurn = true;
    if ((atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength() < 450.0f * 450.0f) {
        atn::ColliEntry entry;
        atn::Vector3 start = position;
        atn::Sphere sphere = fn_80176548(position);
        unsigned int mask = fn_80179D44();
        if (HitsPlayerWall(this)) {
            mask |= 0x2000000;
        }
        int hit = fn_801404F8()->fn_8004D388(&entry, sphere.mCenter, velocity, sphere.mRadius, mask, &mColliCapsule, 0);
        if (fn_8013C404(0x200)) {
            velocity.y = 0.0f;
            position += velocity;
        } else {
            position = entry.mPosition;
            position -= mUnk5A4;
            position.y -= sphere.mRadius;
        }
        if (hit) {
            if ((entry.mUnk3C & 1) == 1) {
                velocity.y = 0.0f;
            }
            if ((entry.mUnk3C & 4) == 4 && (entry.mUnk3C & 8) == 8 && (entry.mUnk3C & 1) == 1 &&
                velocity.GetSquareLength() > 0.1f && !mStatus.mUnkE8.fn_801404E0(8)) {
                mUnk54C |= 0x100;
            }
            if ((entry.mUnk3C & 0x40) == 0x40) {
                mUnk54C |= 0x20000;
                mUnk13A0 = entry.mUnk44;
            }
            if ((entry.mUnk3C & 0x80) == 0x80) {
                mUnk54C |= 0x40000;
                mUnk13A0 = entry.mUnk44;
            }
            if ((entry.mUnk3C & 0x200) == 0x200) {
                mUnk54C |= 0x100000;
                mUnk13A0 = entry.mUnk44;
            }
        }
        mUnk12A7_08 = entry.IsAttribute(0x1A) && !fn_8013C404(0x4000000);
        if (fn_8013C404(0x200000)) {
            mUnk12A7_08 = 1;
        }
        mUnk634 = entry.GetAttribute();
        bool fall = false;
        if ((!hit || (entry.mUnk3C & 1) != 1) && !mStatus.mUnkE8.fn_801404E0(0x20) && !fn_8013C404(0x200000) &&
            !IsUnkF() && mCtrlMode != 6) {
            atn::Vector3 top = position;
            atn::Vector3 bottom = position;
            top.y += 3.0f;
            bottom.y -= 7.0f;
            if (!fn_801404F8()->fn_8004ED34(0, top, bottom, 0x80000000, &mColliCapsule, 0)) {
                fall = true;
            }
            if (fn_8013C404(2) && bottom.y < 0.0f) {
                fall = false;
            }
        }
        if (fall) {
            mUnk630++;
            if (mUnk630 > 1) {
                atn::Vector3 center = position;
                atn::Vector3 move(0.0f, -3.0f, 0.0f);
                if (!fn_8004D314(fn_801404F8(), 0, center, move, 3.0f, 0x80000000, 0, 0)) {
                    StartDropDown(velocity);
                } else {
                    mUnk630 = 0;
                }
            }
        } else {
            mUnk630 = 0;
            if (hit && ((entry.mUnk3C & 0x400) == 0x400 || Config::instance_->mPlayer.mWallMountleTest)) {
                fn_801749EC(position, velocity);
            }
        }
        if (fn_801720AC(position, velocity)) {
            canTurn = false;
        } else if (mStatus.fn_8013A16C(0x2000000) && (mCtrlMode == 1 || mCtrlMode == 2) && !fn_8013C404(0x1000000) &&
                   !mUnk12A7_08 && (mUnk574.GetSquareLength() > 1.0f || mUnk570 > 0.5f)) {
            if (mUnk1208 != 0) {
                gmk::ScriptParam param;
                param.mState = 3;
                param.mUnk10 = this;
                mUnk1208->ScriptTrigger(&param);
                mUnk1208->SetUnk520(0xFF);
                mUnk1208 = 0;
            }
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSlip(this, 0));
            return;
        }
    } else {
        velocity.y = 0.0f;
        if (mAIData.mPointMove.fn_80125474()) {
            float length = velocity.fn_8000D3A4();
            float distance = mAIData.mPointMove.GetUnk58().fn_801C3910();
            if (length > 0.0001f && distance > 0.0001f) {
                velocity.y = mAIData.mPointMove.GetUnk58().y / (distance / length);
            }
        }
        position += velocity;
        mUnk610++;
    }
    if (fn_8013C404(2) && position.y < 0.0f) {
        position.y = 0.0f;
        velocity.y = 0.0f;
    }
    atn::Vector3 look(mUnkFC0->mPosition.x - position.x, 0.0f, mUnkFC0->mPosition.z - position.z);
    if (atn::fn_80011220(look.GetSquareLength()) < FLT_EPSILON) {
        look.Set(0.0f, 0.0f, 0.1f);
    }
    look.fn_800F7FF0();
    atn::DirectionToRotation(look);
    float angle = atn::NormalizeAngle(look.y - rotation.y);
    float y = rotation.y;
    float turn = GetTurn(angle);
    rotation.y = y + MIN(angle, MAX(0.5f, turn));
    mUnk580 += 0.25f * (0.7f * angle) - 0.4f * mUnk580;
    if (atn::fn_80011220(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mPosition = position;
    if (canTurn) {
        mRotation = rotation;
    }
    mUnk574 = velocity;
}

// 0x80141674
void CharaTask::fn_80141674(float a, const atn::Vector3& direction, float moveSpeed) {
    float step = atn::RenderConfig::instance_->mFrameStep * mModel.mUnk350;
    atn::Vector3 move(0.0f, 0.0f, 1.0f);
    move.fn_80011410(atn::RotMatrixY(direction.y));
    float dot = move.fn_801A03E8(mUnkC14);
    atn::Vector3 side = mUnkC14.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    const atn::Vector3* corner = 0;
    int from = 0;
    int to = 0;
    if (dot < -0.5f) {
        move = -mUnkC14;
        corner = &mUnkC20;
        mUnk12A4_20 = 0;
        from = mUnkC38 - 1;
        to = mUnkC3C - 1;
    } else if (dot > 0.5f) {
        move = mUnkC14;
        corner = &mUnkC2C;
        mUnk12A4_20 = 1;
        from = mUnkC3C - 1;
        to = mUnkC38 - 1;
    } else {
        move.Set(0.0f, 0.0f, 0.0f);
    }
    if (corner != 0) {
        atn::Vector3 distance = position - *corner;
        if (distance.GetSquareLength() < (distance + move).GetSquareLength()) {
            GameScene::HideWall edge;
            move = *corner - position;
            if (fn_8036DB24(GameTask::instance_, &edge, this, from, to, &move)) {
                fn_801539E0();
                fn_80153698(edge, 1);
            }
        }
    }
    mUnk570 = 0.0f;
    mUnk574.x = 0.0f;
    mUnk574.z = 0.0f;
    if (a > 1.0f) {
        a = 1.0f;
    }
    float speed;
    if (a > 0.4f) {
        speed = (a - 0.4f) / 0.6f * moveSpeed * 0.5f;
    } else {
        speed = 0.0f;
    }
    move *= speed * step;
    float length = move.fn_8000D3A4();
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    if (length > 0.0f) {
        if (mUnk12A4_40) {
            int motionNo = mUnk12A4_20 ? mUnk484[9] : mUnk484[10];
            mModel.SetMotion(0, motionNo, 0.0f, 1, 0, 0.1f, 1);
        } else if (GetUnk12A7_20()) {
            int motionNo = 440;
            if (mUnk12A4_20) {
                motionNo = 439;
            }
            mModel.SetMotion(0, motionNo, 0.0f, 1, 0, 0.1f, 1);
        } else {
            int motionNo = mUnk12A4_20 ? mUnk484[11] : mUnk484[12];
            mModel.SetMotion(0, motionNo, 0.0f, 1, 0, 0.1f, 1);
        }
    } else {
        if (mUnk12A4_40) {
            int motionNo = mUnk12A4_20 ? mUnk484[5] : mUnk484[6];
            mModel.SetMotion(0, motionNo, 0.0f, 1, 0, 0.1f, 1);
        } else if (GetUnk12A7_20()) {
            mModel.SetMotion(0, 441, 0.0f, 1, 0, 0.1f, 1);
        } else {
            int motionNo = mUnk12A4_20 ? mUnk484[7] : mUnk484[8];
            mModel.SetMotion(0, motionNo, 0.0f, 1, 0, 0.1f, 1);
        }
    }
    mUnk580 = 0.0f;
    mUnk584 = 0.0f;
    rotation.y = atn::NormalizeAngle(atn::fn_80011034(side).y);
    atn::Vector3 velocity = move;
    if (!mStatus.mUnkE8.fn_801404E0(1) && !fn_8013C404(0x200000)) {
        mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    velocity.x += mUnk574.x;
    velocity.y += mUnk574.y;
    velocity.z += mUnk574.z;
    if (velocity.y < -6.0f) {
        velocity.y = -6.0f;
    }
    atn::ColliEntry entry;
    atn::Vector3 start = position;
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrixY(mRotation.y));
    atn::Sphere sphere = fn_80176548(position);
    sphere.mCenter -= front * 2.5f;
    sphere.mRadius = 3.0f;
    unsigned int mask = fn_80179D44() | 0x80000000;
    int hit = fn_801404F8()->fn_8004D388(&entry, sphere.mCenter, velocity, sphere.mRadius, mask, &mColliCapsule, 0);
    position = entry.mPosition;
    position -= sphere.mCenter - start;
    position.y = start.y;
    velocity.y = 0.0f;
    atn::ColliEntry wall;
    mask = fn_80179D44() | 0x40000000;
    sphere = fn_80176548(position);
    sphere.mRadius = mColliCapsule.GetRadius();
    sphere.mCenter += front * 2.0f;
    if (fn_801404F8()->fn_8004D388(&wall, sphere.mCenter, atn::Vector3(0.0f, 0.0f, 0.0f), sphere.mRadius, mask,
                                   &mColliCapsule, 0)) {
        position = wall.mPosition - front * 2.0f;
        position.y = start.y;
    }
    if (hit) {
        if ((entry.mUnk3C & 0x40) == 0x40) {
            mUnk54C |= 0x20000;
            mUnk13A0 = entry.mUnk44;
        }
        if ((entry.mUnk3C & 0x80) == 0x80) {
            mUnk54C |= 0x40000;
            mUnk13A0 = entry.mUnk44;
        }
        if ((entry.mUnk3C & 0x200) == 0x200) {
            mUnk54C |= 0x100000;
            mUnk13A0 = entry.mUnk44;
        }
    }
    mPosition = position;
    mRotation = rotation;
    mUnk574.y = velocity.y;
    atn::ColliSegment segment;
    segment.mStart = mUnkC20;
    segment.mEnd = mUnkC2C;
    segment.mEnd.y = segment.mStart.y;
    atn::Vector3 nearest;
    atn::fn_80050A1C(mPosition, segment, &nearest);
    mPosition = nearest;
    float width = (mUnkC20 - mUnkC2C).fn_801C3910();
    mPosition.y = (mUnkC20 - nearest).fn_801C3910() / width * (mUnkC2C.y - mUnkC20.y) + mUnkC20.y;
    atn::Vector3 top = mPosition;
    atn::Vector3 bottom = mPosition;
    top.y += 5.0f;
    bottom.y -= 5.0f;
    if (fn_801404F8()->fn_8004ED34(&entry, top, bottom, fn_80179D44() | 0x80000000, 0, 0)) {
        mPosition.y = entry.mUnk04.y;
        mUnk12A7_08 = entry.IsAttribute(0x1A) && !fn_8013C404(0x4000000);
        if (mUnk12A7_08) {
            fn_801539E0();
        }
    }
}

// 0x801426A4
void CharaTask::fn_801426A4(float a, const atn::Vector3& direction, float moveSpeed) {
    float angle = 0.0f;
    float step = atn::RenderConfig::instance_->mFrameStep * mModel.mUnk350;
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    rotation.y = direction.y;
    mUnk570 *= 0.85f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (a > 1.0f) {
        a = 1.0f;
    }
    float speed;
    if (a > 0.4f) {
        speed = (a - 0.4f) / 0.6f * moveSpeed * 1.5f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else {
        speed = 0.0f;
        if (!(atn::fn_80011220(mUnk574.GetSquareLength()) < FLT_EPSILON)) {
            atn::Vector3 move = mUnk574;
            move.fn_800F7FF0();
            rotation.y = atn::fn_80011034(move).y;
        }
    }
    mUnk580 += 0.25f * (0.7f * angle) - 0.4f * mUnk580;
    if (atn::fn_80011220(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mUnk570 += 0.26f * speed - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x -= mUnk574.x * MIN(1.0f, 0.7f * step);
    mUnk574.z -= mUnk574.z * MIN(1.0f, 0.7f * step);
    atn::Vector3 velocity;
    velocity.x = mUnk570 * (float)sin(rotation.y);
    velocity.y = 0.0f;
    velocity.z = mUnk570 * (float)cos(rotation.y);
    velocity *= step;
    if (mStatus.mUnkE8.fn_801404E0(0x40)) {
        mUnk574.y -= -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    } else if (!mStatus.mUnkE8.fn_801404E0(1) && !fn_8013C404(0x200000)) {
        mUnk574.y += -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    }
    velocity += mUnk6B8;
    mUnk6B8 -= atn::Vector3(mUnk6B8.x * MIN(1.0f, (1.0f - 0.8f) * step), mUnk6B8.y * MIN(1.0f, (1.0f - 0.8f) * step),
                            mUnk6B8.z * MIN(1.0f, (1.0f - 0.8f) * step));
    mUnk6B8.y = 0.0f;
    if (!(mUnk6B8.fn_8000D3A4() >= 0.1f)) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    velocity += mUnk574;
    if (velocity.y < -6.0f) {
        velocity.y = -6.0f;
    }
    if ((atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength() < 450.0f * 450.0f) {
        if (mUnk610 > 4) {
            atn::Vector3 bottom = position;
            atn::Vector3 top = position;
            top.y += mUnk5B4;
            if (mStatus.mUnkE8.fn_801404E0(0x40)) {
                bottom = top;
                top = position;
            }
            atn::Vector3 hit;
            if (fn_801404F8()->fn_8004ECC0(&hit, top, bottom, fn_80179D44() | 0x80000000, &mColliCapsule, 0)) {
                position.y = hit.y;
            }
        }
        atn::ColliEntry entry;
        atn::Vector3 start = position;
        atn::Sphere sphere = fn_80176548(position);
        unsigned int mask = fn_80179D44();
        if (HitsPlayerWall(this)) {
            mask |= 0x2000000;
        }
        int hit = fn_801404F8()->fn_8004D388(&entry, sphere.mCenter, velocity, sphere.mRadius, mask, &mColliCapsule, 0);
        if (fn_8013C404(0x200)) {
            velocity.y = 0.0f;
            position += velocity;
        } else {
            position = entry.mPosition;
            position -= mUnk5A4;
            if (mStatus.mUnkE8.fn_801404E0(0x40)) {
                position.y += sphere.mRadius;
            } else {
                position.y -= sphere.mRadius;
            }
        }
        if (hit) {
            if ((entry.mUnk3C & 1) == 1) {
                velocity.y = 0.0f;
            }
            if (mStatus.mUnkE8.fn_801404E0(0x40) && (entry.mUnk3C & 0x100) == 0x100) {
                velocity.y = 0.0f;
            }
            if ((entry.mUnk3C & 4) == 4 && (entry.mUnk3C & 8) == 8 && (entry.mUnk3C & 1) == 1 &&
                velocity.GetSquareLength() > 0.1f && !mStatus.mUnkE8.fn_801404E0(8)) {
                mUnk54C |= 0x100;
            }
            if ((entry.mUnk3C & 0x40) == 0x40) {
                mUnk54C |= 0x20000;
                mUnk13A0 = entry.mUnk44;
            }
            if ((entry.mUnk3C & 0x80) == 0x80) {
                mUnk54C |= 0x40000;
                mUnk13A0 = entry.mUnk44;
            }
            if ((entry.mUnk3C & 0x200) == 0x200) {
                mUnk54C |= 0x100000;
                mUnk13A0 = entry.mUnk44;
            }
        }
        mUnk12A7_08 = entry.IsAttribute(0x1A) && !fn_8013C404(0x4000000);
        if (fn_8013C404(0x200000)) {
            mUnk12A7_08 = 1;
        }
        mUnk634 = entry.GetAttribute();
        bool fall = false;
        if ((!hit || (entry.mUnk3C & 1) != 1) && !mStatus.mUnkE8.fn_801404E0(0x20) && !fn_8013C404(0x200000) &&
            !IsUnkF() && mCtrlMode != 6) {
            atn::Vector3 top = position;
            atn::Vector3 bottom = position;
            top.y += 3.0f;
            bottom.y -= 7.0f;
            if (!fn_801404F8()->fn_8004ED34(0, top, bottom, 0x80000000, &mColliCapsule, 0)) {
                fall = true;
            }
            if (fn_8013C404(2) && bottom.y < 0.0f) {
                fall = false;
            }
        }
        if (fall) {
            mUnk630++;
            if (mUnk630 > 1) {
                atn::Vector3 center = position;
                atn::Vector3 move(0.0f, -3.0f, 0.0f);
                if (!fn_8004D314(fn_801404F8(), 0, center, move, 3.0f, 0x80000000, 0, 0)) {
                    StartDropDown(velocity);
                } else {
                    mUnk630 = 0;
                }
            }
        } else {
            mUnk630 = 0;
            if (hit && ((entry.mUnk3C & 0x400) == 0x400 || Config::instance_->mPlayer.mWallMountleTest)) {
                fn_801749EC(position, velocity);
            }
        }
        mUnk610 = 0;
        if (!fn_801720AC(position, velocity) && mStatus.fn_8013A16C(0x2000000) &&
            (mCtrlMode == 1 || mCtrlMode == 2) && !fn_8013C404(0x1000000) && !mUnk12A7_08 &&
            (mUnk574.GetSquareLength() > 1.0f || mUnk570 > 0.5f)) {
            if (mUnk1208 != 0) {
                gmk::ScriptParam param;
                param.mState = 3;
                param.mUnk10 = this;
                mUnk1208->ScriptTrigger(&param);
                mUnk1208->SetUnk520(0xFF);
                mUnk1208 = 0;
            }
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSlip(this, 0));
            return;
        }
    } else {
        velocity.y = 0.0f;
        if (mAIData.mPointMove.fn_80125474()) {
            float length = velocity.fn_8000D3A4();
            float distance = mAIData.mPointMove.GetUnk58().fn_801C3910();
            if (length > 0.0001f && distance > 0.0001f) {
                velocity.y = mAIData.mPointMove.GetUnk58().y / (distance / length);
            }
        }
        position += velocity;
        mUnk610++;
    }
    if (fn_8013C404(2) && position.y < 0.0f) {
        position.y = 0.0f;
        velocity.y = 0.0f;
    }
    mPosition = position;
    mUnk574 = velocity;
}

// 0x801437D0
static float GetMotionLength(const atn::Model& model, int motionNo) {
    const atn::Motion* motion = model.GetMotion(motionNo);
    float length = motion != 0 ? motion->fn_800A08D4() : 30.0f;
    if (0.0f == length) {
        length = 1.0f;
    }
    return length;
}

void CharaTask::ControlMotion() {
    if (mUnk12A7_40) {
        return;
    }
    if (mCtrlMode == 6 && mControl && !mControl->VFunc13()) {
        return;
    }
    if (mCtrlMode == 9 || mUnk12A7_04) {
        return;
    }
    if (mCtrlMode == 2 && mAIData.mUnkE2 >= 20 && mAIData.mUnkE2 <= 22 && !mAIData.mUnkE0_4000) {
        return;
    }
    float step = atn::RenderConfig::instance_->mFrameStep * mModel.mUnk350;
    if (mUnk12A7_20 || mUnk12A7_10) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        float speed = mUnk574.fn_8000D3A4();
        if (mUnk570 <= 0.01f || !(speed > 0.01f)) {
            mModel.SetMotion(0, mUnk484[25], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
            return;
        }
        atn::Vector3 direction = fn_8014052C();
        atn::Vector3 move = mUnk574;
        move.fn_800F7FF0();
        float dot = direction.fn_801A03E8(move);
        if (dot > (float)cos((float)M_PI / 4.0f)) {
            mModel.SetMotion(0, mUnk484[27], 0.0f, 1, 0, 0.1f, 1);
        } else if (dot > (float)cos((float)M_PI * 3.0f / 4.0f)) {
            atn::Vector3 rotation = atn::fn_80011034(move);
            if (atn::NormalizeAngle(rotation.y - mRotation.y) > 0.0f) {
                mModel.SetMotion(0, mUnk484[29], 0.0f, 1, 0, 0.1f, 1);
            } else {
                mModel.SetMotion(0, mUnk484[30], 0.0f, 1, 0, 0.1f, 1);
            }
        } else {
            mModel.SetMotion(0, mUnk484[28], 0.0f, 1, 0, 0.1f, 1);
        }
        float limit = mUnk64C != 0 ? 2.0f : 2.5f;
        float rate = speed / mUnk50C;
        mModel.SetMotionSpeed(0, limit < rate ? limit : rate);
        return;
    }
    if (mUnk1208 != 0) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        float speed = mUnk574.fn_8000D3A4();
        if (mUnk570 <= 0.01f || !(speed > 0.01f)) {
            mModel.SetMotion(0, 109, 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else {
            mModel.SetMotion(0, 110, 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, speed / 0.25f);
        }
        mUnk54C &= ~0x80;
        return;
    }
    if (mUnk12A7_08) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        float speed = mUnk574.fn_8000D3A4();
        if (mUnk570 <= 0.01f || speed <= 0.01f) {
            mModel.SetMotion(0, (mUnk54C & 0x200000) == 0x200000 ? 488 : 93, 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else {
            mModel.SetMotion(0, (mUnk54C & 0x200000) == 0x200000 ? 489 : 94, 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        }
        mUnk54C &= ~0x80;
        return;
    }
    if (mUnkF54 != 0) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        mModel.SetMotion(0, 537, 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        mUnk54C &= ~0x80;
        return;
    }
    if (mUnkF50 != 0) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        mModel.SetMotion(0, 539, 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        return;
    }
    if (mUnk12A6_08) {
        return;
    }
    if (mUnk139C != 0) {
        mUnk139C->mModel.SetMotion(0, 500, 1.0f, 1, 0, 0.1f, 1);
        mUnk139C->mModel.SetUnk34C(1);
        mUnk139C->mModel.SetUnk20(0, 1.0f);
        mUnk139C->mModel.SetMotionSpeed(0, 0.0f);
        mUnk139C->mModel.SetMotionFrame(0, mModel.GetMotionFrame(3));
    }
    if (fn_80175AEC()) {
        return;
    }
    if (GetUnk12A4_08()) {
        return;
    }
    if ((mUnk54C & 0x80) == 0x80) {
        mUnk54C &= ~0x80;
        float speed = 0.0f;
        if (step > 0.0f) {
            speed = mUnk570 / step;
        }
        float rate = speed / 0.4f;
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        if (!(speed > 0.001f)) {
            mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else {
            mModel.SetMotion(0, 91, 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, rate);
        }
        return;
    }

    // Mixes standing, walking, running and dashing by the speed.
    float walkLength = GetMotionLength(mModel, mUnk484[1]);
    float runLength = GetMotionLength(mModel, mUnk484[2]);
    float dashLength = GetMotionLength(mModel, mUnk484[3]);
    float walkRate = walkLength / runLength;
    float runRate = runLength / dashLength;
    float walk = mUnk500.x;
    float walkMax = walk * walkRate;
    float run = mUnk500.y;
    float runMax = run * runRate;
    float dash = mUnk500.z;
    float speed = 0.0f;
    if (step > 0.0f) {
        speed = mUnk570 / step;
    }
    if (!(speed < 1000000.0f)) {
        speed = 0.0f;
        mUnk570 = 0.0f;
        mUnk574.Set(0.0f, 0.0f, 0.0f);
        mRotation.Set(0.0f, 0.0f, 0.0f);
    }
    float blend;
    float walkSpeed;
    float runSpeed;
    float dashSpeed;
    if (speed < walk) {
        blend = speed / walk;
        walkSpeed = 1.0f;
        runSpeed = walkSpeed;
        dashSpeed = walkSpeed / walkRate;
    } else if (speed < walkMax) {
        float t = (speed - walk) / (walkMax - walk);
        blend = 1.0f;
        walkSpeed = 1.0f + (walkRate - 1.0f) * t;
        runSpeed = walkSpeed / walkRate;
        dashSpeed = 0.0f;
    } else if (speed < run) {
        float t = (speed - walkMax) / (run - walkMax);
        blend = 1.0f + t;
        walkSpeed = walkRate;
        runSpeed = 1.0f;
        dashSpeed = runSpeed;
    } else if (speed < runMax) {
        float t = (speed - run) / (runMax - run);
        blend = 2.0f;
        walkSpeed = 0.0f;
        runSpeed = 1.0f + (runRate - 1.0f) * t;
        dashSpeed = runSpeed / runRate;
    } else if (speed < dash) {
        float t = (speed - runMax) / (dash - runMax);
        blend = 2.0f + t;
        walkSpeed = 0.0f;
        runSpeed = runRate;
        dashSpeed = 1.0f;
    } else {
        blend = 3.0f;
        walkSpeed = 0.0f;
        dashSpeed = 1.0f + (speed / dash - 1.0f);
        runSpeed = dashSpeed * runRate;
    }

    float distance = 200.0f;
    if (IsUnkF() || TownTask::instance_ != 0) {
        distance = atn::RenderConfig::instance_->mUnk21C;
    }
    if ((atn::RenderManager::instance_->mCamera.mPosition - mPosition).GetSquareLength() > distance * distance) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        if (blend < 0.5f) {
            mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else if (blend < 1.5f) {
            mModel.SetMotion(0, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, walkSpeed);
        } else if (blend < 2.5f) {
            mModel.SetMotion(0, mUnk484[2], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, runSpeed);
        } else {
            mModel.SetMotion(0, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, dashSpeed);
        }
        return;
    }

    mModel.SetUnk34C(3);
    float weight = 1.0f - blend;
    if (weight < 0.0f) {
        weight = 0.0f;
    } else if (weight > 1.0f) {
        weight = 1.0f;
    }
    mModel.SetMotion(0, mUnk139C != 0 ? 3 : mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetUnk20(0, weight);
    int set = 1;
    if (blend < 2.0f) {
        weight = 1.0f - atn::fn_80011220(1.0f - blend);
        if (weight < 0.0f) {
            weight = 0.0f;
        } else if (weight > 1.0f) {
            weight = 1.0f;
        }
        bool change = mModel.GetMotionNo(set) != mUnk484[1];
        mModel.SetMotion(set, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
        if (change) {
            mModel.SetMotionFrame(set, walkRate * mModel.GetMotionFrame(set + 1));
        }
        mModel.SetMotionSpeed(set, walkSpeed);
        mModel.SetUnk20(set, weight);
        set++;
    }
    weight = 1.0f - atn::fn_80011220(2.0f - blend);
    if (weight < 0.0f) {
        weight = 0.0f;
    } else if (weight > 1.0f) {
        weight = 1.0f;
    }
    bool change = set == 1 && mModel.GetMotionNo(set) != mUnk484[2];
    mModel.SetMotion(set, mUnk484[2], 0.0f, 1, 0, 0.1f, 1);
    if (change) {
        mModel.SetMotionFrame(set, mModel.GetMotionFrame(set + 1));
    }
    mModel.SetMotionSpeed(set, runSpeed);
    mModel.SetUnk20(set, weight);
    if (set == 2) {
        if (!(atn::fn_80011220(walkRate * mModel.GetMotionFrame(2) - mModel.GetMotionFrame(1)) < FLT_EPSILON)) {
            mModel.SetMotionFrame(2, mModel.GetMotionFrame(1) / walkRate);
        }
    }
    if (blend >= 2.0f) {
        weight = blend - 2.0f;
        if (weight < 0.0f) {
            weight = 0.0f;
        } else if (weight > 1.0f) {
            weight = 1.0f;
        }
        mModel.SetMotion(set + 1, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(set + 1, dashSpeed);
        mModel.SetUnk20(set + 1, weight);
        if (set + 1 == 2) {
            if (!(atn::fn_80011220(runRate * mModel.GetMotionFrame(2) - mModel.GetMotionFrame(1)) < FLT_EPSILON)) {
                mModel.SetMotionFrame(2, mModel.GetMotionFrame(1) / runRate);
            }
        }
    }
    if (blend <= 0.04f) {
        mModel.SetMotionFrame(1, 16.0f);
        mModel.SetMotionFrame(2, 16.0f);
    }
}

// Does the player steer this partner with the AI commands? Inlined in 0x8015F568 and 0x80160170, name unknown.
static inline bool IsUnkQ(const CharaTask* chara) { return chara->GetType() == 3 && Config::instance_->GetUnk098(); }
static inline bool IsUnkR(const CharaTask* chara) { return IsUnkQ(chara) && GameTask::GetInstance() != 0; }
static inline bool IsUnkS(const CharaTask* chara) {
    return IsUnkR(chara) && GameTask::instance_->fn_803761BC();
}

static inline bool HasSword(const CharaTask* chara) { return chara->mUnk648 != 0 && chara->mUnk648->mCategory == 0; }
static inline bool IsSwordType(const CharaTask* chara) {
    return chara->mParam->mUnk11C == 0 || chara->mParam->mUnk11C == 1;
}
static inline bool IsPlayerType(int type) { return 0 <= type && type < 7; }
// 0xAARRGGBB, the reverse of atn::Color::ToArgb.
static inline atn::Color ToColor(unsigned int argb) {
    return atn::Color((argb >> 16 & 0xFF) * (1.0f / 255.0f), (argb >> 8 & 0xFF) * (1.0f / 255.0f),
                      (argb & 0xFF) * (1.0f / 255.0f), (argb >> 24) * (1.0f / 255.0f));
}

static inline const atn::Matrix3x4* GetNodeMatrix(const atn::ModelBase& model, int nodeNo) {
    return nodeNo < 0 ? 0 : &model.mUnk008.mNodeMtx[nodeNo];
}

// Leaves the zero vector alone.
static inline void SafeNormalize(atn::Vector3& v) {
    if (!(atn::fn_80011220(v.GetSquareLength()) < FLT_EPSILON)) {
        v.fn_800F7FF0();
    }
}

static const int sAiParamIds[] = {9101, 9101, 9101, 9101, 9101, 9101, -1};  // 0x807374B8, by fn_8015487C

// 0x80135384
static bool CompareSurroundChara(const CharaTask::SurroundChara& a, const CharaTask::SurroundChara& b) {
    return a.mUnk00 < b.mUnk00;
}

// 0x801446F0
void CharaTask::fn_801446F0() {
    mUnk574.x = 0.0f;
    mUnk574.y = 0.0f;
    mUnk574.z = 0.0f;
    mUnk570 = 0.0f;
    mUnk580 = 0.0f;
    mUnk584 = 0.0f;
}

// Record for the speed of a motion of the model, 0 without one.
const db::MotionSpeed* CharaTask::GetMotionSpeed(int motionNo) const {
    atn::Motion* motion = mModel.GetMotion(motionNo);
    return motion != 0 ? fn_802096A8(motion->mHandle.GetName()) : 0;
}

// 0x80144710
void CharaTask::fn_80144710() {
    atn::Matrix3x4 matrix;
    if (mUnkF1C != 0) {
        matrix = *mUnkF1C;
        mPosition = matrix.GetTranslation();
        matrix.fn_8010F668();
        atn::Vector3 direction = matrix * atn::Vector3(0.0f, 0.0f, 1.0f);
        direction.y = 0.0f;
        mRotation = atn::fn_80011034(direction);
        matrix = *mUnkF1C;
    } else {
        if (atn::Vector3::IsInfinite(mPosition.y) || atn::Vector3::IsInfinite(mPosition.x) ||
            atn::Vector3::IsInfinite(mPosition.z)) {
            mPosition = mUnk550;
        } else {
            mUnk550 = mPosition;
        }
        matrix = atn::TransMatrix(mPosition);
        if (atn::Vector3::IsInfinite(mRotation.y) || atn::Vector3::IsInfinite(mRotation.x) ||
            atn::Vector3::IsInfinite(mRotation.z)) {
            mRotation.Set(0.0f, 0.0f, 0.0f);
        }
        matrix *= atn::EulerMatrixYXZ(mRotation);
        if (mStatus.mUnkE8.fn_801404E0(0x40) && mCtrlMode != 8) {
            matrix = matrix * atn::RotMatrix('z', M_PI);
        }
        matrix = matrix * atn::ScaleMatrix(mScale);
    }
    mModel.fn_80316E38(matrix);
}

// 0x80144F4C
void CharaTask::fn_80144F4C(float top, float bottom, int a, const atn::Texture* b) {
    atn::Camera camera(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_1);
    float y = (bottom + top) * 0.5f;
    camera.mPosition.Set(0.0f, y, -100.0f);
    camera.mTarget.Set(0.0f, y, 0.0f);
    camera.mUpVector.Set(0.0f, 1.0f, 0.0f);
    camera.mTop = top - bottom;
    camera.mBottom = 0.0f;
    camera.mLeft = -10.0f;
    camera.mRight = 10.0f;
    camera.CalcMatrix();
    atn::ModelBase::Unk208 param;
    param.mCamera = camera;
    param.mUnk00 = a;
    param.mUnk04 = b;
    fn_80095F10(&mModel, &param);
    for (unsigned int i = 0; i < 8; i++) {
        Unk680*& part = mUnk680[i];
        if (part != 0) {
            fn_80095F10(&part->mModel, &param);
        }
    }
}

// 0x80145334
// How much of a timer has run, not less than 0.01.
static float GetTimerRate(int time, int max) {
    return MAX(1.0f - (float)time / (float)max, 0.01f);
}

// Is the map one in which the models always stay loaded? Descriptive name.
static bool IsUnkMap() {
    if (TownTask::instance_ != 0) {
        return true;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mOption.mMapType == 2 &&
        GameTask::instance_->mOption.mMapId == 42 && GameTask::instance_->mOption.mMapSubId == 2) {
        return true;
    }
    return false;
}

void CharaTask::Update() {
    float forward = 0.0f;
    float addRadius = 0.0f;
    float push = 10.0f;
    int check = 0;
    int useDirection = 0;
    if (mType == 0) {
        if (mCtrlMode == 6) {
            switch (mUnk560) {
                case 4:
                case 5:
                case 2:
                    check = 1;
                    break;
                case 14:
                    if (IsUnkO() || IsUnkP()) {
                        addRadius = 2.0f;
                        check = 1;
                        push = 20.0f;
                    }
                    break;
                case 98:
                    if (mUnk12A7_40) {
                        forward = 7.0f;
                        check = 1;
                        useDirection = 1;
                    }
                    break;
            }
        } else if (mCtrlMode == 1) {
            if (mUnk12A7_40) {
                if (mUnk674 >= 0) {
                    forward = 7.0f;
                    check = 1;
                    useDirection = 1;
                }
            } else if (!mUnk12A4_80) {
                check = mUnk570 > 0.001f;
                push = 3.0f;
            }
        }
    }
    if (check && mUnk520 >= 0) {
        int clear = 1;
        atn::Vector3 move;
        if (useDirection) {
            move = fn_8014052C() * forward;
        } else {
            atn::Vector3 reference = mModel.GetNodeMatrix(mUnk524)->GetTranslation();
            atn::Vector3 neck = mModel.GetNodeMatrix(mUnk520)->GetTranslation();
            move = neck - reference;
        }
        move.y = 0.0f;
        if (move.GetSquareLength() > 0.01f) {
            if (move.GetNormalize().fn_801A03E8(fn_8014052C()) > 0.5f) {
                atn::ColliEntry entry;
                unsigned int mask = fn_80179D44() | 0x80000000;
                atn::Sphere sphere;
                sphere.mCenter = mUnk614;
                sphere.mRadius = mUnk620;
                sphere.mCenter = mPosition + mUnk5A4;
                if (mStatus.mUnkE8.fn_801404E0(0x40)) {
                    sphere.mCenter.y -= sphere.mRadius;
                } else {
                    sphere.mCenter.y += sphere.mRadius;
                }
                sphere.mRadius = (mUnk12A7_40 ? 4.0f : 3.0f) + addRadius;
                if (fn_801404F8()->fn_8004D388(&entry, sphere.mCenter, move, sphere.mRadius, mask, &mColliCapsule, 0)) {
                    atn::Vector3 back = entry.mPosition - (sphere.mCenter + move);
                    back.y = 0.0f;
                    if (back.GetSquareLength() > 0.01f) {
                        if (move.GetNormalize().fn_801A03E8(back.GetNormalize()) < -0.5f && (entry.mUnk3C & 4) != 4) {
                            mUnk588 = MIN(push, back.fn_8000D3A4());
                            clear = 0;
                        }
                    }
                }
            }
        }
        if (clear) {
            if (mUnk588 > 0.01f) {
                mUnk588 -= MIN(mUnk588, mUnk12A7_40 ? 0.4f : 0.2f);
            }
            if (mUnk12A7_40 && mCtrlMode == 1 && mModel.GetMotionNo(0) == 37 && mModel.GetMotionNo(0) != mUnk484[4]) {
                mModel.SetMotion(0, mUnk484[4], 0.0f, 1, 0, 0.1f, 1);
            }
        } else if (mUnk12A7_40 && mCtrlMode == 1 && mModel.GetMotionNo(0) == 38) {
            mModel.SetMotion(0, 37, 0.0f, 1, 0, 0.1f, 1);
        }
    } else {
        if (mCtrlMode == 8) {
            mUnk588 = 0.0f;
        }
        if (mUnk588 > 0.01f) {
            mUnk588 -= MIN(mUnk588, 0.5f);
        }
    }
    mRotation.x = atn::NormalizeAngle(mRotation.x);
    mRotation.y = atn::NormalizeAngle(mRotation.y);
    mRotation.z = atn::NormalizeAngle(mRotation.z);
    mUnk13F8--;
    if (mUnk13F8 < 0) {
        mUnk13F8 = 0;
    }
    if (atn::RenderConfig::instance_->mUnk410) {
        if (mModel.GetUnk20F_20()) {
            mModel.mUnk20F_10 = 1;
            for (unsigned int i = 0; i < 8; i++) {
                Unk680*& part = mUnk680[i];
                if (part != 0) {
                    part->fn_805663FC();
                }
            }
        }
    } else {
        if (mModel.GetUnk20F_20()) {
            mModel.mUnk20F_10 = 0;
            for (unsigned int i = 0; i < 8; i++) {
                Unk680*& part = mUnk680[i];
                if (part != 0) {
                    part->fn_8056640C();
                }
            }
        }
    }
    for (DamageInfo* info = mDamageInfos.begin(); info != mDamageInfos.end();) {
        info->mUnk04--;
        if (info->mUnk04 <= 0) {
            mDamageInfos.erase(info);
        } else {
            info++;
        }
    }
    if (mUnk12A7_20) {
        mUnkF58++;
        mUnkF5C = 0;
    } else {
        mUnkF5C++;
        mUnkF58 = 0;
    }
    if (mStatus.fn_8013A16C(0x40) || mUnk12A5_80) {
        float height = mUnk1420;
        if (mUnkF94 > 0) {
            height *= MIN(0.75f, GetTimerRate(mUnkF94, mUnkF98));
        }
        fn_80144F4C(mPosition.y + height, mPosition.y, 0, 0);
    } else if (mUnk12A6_01) {
        float height = 50.0f;
        height *= GetTimerRate(mUnkF9C, mUnkFA0);
        fn_80144F4C(mPosition.y, mPosition.y + height, 3, 0);
    } else if (mUnk12AB_02) {
        float top = 20.0f + mPosition.y;
        fn_80144F4C(top, top + 60.0f, 1, &atn::DrawHelper::instance_->mUnk70);
    } else {
        mModel.mAttributes &= ~0x80000;
        for (unsigned int i = 0; i < 8; i++) {
            Unk680* part = mUnk680[i];
            if (part != 0) {
                part->mModel.mAttributes &= ~0x80000;
            }
        }
    }
    if (mUnk12A7_80) {
        mUnk12A7_80 = 0;
        mModel.mMotionSets[0].mBlend = 1.0f;
    }
    if (mStatus.fn_8013A16C(0x100)) {
        mModel.mUnk040 = atn::Color(0.1f, 0.1f, 0.1f, 1.0f);
    } else {
        mModel.mUnk040 = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    }
    fn_8007A7BC(&mLipSyncControl, &mModel);
    if (HasUnkF50()) {
        mPosition = mUnkF50->mPosition;
        mRotation = mUnkF50->mRotation;
        atn::Vector3 offset(0.0f, 0.0f, 12.0f);
        offset.fn_80011410(atn::EulerMatrix(mRotation));
        mPosition += offset;
        mRotation.y += (float)M_PI;
    }
    if (fn_8013C404(0x200000) && fn_80418318() != 0) {
        const atn::Matrix3x4* neck = mModel.GetNodeMatrix(mUnk520);
        if (neck != 0) {
            atn::Matrix3x4 inverse = atn::GetInverse(mModel.fn_80266154());
            fn_80144710();
            fn_8009076C(&mModel, &inverse);
            const Unk80418318* object = fn_80418318();
            float height = neck->GetTranslation().y - mPosition.y;
            atn::Vector3 position = fn_804188A0(object, mPosition);
            position.y -= height;
            position.y = (mUnk13B8[0].y + mUnk13B8[1].y + position.y) / 3.0f;
            mPosition = position;
        }
    }
    if (mUnk12A7_04 && lbl_8087F610 != 0) {
        if (!mUnk12A7_02) {
            mPosition += mUnk13D8;
            mUnk13D8 *= lbl_8087F610->mUnk5C8;
            mRotation.y += MIN(MAX(mUnk13E4, -(float)M_PI / 12.0f), (float)M_PI / 12.0f);
            mRotation.y = atn::NormalizeAngle(mRotation.y);
            mUnk13E4 *= lbl_8087F610->mUnk5C8;
            mUnk13E4 = atn::NormalizeAngle(mUnk13E4);
        } else {
            mUnk12A7_02 = 0;
        }
    }
    mUnk13B8[1] = mUnk13B8[0];
    mUnk13D0[1] = mUnk13D0[0];
    mUnk13B8[0] = mPosition;
    mUnk13D0[0] = mRotation.y;
    atn::Matrix3x4 previous = mModel.fn_80266154();
    atn::Matrix3x4 inverse = atn::GetInverse(previous);
    fn_80144710();
    int lodNo = mModel.GetLodNo();
    if (mCtrlMode == 8) {
        mModel.ResetLod();
    } else {
        fn_80092A4C(&mModel);
    }
    int changed = mModel.mLodNo != lodNo;
    if (!changed) {
        atn::Vector3 move = previous.GetTranslation() - mPosition;
        if (move.GetSquareLength() > 400.0f) {
            changed = 1;
        }
    }
    if (mStatus.fn_8013A16C(0x40) && mUnkF94 == 0) {
        atn::Vector3 offset = mUnkF88;
        mModel.mUnk008.mMtx.SetTranslation(mModel.mUnk008.mMtx.GetTranslation() + offset);
    }

    // The movement of the node "reference" is taken out of the motion and given to the character.
    int restarted = 0;
    atn::MotionBuffer& reference = mModel.mMotionBuffers[mUnk524];
    atn::Vector3 referencePosition;
    atn::Vector3 referenceRotation;
    if (mUnk1254 != 0) {
        const atn::Motion* motion = mModel.mMotionSets[0].mMotion;
        if (motion != mUnk518) {
            restarted = 1;
        }
        mUnk518 = motion;
        float frame = mModel.GetMotionFrame(0);
        if (frame < mUnk51C) {
            restarted = 1;
        }
        mUnk51C = frame;
        referencePosition = reference.mTranslation;
        referenceRotation.Set(0.0f, 0.0f, 1.0f);
        if (!(atn::fn_80011220(reference.mRotation.x) < FLT_EPSILON && atn::fn_80011220(reference.mRotation.y) < FLT_EPSILON &&
              atn::fn_80011220(reference.mRotation.z) < FLT_EPSILON && atn::fn_80011220(reference.mRotation.w) < FLT_EPSILON)) {
            referenceRotation.fn_80011410(atn::fn_80147A08(reference.mRotation));
        }
        atn::DirectionToRotation(referenceRotation);
    }

    int calculate = 1;
    float distance = (atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength();
    int cull = !mUnk12AB_08 && (IsUnkF() || (mType != 0 && mUnk648 == 0) || IsUnkMap());
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk56D4 == this) {
        cull = 0;
    }
    if (cull && (mUnkC54 == 0 || distance > 1600.0f) && !changed && mCtrlMode != 8) {
        mModel.mAttributes |= 0x40;
    } else {
        mModel.mAttributes &= ~0x40;
    }
    mUnk1390++;
    if (cull && !changed) {
        float limit = atn::RenderConfig::instance_->mUnk218;
        if (IsUnkF() && mUnkC54 == 0 && (mUnk1400.size() == 0 || mUnk140C == -1)) {
            limit *= 0.75f;
        }
        if (mCtrlMode == 8) {
            limit *= 15.0f;
        }
        if (distance > limit * limit) {
            calculate = 0;
        } else {
            limit = atn::RenderConfig::instance_->mUnk21C;
            if (IsUnkF() && mUnkC54 == 0) {
                limit *= 0.75f;
            }
            if (mCtrlMode == 8) {
                limit *= 15.0f;
            }
            if (distance > limit * limit && (mUnk80 + mUnk1390) % atn::RenderConfig::instance_->mUnk220 != 0) {
                calculate = 0;
            }
        }
    }
    int advance = 1;
    if (!(mCtrlMode == 8 && mUnk12A5_80) && mStatus.fn_8013A16C(0x40) && mUnkF94 == 0) {
        advance = 0;
        if (!changed) {
            calculate = 0;
        }
    }
    if (mUnk12A8_08) {
        atn::Motion* motion = mModel.mMotionSets[0].mMotion;
        if (motion != 0) {
            mUnk12A8_04 = fn_802185FC(motion->mHandle.GetName()) == 0;
        }
    }
    int command = calculate;
    if (IsUnkF()) {
        if (distance > 10000.0f) {
            command = 0;
        }
    } else if (!IsUnkL() && IsUnkG() && mUnk12A5_40 != 1) {
        if (distance > 90000.0f) {
            command = 0;
        }
    }
    if (command) {
        fn_8012111C(&mMotionCommand);
    }
    if (calculate) {
        fn_80175B18(distance);
        mSightControl.fn_80129A6C();
        if (mUnk680[0] != 0 && mUnk680[0]->mNumber % 1000 / 10 == 46) {
            if (mUnk648 != 0 || mCtrlMode == 8) {
                fn_80093F1C(&mModel, "leftcoat1", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
                fn_80093F1C(&mModel, "leftcoat2", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
                fn_80093F1C(&mModel, "rightcoat1", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
                fn_80093F1C(&mModel, "rightcoat2", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
            } else {
                fn_80094778(&mModel, "leftcoat1");
                fn_80094778(&mModel, "leftcoat2");
                fn_80094778(&mModel, "rightcoat1");
                fn_80094778(&mModel, "rightcoat2");
            }
        }
        int updated = fn_80097E80(&mModel, advance);
        if (mCtrlMode == 6 && mControl) {
            mControl->VFunc14();
        }
        if (mUnk12AA_10) {
            vfunc8();
        }
        if (mUnk12A7_04) {
            mModel.mMotionBuffers[mUnk524].mTranslation = mUnk13E8;
        }
        if (!restarted && mUnk1254 != 0) {
            if ((mUnk1254 & 1) == 1 && (reference.mUnk00 & 1) == 1) {
                atn::Vector3 move = reference.mTranslation - referencePosition;
                move.fn_80011410(atn::GetRotationMatrix(mModel.fn_80266154()));
                mPosition += move;
                reference.mUnk00 &= ~1;
            }
            if ((mUnk1254 & 2) == 2 && (reference.mUnk00 & 2) == 2) {
                mRotation -= referenceRotation;
                atn::Vector3 rotation(0.0f, 0.0f, 1.0f);
                rotation.fn_80011410(atn::fn_80147A08(reference.mRotation));
                atn::DirectionToRotation(rotation);
                mRotation += rotation;
                reference.mUnk00 &= ~2;
            }
            if ((mUnk1254 & 4) == 4 && (reference.mUnk00 & 4) == 4) {
                mScale = reference.mScale;
                reference.mUnk00 &= ~4;
            }
            fn_80144710();
        }
        if (updated) {
            if (mUnk588 > 0.01f) {
                mModel.mMotionBuffers[mUnk524].mTranslation.z -= mUnk588;
            }
            mModel.fn_8000D430(atn::Model::MotionCallback());
            if (mUnk588 > 0.01f) {
                mModel.mMotionBuffers[mUnk524].mTranslation.z += mUnk588;
            }
        } else if (!IsUnkF() || mUnkC54 != 0 || mCtrlMode != 2) {
            fn_8009076C(&mModel, &inverse);
        }
        fn_8009757C(&mModel);
        if (mUnk12BC >= 0 && mModel.GetMotionFrame(3) >= mModel.GetMotionEndFrame(3)) {
            mUnk12BC = -1;
            mModel.ClearMotion(3, 1.0f);
        }
    } else {
        mSightControl.fn_80129A48(0.3f);
        mSightControl.fn_80129A6C();
        if (advance) {
            fn_80098698(&mModel);
        }
        if (!IsUnkF() || mUnkC54 != 0 || mCtrlMode != 2) {
            fn_8009076C(&mModel, &inverse);
        }
    }

    MapTask* map = 0;
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        map = GameTask::instance_->GetCurrentMap();
    }
    if (map == 0 && MapManager::instance_ != 0 && MapManager::instance_->GetMaps().size() != 0) {
        map = MapManager::instance_->GetMaps()[0];
    }
    if (mUnk12A8_02 && map != 0) {
        fn_80147A18(map->mBrightness);
    }
    fn_80148B38(distance);
    UpdateCollision();
    UpdateDamageSphere();
    if (IsUnkF() || TownTask::instance_ != 0) {
        if (!(mCtrlMode == 6 && mUnk560 == 69) && mUnk60 != 0 && mUnk60->mUnk24 != 53) {
            if (distance < 62500.0f && !mUnk12A6_10) {
                mColliCapsule.SetFlags(1);
            } else {
                mColliCapsule.ClearFlags(1);
            }
        }
        if (!mAIData.mUnkE0_8000) {
            if (distance < 40000.0f) {
                mUnk54C |= 0x20;
            } else {
                mUnk54C &= ~0x20;
            }
        }
    }
    if (mType == 0) {
        int aiming = 0;
        if (mCtrlMode == 6) {
            switch (mUnk560) {
                case 29:
                    if (mControl && !mControl->VFunc20()) {
                        BattleTask::instance_->mUnk3E304 = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
                        BattleTask::instance_->fn_8010743C(&mUnkF6C, mSkill != mPrevSkill, mUnkF78);
                        aiming = 1;
                    }
                    break;
                case 13:
                    if (lbl_8087F610 == 0 && Config::instance_->mPlayer.mTacViewWind && mCharaId == 1) {
                        break;
                    }
                case 33:
                    BattleTask::instance_->mUnk3E304 = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
                case 15:
                    BattleTask::instance_->fn_8010743C(&mUnkF6C, mSkill != mPrevSkill, mUnkF78);
                    aiming = 1;
                    break;
            }
        }
        if (!aiming && BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_80107574();
        }
        mUnk12A8_01 = aiming;
        if (GameTask::instance_ != 0 && db::GetPlayerTypeFromCharaId(mCharaId) == 0) {
            if (GameTask::instance_->fn_80376150()) {
                if (!mUnk12A5_02) {
                    PlayModelEfp();
                    mUnk12A5_02 = 1;
                }
            } else if (mUnk12A5_02) {
                StopModelEfp(0);
                mUnk12A5_02 = 0;
            }
        }
    }
    if (mCharaId == 700023) {
        if (mUnk12A7_20) {
            PlayModelEfp();
        } else {
            StopModelEfp(0);
        }
    }
    fn_80154C08();
    if (!IsUnkF()) {
        fn_80164D24();
        fn_80176E30();
        if (mUnk12C4 > 0) {
            mUnk12C4--;
            if (mAIData.mTarget != mAIData.mPrevTarget) {
                mUnk12C4 = 0;
            }
        }
        if (mUnk12C8 > 0) {
            mUnk12C8--;
        }
        if (mUnk12CC > 0.0f) {
            mUnk12CC -= 1.0f / 90.0f;
            if (mUnk12CC <= 0.0f) {
                mUnk12CC = 0.0f;
            }
        }
    }
    if (mUnk1380 > 0) {
        mUnk1380--;
    }
    if (mUnk1388 > 0) {
        mUnk1388--;
    }
    if (mUnk138A > 0) {
        mUnk138A--;
    }
    if (mUnk678 != 0) {
        if (mUnk12A9_20 && !mUnk678->VFunc01() && (mUnk67C == 0 || !mUnk67C->VFunc01())) {
            if (mUnk674 == 0) {
                ChangeArms(0, 0, 0);
            }
            mUnk12A9_20 = 0;
        }
        if (mUnk678->IsUsedUp()) {
            fn_8014F960(1);
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_80106728(0, &mModel);
            }
            atn::SE::Play(sSoundNames[7], 1.0f, 0, -1);
        }
    }
}

// 0x80147A18
void CharaTask::fn_80147A18(int a) {
    mUnk13F4 = a;
    fn_80094E2C(&mModel, a);
    if (mUnk648 != 0) {
        fn_80094E2C(&mUnk648->mModel, a);
        if (mUnk64C != 0) {
            fn_80094E2C(&mUnk64C->mModel, a);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        Unk680*& part = mUnk680[i];
        if (part != 0) {
            fn_80094E2C(&part->mModel, a);
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        if (mProtectors[i]->GetUnk3DC_80()) {
            fn_80094E2C(mProtectors[i]->GetModel(), a);
        }
    }
}

// 0x80147B04
// Is the current map one of a town?
static bool IsTownMap() {
    if (GameTask::instance_ != 0) {
        if (GameTask::instance_->mOption.mMapType == 1) {
            return true;
        }
        if (GameTask::instance_->mOption.mMapType == 2) {
            switch (GameTask::instance_->mOption.mMapId) {
                case 15:
                case 16:
                case 27:
                case 46:
                case 55:
                case 56:
                case 57:
                case 58:
                case 59:
                case 64:
                case 65:
                    return true;
            }
        }
    }
    return false;
}

// Is this the multiplayer mode 2?
static bool IsMpMode2() {
    return MP::Manager2::Instance() != 0 && MP::Manager2::Instance()->mMode540 == 2;
}

void CharaTask::UpdateCollision() {
    mUnk620 = mUnk5B0;
    if (mUnk12A6_20) {
        if (mUnk648 != 0) {
            if (!GetUnk12A4_80() && !(mCtrlMode == 6 && mUnk560 == 0)) {
                mUnk620 += 2.0f;
            }
        } else if (mType == 0) {
            if (!IsTownMap() && !mUnk12A4_80 && !(mCtrlMode == 6 && mUnk560 == 0)) {
                mUnk620 += 2.0f;
            }
        } else if (mUnk570 > 2.0f * mUnk500.x && mUnk500.z > 2.005f * mUnk500.x) {
            mUnk620 += MIN(2.0f, 2.0f * ((mUnk570 - 2.0f * mUnk500.x) / (mUnk500.z - 2.0f * mUnk500.x)));
        }
        mUnk620 = MAX(0.001f, mUnk620);
    }
    mUnk614 = mPosition + mUnk5A4;
    if (mStatus.mUnkE8.fn_801404E0(0x40)) {
        mUnk614.y -= mUnk620;
    } else {
        mUnk614.y += mUnk620;
    }
    atn::Vector3 start(mPosition.x, mPosition.y + mUnk620, mPosition.z);
    if (mUnk12A4_80) {
        switch (mUnkC48) {
            case 1: {
                atn::Vector3 offset(-5.0f, 0.0f, 0.0f);
                offset.fn_80011410(atn::RotMatrixY(mRotation.y));
                start += offset;
                break;
            }
            case 2: {
                atn::Vector3 offset(5.0f, 0.0f, 0.0f);
                offset.fn_80011410(atn::RotMatrixY(mRotation.y));
                start += offset;
                break;
            }
            case 3: {
                atn::Vector3 offset(mUnk12A4_20 ? 2.0f : -3.0f, 0.0f, -1.0f);
                offset.fn_80011410(atn::RotMatrixY(mRotation.y));
                start += offset;
                break;
            }
        }
    }
    if (mCtrlMode == 6 && mUnk560 == 0x24) {
        const atn::Matrix3x4* left = mModel.GetNodeMatrix("leftleg");
        const atn::Matrix3x4* right = mModel.GetNodeMatrix("rightleg");
        const atn::Matrix3x4* hips = mModel.GetNodeMatrix("hips");
        if (left != 0 && right != 0) {
            start = (atn::GetTranslation(*left) + atn::GetTranslation(*right)) * 0.5f;
        } else if (hips != 0) {
            start = hips->GetTranslation();
        }
    }
    atn::Vector3 end;
    float radius = mUnk620;
    if (mUnk520 >= 0) {
        end = mModel.GetNodeMatrix(mUnk520)->GetTranslation();
        end.y -= 1.0f;
        if (mType == 0 && mUnk12A4_80 && mUnkC48 == 0) {
            radius -= 0.5f;
            end.x = start.x;
            end.z = start.z;
            start += fn_8014052C() * 2.0f;
            end += fn_8014052C() * 2.0f;
        }
    } else {
        end = start;
        end.y += mUnk5B4 - 2.0f * radius;
    }
    if ((mUnk137C & 0x4000) == 0x4000) {
        atn::Vector3 hips = mModel.GetNodeMatrix("hips")->GetTranslation();
        start.x = hips.x;
        start.z = hips.z;
    }
    if (mType == 2 && IsMpMode2() && mUnk12A7_04 && mUnk12A5_40 != 1) {
        radius += 1.0f;
    }
    mColliCapsule.Set(start, end, radius);
    if (mUnk12A6_10) {
        mColliCapsule.ClearFlags(1);
    }
}

// 0x80148340
void CharaTask::InitDamageSphere() {
    mDamageSpheres.clear();
    mDamageSpheres.reserve(1);
    DamageSphere sphere;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mRadius = mUnk5B0;
    if (mStatus.mUnkE8.fn_801404E0(0x40)) {
        sphere.mPosition.y -= sphere.mRadius;
    } else {
        sphere.mPosition.y += sphere.mRadius;
    }
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 1;
}

// 0x801489CC
void CharaTask::UpdateDamageSphere() {
    if (!mDamageSpheres.empty()) {
        mDamageSpheres[0].mRadius = mUnk5B0;
        mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
        if (mStatus.mUnkE8.fn_801404E0(0x40)) {
            mDamageSpheres[0].mPosition.y -= mDamageSpheres[0].mRadius;
        } else {
            mDamageSpheres[0].mPosition.y += mDamageSpheres[0].mRadius;
        }
        if (mCtrlMode == 6 && mUnk560 == 0x24) {
            const atn::Matrix3x4* hips = mModel.GetNodeMatrix("hips");
            if (hips != 0) {
                mDamageSpheres[0].mPosition = hips->GetTranslation();
            }
        }
    }
}

// 0x80148B0C
CharaTask::DamageSphere* CharaTask::fn_80148B0C(int index) {
    if (index >= 0 && index < (int)mDamageSpheres.size()) {
        return &mDamageSpheres[index];
    }
    return 0;
}

// 0x80148B38
void CharaTask::fn_80148B38(float a) {
    if (mUnk648 != 0) {
        if (mUnk648->mCategory == 1) {
            const char* node = "rightwepoint";
            if (mModel.GetMotionNo(0) == 38 || mModel.GetMotionNo(0) == 382) {
                node = "leftwepoint";
            }
            mUnk648->mParentMtx = mModel.GetNodeMatrix(node);
        }
        mUnk648->mModel.mUnk040 = mModel.mUnk040;
        mUnk648->VFunc02();
        if (mUnk64C != 0) {
            mUnk64C->mModel.mUnk040 = mModel.mUnk040;
            mUnk64C->VFunc02();
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        Unk680*& part = mUnk680[i];
        if (part != 0) {
            part->fn_80565B9C();
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        if (mProtectors[i]->GetUnk3DC_80()) {
            mProtectors[i]->applyMatrix();
        }
    }
}

// 0x80148CC4
void CharaTask::fn_80148CC4(atn::Matrix3x4* matrix, const atn::NodeChunk& node,
                            const atn::ModelNodeCallbackContext& context) {
    if (CalcMatrixStackCallbackSub(matrix, node, context)) {
        return;
    }
    if (fn_8012A288(&mSightControl, matrix, &node)) {
        return;
    }
    const char* name = node.mName;
    if (strcmp(name, "neck") == 0) {
        if (mUnk648 == 0) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            matrix->fn_801495E8(atn::RotMatrixY(mUnk580 - 0.7f * mUnk584));
            matrix->SetTranslation(translation);
        } else if (mUnk648 != 0 && mUnk648->GetCategory() == 1 &&
                   ((mUnk12A4_80 && mUnkC48 != 0) || GetUnk12A7_40())) {
            atn::Vector3 rotation = atn::fn_80011034(mUnkFA4);
            atn::Vector3 translation = matrix->GetTranslation();
            atn::Vector3 side = fn_8014052C().fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
            float angle = 0.4f * -rotation.x;
            if (angle > (float)M_PI * 0.2f) {
                angle = (float)M_PI * 0.2f;
            } else if (angle < -(float)M_PI * 0.2f) {
                angle = -(float)M_PI * 0.2f;
            }
            matrix->fn_8010F668();
            matrix->fn_80149624(angle);
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "spine") == 0) {
        if (mUnk12A4_80) {
            if (mUnkC48 != 0) {
                atn::Vector3 rotation = atn::fn_80011034(mUnkFA4);
                float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
                if (atn::fn_80013404(angle) > (float)M_PI * 0.3f) {
                    angle = angle > 0.0f ? (float)M_PI * 0.3f : -(float)M_PI * 0.3f;
                }
                atn::Vector3 translation = matrix->GetTranslation();
                matrix->fn_8010F668();
                matrix->fn_801495E8(atn::RotMatrixY(angle));
                matrix->SetTranslation(translation);
            }
        } else if (mUnk648 == 0 && !mUnk12A7_40) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            matrix->fn_801495E8(atn::RotMatrixY(mUnk584 + 0.9f * mUnk580));
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "hips") == 0) {
        if (mUnk12A4_80) {
            if (mUnkC48 != 0) {
                atn::Vector3 rotation = atn::fn_80011034(mUnkFA4);
                float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
                if (atn::fn_80013404(angle) > (float)M_PI * 0.3f) {
                    if (angle > 0.0f) {
                        angle -= (float)M_PI * 0.3f;
                    } else {
                        angle += (float)M_PI * 0.3f;
                    }
                    atn::Vector3 translation = matrix->GetTranslation();
                    matrix->fn_8010F668();
                    matrix->fn_801495E8(atn::RotMatrixY(angle));
                    matrix->SetTranslation(translation);
                }
            }
        } else if (GetUnk12A7_40() && mCharaId == 700023) {
            atn::Vector3 rotation = atn::fn_80011034(mUnkFA4);
            atn::Vector3 translation = matrix->GetTranslation();
            float angle = rotation.x;
            if (angle > (float)M_PI / 4.0f) {
                angle = (float)M_PI / 4.0f;
            } else if (angle < -(float)M_PI / 4.0f) {
                angle = -(float)M_PI / 4.0f;
            }
            matrix->fn_8010F668();
            matrix->fn_80144ED4(0.5f * rotation.x);
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "rightshoulder") == 0 || strcmp(name, "leftshoulder") == 0) {
        if (mUnk648 != 0 && mUnk648->GetCategory() == 1) {
            if (mUnk12A4_80 && mUnkC48 != 0) {
                atn::Vector3 rotation = atn::fn_80011034(mUnkFA4);
                atn::Vector3 translation = matrix->GetTranslation();
                float x = rotation.x;
                if (x > (float)M_PI / 4.0f) {
                    x = (float)M_PI / 4.0f;
                } else if (x < -(float)M_PI * 0.2f) {
                    x = -(float)M_PI * 0.2f;
                }
                float y = 0.0f;
                if (strcmp(node.mName, "leftshoulder") == 0 && x < 0.0f && !GetUnk12A4_40()) {
                    if (mUnkC48 == 1) {
                        y = 0.6f * x;
                        x *= 1.1f;
                    } else {
                        y = 0.5f * x;
                    }
                }
                matrix->fn_8010F668();
                matrix->fn_801496A8(x, y, 0.0f);
                matrix->SetTranslation(translation);
            } else if (GetUnk12A7_40() && mCharaId != 700022 && mCharaId != 700023) {
                if (mModel.GetMotionNo(0) == 38 || mModel.GetMotionNo(0) == 382) {
                    if (strcmp(node.mName, "leftshoulder") == 0) {
                        atn::Vector3 rotation = atn::fn_80011034(mUnkFA4);
                        atn::Vector3 translation = matrix->GetTranslation();
                        float x = rotation.x;
                        if (x > (float)M_PI / 4.0f) {
                            x = (float)M_PI / 4.0f;
                        } else if (x < -(float)M_PI / 4.0f) {
                            x = -(float)M_PI / 4.0f;
                        }
                        matrix->fn_8010F668();
                        matrix->fn_801496A8(0.0f, 0.6f * -x - (float)M_PI * 0.015f, -x - (float)M_PI * 0.02f);
                        matrix->SetTranslation(translation);
                    }
                } else if (mModel.GetMotionNo(0) == 37 || mModel.GetMotionNo(0) == 381) {
                    atn::Vector3 rotation = atn::fn_80011034(mUnkFA4);
                    atn::Vector3 translation = matrix->GetTranslation();
                    float x = 0.6f * rotation.x;
                    if (x > (float)M_PI / 4.0f) {
                        x = (float)M_PI / 4.0f;
                    } else if (x < -(float)M_PI * 0.2f) {
                        x = -(float)M_PI * 0.2f;
                    }
                    float y = 0.0f;
                    if (strcmp(node.mName, "leftshoulder") == 0) {
                        y = 0.3f * -x;
                    }
                    matrix->fn_8010F668();
                    matrix->fn_801496A8(x, y, 0.0f);
                    matrix->SetTranslation(translation);
                }
            }
        }
    } else if (strcmp(name, "hair_b") == 0) {
        if (mUnk12A8_08 && !mUnk12A8_04) {
            int neck = mModel.GetNodeNoByName("neck", 0);
            int head = mModel.GetNodeNoByName("head", 0);
            if (neck >= 0 && head >= 0) {
                atn::Vector3 translation = matrix->GetTranslation();
                matrix->fn_8010F668();
                atn::Quaternion neckRotation;
                atn::Quaternion headRotation;
                atn::Vector3 neckDirection(0.0f, 0.0f, 1.0f);
                if ((mModel.GetMotionBuffers()[neck].mUnk00 & 2) == 2) {
                    neckRotation = mModel.GetMotionBuffers()[neck].mRotation;
                    neckRotation.operator*=(
                        atn::fn_801498D8(atn::fn_801498F0(mModel.fn_8000DD04()->mNodes[neck]->mRotation)));
                    neckDirection.fn_80011410(atn::fn_80147A08(atn::fn_801498D8(neckRotation)));
                    atn::DirectionToRotation(neckDirection);
                } else {
                    neckDirection.Set(0.0f, 0.0f, 0.0f);
                }
                atn::Vector3 headDirection(0.0f, 0.0f, 1.0f);
                if ((mModel.GetMotionBuffers()[head].mUnk00 & 2) == 2) {
                    headRotation = mModel.GetMotionBuffers()[head].mRotation;
                    headRotation.operator*=(
                        atn::fn_801498D8(atn::fn_801498F0(mModel.fn_8000DD04()->mNodes[head]->mRotation)));
                    headDirection.fn_80011410(atn::fn_80147A08(atn::fn_801498D8(headRotation)));
                    atn::DirectionToRotation(headDirection);
                } else {
                    headDirection.Set(0.0f, 0.0f, 0.0f);
                }
                matrix->fn_801496A8(0.0f, 0.0f, -(neckDirection.y + headDirection.y));
                matrix->SetTranslation(translation);
            }
        }
    }
}

// 0x80149A30
static const char* const sConditionNames[32] = {
    "ポイズン", "混乱", "サイレンス", "スロウ", "スリープ", "死亡", "石化", "マヒ",
    "シェード", "弱スロウ", "レベルダウン", "HATE集中影響", "擬似無敵", "暗闇", "フラフラ", "ベトベト",
    "チャーム", "精神異常", "盾破壊", "ガードブレイク", "呪い", "味方に当たる", "弱いポイズン", "ギャザリングスロウ",
    "ストップ", "スリップ", "スキルゲージ溜まらない", "", "", "", "", "",
};

// Is the shadow of a character left out if it is far above or below the player? Descriptive name.
static bool IsShadowLimited(const CharaTask* chara) {
    if ((chara->mUnk137C & 8) == 8) {
        return false;
    }
    if (GameTask::instance_ != 0) {
        if (GameTask::instance_->mOption.mMapType == 1) {
            return true;
        }
        if (GameTask::instance_->mOption.mMapType == 2) {
            switch (GameTask::instance_->mOption.mMapId) {
                case 2:
                case 3:
                case 10:
                case 15:
                case 16:
                case 17:
                case 27:
                case 38:
                case 46:
                case 55:
                case 56:
                case 57:
                case 58:
                case 59:
                case 64:
                case 65:
                    return true;
                case 25:
                    return GameTask::instance_->mOption.mMapSubId == 2;
                case 14:
                case 29:
                case 30:
                case 31:
                case 33:
                case 34:
                case 41:
                case 51:
                    switch (GameTask::instance_->mOption.mMapSubId) {
                        case 2:
                        case 3:
                        case 6:
                        case 11:
                            return true;
                    }
                    break;
            }
        }
    }
    return false;
}

void CharaTask::DrawRegister() {
    if (!Config::instance_->mDrawChara) {
        return;
    }
    if (!IsVisible()) {
        return;
    }
    if (mUnk12AA_02) {
        return;
    }
    float cameraDistance = (atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength();
    if (mCtrlMode != 8) {
        mModel.mUnk0AC = 1.0f;
        if ((IsUnkF() || TownTask::instance_ != 0) && cameraDistance > 360000.0f) {
            return;
        }
        if (GameTask::instance_ != 0 && GameTask::instance_->mCamera.mMode != 6) {
            atn::Vector3 position;
            if (mUnk520 >= 0) {
                position = mModel.GetNodeMatrix(mUnk520)->GetTranslation();
            } else if (mUnk524 >= 0) {
                position = mModel.GetNodeMatrix(mUnk524)->GetTranslation();
            } else {
                position = mPosition;
            }
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
            float distance = screen.z < 0.0f
                                 ? 0.0f
                                 : (atn::RenderManager::instance_->mCamera.GetPosition() - position).GetSquareLengthXZ();
            if (mType == 0) {
                int check = 1;
                if (GameTask::instance_->mCamera.mMode == 3) {
                    check = 0;
                } else if (GameTask::instance_->mCamera.mMode == 4) {
                    check = mUnk12A7_40 && !HasArms();
                }
                if (check) {
                    // Is the camera inside the character?
                    atn::Vector3 camera = atn::RenderManager::instance_->mCamera.GetPosition();
                    const atn::Matrix3x4* head = mModel.GetNodeMatrix("head");
                    const atn::Matrix3x4* neck = mModel.GetNodeMatrix("neck");
                    const atn::Matrix3x4* hips = mModel.GetNodeMatrix("hips");
                    const atn::Matrix3x4* rightShoulder = mModel.GetNodeMatrix("rightshoulder");
                    const atn::Matrix3x4* rightLeg = mModel.GetNodeMatrix("rightupleg");
                    const atn::Matrix3x4* leftShoulder = mModel.GetNodeMatrix("leftshoulder");
                    const atn::Matrix3x4* leftLeg = mModel.GetNodeMatrix("leftupleg");
                    if (head != 0 && neck != 0 && hips != 0 && rightShoulder != 0 && rightLeg != 0 &&
                        leftShoulder != 0 && leftLeg != 0) {
                        atn::Sphere sphere;
                        sphere.mCenter = head->GetTranslation();
                        sphere.mCenter.y += 0.7f;
                        sphere.mRadius = 2.3f;
                        if ((camera - sphere.mCenter).GetSquareLength() < sphere.mRadius * sphere.mRadius) {
                            return;
                        }
                        atn::ColliCapsuleShape capsule;
                        capsule.mStart = neck->GetTranslation();
                        capsule.mStart.y -= 0.2f;
                        capsule.mEnd = hips->GetTranslation();
                        capsule.mRadius = 1.9f;
                        if (atn::fn_80050A1C(camera, capsule, 0) < capsule.mRadius * capsule.mRadius) {
                            return;
                        }
                        capsule.mStart = rightShoulder->GetTranslation();
                        capsule.mEnd = rightLeg->GetTranslation();
                        capsule.mRadius = 1.9f;
                        if (atn::fn_80050A1C(camera, capsule, 0) < capsule.mRadius * capsule.mRadius) {
                            return;
                        }
                        capsule.mStart = leftShoulder->GetTranslation();
                        capsule.mEnd = leftLeg->GetTranslation();
                        capsule.mRadius = 1.9f;
                        if (atn::fn_80050A1C(camera, capsule, 0) < capsule.mRadius * capsule.mRadius) {
                            return;
                        }
                    }
                }
            } else if (mUnk12A5_40 != 1 && distance < 25.0f &&
                       atn::RenderManager::instance_->mCamera.GetPosition().y - position.y < 20.0f) {
                return;
            }
        }
    } else {
        mModel.mUnk0AC = 1.3f;
    }

    if (GameTask::instance_ != 0 && TownTask::instance_ == 0) {
        bool shown = true;
        if (GameTask::instance_ != 0) {
            switch (GameTask::instance_->GetGlobalFlag(217)) {
                case 1:
                    shown = true;
                    if (!IsUnkN() && mCtrlMode != 8) {
                        shown = false;
                    }
                    break;
                case 2:
                    shown = mCtrlMode == 8;
                    break;
                case 3:
                    shown = mType == 2;
                    break;
            }
        }
        if (shown) {
            mModel.mAttributes |= 0x400;
            if (fn_8014FB60()) {
                mUnk648->mModel.mAttributes |= 0x400;
                if (mUnk64C != 0) {
                    mUnk64C->mModel.mAttributes |= 0x400;
                }
            }
            for (unsigned int i = 0; i < 8; i++) {
                Unk680*& part = mUnk680[i];
                if (part != 0 && IsPartVisible(i)) {
                    part->mModel.mAttributes |= 0x400;
                }
            }
            for (unsigned int i = 0; i < mProtectors.size(); i++) {
                if (mProtectors[i]->GetUnk3DC_80()) {
                    mProtectors[i]->GetModel()->mAttributes |= 0x400;
                }
            }
        } else {
            mModel.mAttributes &= ~0x400;
            if (fn_8014FB60()) {
                mUnk648->mModel.mAttributes &= ~0x400;
                if (mUnk64C != 0) {
                    mUnk64C->mModel.mAttributes &= ~0x400;
                }
            }
            for (unsigned int i = 0; i < 8; i++) {
                Unk680*& part = mUnk680[i];
                if (part != 0 && IsPartVisible(i)) {
                    part->mModel.mAttributes &= ~0x400;
                }
            }
            for (unsigned int i = 0; i < mProtectors.size(); i++) {
                if (mProtectors[i]->GetUnk3DC_80()) {
                    mProtectors[i]->GetModel()->mAttributes &= ~0x400;
                }
            }
        }
    }

    bool shadow = true;
    if (IsShadowLimited(this) && PlayerManager::instance_ != 0) {
        const CharaTask* player = PlayerManager::instance_->GetHead();
        if (player != 0 && mType != 0) {
            atn::Vector3 move = player->mPosition - mPosition;
            shadow = atn::fn_80011220(move.y) < 20.0f;
        }
    }
    if (mUnk12A7_08 || mUnk12AB_02 || (mUnk137C & 8) == 8) {
        shadow = false;
    }
    if (shadow) {
        mModel.mAttributes |= 4;
    } else {
        mModel.mAttributes &= ~4;
    }
    mModel.DrawRegister();

    int armed = fn_8014FB60();
    if (armed) {
        if (lbl_8087F610 != 0 && (mUnk678 != 0 || mUnk67C != 0)) {
            if (mUnk678 != 0 && !mUnk678->VFunc01()) {
                mUnk648->VFunc03();
            }
            if (mUnk67C != 0 && !mUnk67C->VFunc01() && mUnk64C != 0) {
                mUnk64C->VFunc03();
            }
        } else {
            if (shadow) {
                mUnk648->mModel.mAttributes |= 4;
            } else {
                mUnk648->mModel.mAttributes &= ~4;
            }
            mUnk648->VFunc03();
            if (mUnk64C != 0) {
                if (shadow) {
                    mUnk64C->mModel.mAttributes |= 4;
                } else {
                    mUnk64C->mModel.mAttributes &= ~4;
                }
                mUnk64C->VFunc03();
            }
        }
    } else {
        if (mUnk648 != 0) {
            mUnk648->fn_80044E0C(1);
        }
        if (mUnk64C != 0) {
            mUnk64C->fn_80044E0C(1);
        }
    }

    int shield = !HasUnk1208() && !(108 <= mModel.GetMotionNo(0) && mModel.GetMotionNo(0) <= 112) && !fn_8014FCE8();
    for (unsigned int i = 0; i < 8; i++) {
        Unk680*& part = mUnk680[i];
        if (part != 0 && IsPartVisible(i)) {
            if (part->mKind == 4 && mStatus.fn_8013A16C(0x80000)) {
                continue;
            }
            if (part->mKind == 4) {
                if (shadow) {
                    part->mModel.mAttributes |= 4;
                } else {
                    part->mModel.mAttributes &= ~4;
                }
            }
            if (part->mKind != 4 || shield) {
                part->fn_80565F38();
            }
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        if (mProtectors[i]->GetUnk3DC_80()) {
            mProtectors[i]->refresh();
        }
    }
    if (mCharaId == 700022) {
        mModel.fn_8009373C("op_03_shield1", shield);
        mModel.fn_8009373C("op_03_shield2", shield);
        mModel.fn_8009373C("op_04_shield_dam_a", shield);
        mModel.fn_8009373C("op_01_arm1", !shield);
        mModel.fn_8009373C("op_01_cloth1", !shield);
        mModel.fn_8009373C("op_01_cloth2", !shield);
        mModel.fn_8009373C("op_02_arm1", shield);
        mModel.fn_8009373C("op_02_cloth1", shield);
        mModel.fn_8009373C("op_02_cloth2", shield);
    } else if (mCharaId == 700023) {
        mModel.fn_8009373C("archery1", armed);
        mModel.fn_8009373C("archery1_light", armed);
        mModel.fn_8009373C("archery2", armed);
        mModel.fn_8009373C("archery2_light", armed);
    }

    // Debug display.
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(mPosition);
    float y = screen.y - 40.0f;
    if (Config::instance_->mDrawCharaColli && cameraDistance < 62500.0f) {
        atn::DrawHelper::instance_->DrawLineSphere(mUnk614, mUnk620, 0.0f, 0xFFFFFF00);
        if (screen.z > 0.0f && screen.z < 1.0f) {
            wchar_t text[256];
            atn::Font::instance_->ConvertUnicode(text, GetCharaIdName(), 256);
            float width = atn::Font::instance_->GetFontSizeUnicode(12.0f, text, true, 1, 0.0f);
            atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, y, 0.0f, 12.0f, 12.0f, text, 0xFFFFFFFF, true, 1,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            y += 12.0f;
            swprintf(text, 256, L"ControlMode %d, %d", mCtrlMode, mUnk560);
            width = atn::Font::instance_->GetFontSizeUnicode(12.0f, text, true, 1, 0.0f);
            atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, y, 0.0f, 12.0f, 12.0f, text, 0xFFFFFFFF, true, 1,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            y += 12.0f;
            swprintf(text, 256, L"Motion(blend, speed) wt(%.2f, %.2f) wk(%.2f, %.2f) rn(%.2f, %.2f)", mModel.GetUnk20(0),
                     mModel.GetMotionSpeed(0), mModel.GetUnk20(1), mModel.GetMotionSpeed(1), mModel.GetUnk20(2),
                     mModel.GetMotionSpeed(2));
            width = atn::Font::instance_->GetFontSizeUnicode(12.0f, text, true, 1, 0.0f);
            atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, y, 0.0f, 12.0f, 12.0f, text, 0xFFFFFFFF, true, 1,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            y += 12.0f;
            swprintf(text, 256, L"inertia %.2f", mUnk570);
            width = atn::Font::instance_->GetFontSizeUnicode(12.0f, text, true, 1, 0.0f);
            atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, y, 0.0f, 12.0f, 12.0f, text, 0xFFFFFFFF, true, 1,
                                                  0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            y += 12.0f;
        }
    }
    if (Config::instance_->mDrawCharaArea && cameraDistance < 62500.0f && screen.z > 0.0f && screen.z < 1.0f) {
        char text[256];
        MapManager* maps = MapManager::instance_;
        const MapPartsArea::Area* area = maps->FindArea(fn_80094F98(&mModel));
        if (area != 0) {
            sprintf(text, "Area: %s\n", area->mName);
        } else {
            sprintf(text, "Area: ---\n", area->mName);
        }
        wchar_t wide[256];
        atn::Font::instance_->ConvertUnicode(wide, text, 256);
        atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f, false, 0,
                                              0.0f, 0.0f, 0xFF000000);
        y += 12.0f;
    }
    if (Config::instance_->mDrawCharaStatus && mType != 5 && cameraDistance < 62500.0f && screen.z > 0.0f &&
        screen.z < 1.0f) {
        wchar_t wide[256];
        char text[256];
        sprintf(text, "%d: %s (%s)\n", mUnk58, mUnk60->mUnk0C, GetCharaIdName());
        atn::Font::instance_->ConvertUnicode(wide, text, 256);
        atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f, false, 0,
                                              0.0f, 0.0f, 0xFF000000);
        y += 12.0f;
        if (mType == 0) {
            swprintf(wide, 256, L"Lv %d   Life %d   Ten %.3f   Explosion %.3f", mStatus.mUnkE8.mUnk78, mStatus.mUnk224,
                     mStatus.mUnk228, mStatus.mUnk42C);
        } else if (mType == 3) {
            swprintf(wide, 256, L"Lv %d   Life %d   Ten %.3f", mStatus.mUnkE8.mUnk78, mStatus.mUnk224, mStatus.mUnk228);
        } else {
            swprintf(wide, 256, L"Lv %d   Ten %.3f", mStatus.mUnkE8.mUnk78, mStatus.mUnk228);
        }
        atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f, false, 0,
                                              0.0f, 0.0f, 0xFF000000);
        y += 12.0f;
        swprintf(wide, 256, L"HP %.2f   MP %.2f   %c", mStatus.mHP, mStatus.mUnk08, IsUnkI() ? 'D' : ' ');
        atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f, false, 0,
                                              0.0f, 0.0f, 0xFF000000);
        y += 12.0f;
        swprintf(wide, 256, L"Atk %.2f   MAtk %.2f", mStatus.mUnkE8.mUnk00, mStatus.mUnkE8.mUnk04);
        atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f, false, 0,
                                              0.0f, 0.0f, 0xFF000000);
        y += 12.0f;
        swprintf(wide, 256, L"Def %.2f   MDef %.2f", mStatus.mUnkE8.mUnk08, mStatus.mUnkE8.mUnk0C);
        atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f, false, 0,
                                              0.0f, 0.0f, 0xFF000000);
        y += 12.0f;
        for (unsigned int i = 0; i < mBufferedSkills.size(); i++) {
            const BufferedSkill& buffered = mBufferedSkills[i];
            if (buffered.mSkill != 0 && buffered.mUnk04 == 0) {
                atn::swprintf(wide, L"CIRCLE [%d:%s] count=%d", buffered.mSkill->mId, buffered.mSkill->mName,
                              buffered.mUnk08);
                atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f,
                                                      false, 0, 0.0f, 0.0f, 0xFF000000);
                y += 12.0f;
            }
        }
        for (int i = 0; i < mStatus.mUnk380.size(); i++) {
            const db::wp::BuffSP& buff = mStatus.mUnk380[i];
            wchar_t name[256];
            if (fn_8021BE98(name, buff.mUnk00)) {
                atn::swprintf(wide, L"SP [%s] count=%d", name, buff.mUnk0C);
                atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f,
                                                      false, 0, 0.0f, 0.0f, 0xFF000000);
                y += 12.0f;
            }
        }
        for (unsigned int i = 0; i < 32; i++) {
            unsigned int condition = 1 << i;
            if (mStatus.fn_8013A16C(condition)) {
                sprintf(text, "COND [%s] count=%d\n", sConditionNames[i], mStatus.fn_801333A4(condition));
                atn::Font::instance_->ConvertUnicode(wide, text, 256);
                atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wide, 0xAFFFFFFF, true, 1, 0.0f,
                                                      false, 0, 0.0f, 0.0f, 0xFF000000);
                y += 12.0f;
            }
        }
    }
    if (Config::instance_->mDrawDamageSphere) {
        for (unsigned int i = 0; i < mDamageSpheres.size(); i++) {
            atn::Sphere sphere;
            sphere.mCenter = mDamageSpheres[i].mPosition;
            sphere.mRadius = mDamageSpheres[i].mRadius;
            atn::DrawHelper::instance_->DrawLineSphere(sphere.mCenter, sphere.mRadius, 0.0f, 0xFFFFFFFF);
        }
    }

    bool hide = false;
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 8 && Event::Manager::s_Instance != 0 &&
        fn_80481654(Event::Manager::s_Instance)) {
        hide = true;
    }
    if (IsDeletedTask()) {
        return;
    }
    if (hide) {
        return;
    }
    if (mUnk12A6_04 && BattleTask::instance_ != 0) {
        fn_8010A4A8(BattleTask::instance_, this);
    }
    if (lbl_8087F610 == 0 || lbl_8087F610->IsUnkA()) {
        if ((mStatus.mUnk14 & 0x2000) == 0x2000) {
            atn::Vector3 position = mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
            const wchar_t* text;
            if (mType == 2 && !mStatus.fn_8013A16C(0x100) && !mStatus.fn_8013A16C(0x10000) && !IsMpMode01()) {
                text = lbl_8087F1E4->GetText(63);
            } else {
                text = lbl_8087F1E4->GetText(64);
            }
            float size = 12.0f;
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 1, 0.0f);
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
            if (screen.z > 0.0f && screen.z < 1.0f) {
                atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, screen.y, 0.0f, size, size, text, 0xA000FFFF,
                                                      true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            }
        } else if (mStatus.fn_8013A16C(1)) {
            atn::Vector3 position = mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
            const wchar_t* text = lbl_8087F1E4->GetText(32);
            float size = 12.0f;
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 1, 0.0f);
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
            if (screen.z > 0.0f && screen.z < 1.0f) {
                atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, screen.y, 0.0f, size, size, text, 0xD0AA88AA,
                                                      true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            }
        } else if (mStatus.fn_8013A16C(0x400000)) {
            atn::Vector3 position = mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
            const wchar_t* text = lbl_8087F1E4->GetText(48);
            float size = 12.0f;
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 1, 0.0f);
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
            if (screen.z > 0.0f && screen.z < 1.0f) {
                atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, screen.y, 0.0f, size, size, text, 0xC0AA88FF,
                                                      true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            }
        }
    }

    // The mark over an enemy that has noticed the player.
    if (mAIData.mPick.mFirstState != 0 && mType == 2) {
        if (IsUnkI()) {
            return;
        }
        if (mAIData.mPick.mFirstState == 2) {
            return;
        }
        atn::Vector3 position = mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
        float size = 30.0f * (1.0f + 0.4f * mUnk12C8);
        const wchar_t* text60 = lbl_8087F1E4->GetText(60);
        const wchar_t* text61 = lbl_8087F1E4->GetText(61);
        const wchar_t* text = lbl_8087F1E4->GetText(463);
        unsigned int color = 0xA0FFC040;
        if ((!mAIData.mPick.fn_8011D21C() && (mAIData.mPick.mFlags & 2) == 2) || (mAIData.mPick.mFlags & 4) == 4) {
            size *= 0.6f;
        } else if (mAIData.mPick.mFirstState == 1) {
            text = text61;
            color = 0xA0FF4040;
        } else {
            text = text60;
        }
        if (mAIData.mPick.mState == 1 && (mAIData.mPick.mFlags & 4) != 4 && mAIData.mPick.mUnk04 >= 90) {
            text = 0;
        }
        if (text == 0) {
            return;
        }
        float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 1, 0.0f);
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
        if (screen.z > 0.0f && screen.z < 1.0f) {
            if (GameTask::instance_ != 0 && GameTask::instance_->mCamera.mMode != 6) {
                screen.y = MIN(MAX(screen.y, 0.1f * atn::GraphicsDevice::instance_->mHeight),
                               0.9f * atn::GraphicsDevice::instance_->mHeight - size);
            }
            atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, screen.y - 12.0f - mUnk12C8, 0.0f, size, size,
                                                  text, color, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        }
    } else if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != 0) {
        if (mAIData.mPick.mFirstState != 0) {
            atn::Vector3 position = mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
            const wchar_t* text60 = lbl_8087F1E4->GetText(60);
            const wchar_t* text61 = lbl_8087F1E4->GetText(61);
            const wchar_t* text = mAIData.mPick.mFirstState == 1 ? text61 : text60;
            unsigned int color = mAIData.mPick.mFirstState == 1 ? 0xA0FF4040 : 0xA0FFC040;
            float size = 30.0f * (1.0f + 0.4f * mUnk12C8);
            float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 1, 0.0f);
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
            if (screen.z > 0.0f && screen.z < 1.0f) {
                atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, screen.y - 12.0f - mUnk12C8, 0.0f, size,
                                                      size, text, color, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            }
        }
    } else if (mCtrlMode == 6 && mUnk560 == 96 && !mStatus.fn_80134290()) {
        atn::Vector3 position = mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
        const wchar_t* text = lbl_8087F1E4->GetText(60);
        float size = 30.0f * (1.0f + 0.4f * mUnk12C8);
        float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 1, 0.0f);
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
        if (screen.z > 0.0f && screen.z < 1.0f) {
            atn::DrawHelper::instance_->DrawFontU(screen.x - width * 0.5f, screen.y - 12.0f - mUnk12C8, 0.0f, size, size,
                                                  text, 0xA0FFC040, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        }
    }
}

// 0x8014BDB0
void CharaTask::SetMindows(atn::MindowsFolder* folder) {
    if (folder == 0) {
        return;
    }
    char name[256];
    sprintf(name, "%s [%d]", GetCharaIdName(), mUnk58);
    atn::MindowsFolder* chara = mMindowsFolder.CreateFolder(folder, name);
    chara->AddVector3("position", &mPosition, -9999.0f, 9999.0f, 1.0f, 0, 0);
    chara->AddVector3Radian("rotation", &mRotation, -360.0f, 360.0f, 10.0f, 0, 0);
    chara->AddVector3("scale", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    chara->AddFloat("moveSpeed", &mMoveSpeed, 0.0f, 9999.0f, 0.05f, 0, 0);
    chara->AddInt("ctrlMode", &mCtrlMode, 0, 10, 1, 0, 0);
    chara->AddFlag("invincible", &mUnk54C, 4, 0, 0);
    chara->AddInt("attackedMax", &mAttackedMax, 0, 16, 1, 0, 0);
    if (mType == 0 || mType == 3) {
        fn_8012AD20(&mSightControl, chara);
    }
    if (mType == 2) {
        atn::MindowsFolder* pick = chara->AddFolder("Pick");
        pick->AddFloat("DetectRadius", &mAIData.mPick.mDetectRadius, 0.0f, 9999.0f, 1.0f, 0, 0);
        pick->AddFloat("WarnRadius", &mAIData.mPick.mWarnRadius, 0.0f, 9999.0f, 1.0f, 0, 0);
        pick->AddInt("WarpPointId", &mAIData.mPick.mWarpPointId, 0, 9999999, 1, 0, 0);
        pick->AddInt("SafeAreaId", &mAIData.mPick.mSafeAreaId, 0, 9999999, 1, 0, 0);
        pick->AddFloat("SightRadius", &mAIData.mPick.mSightRadius, 0.0f, 9999.0f, 1.0f, 0, 0);
        pick->AddInt("UnsafeAreaId", &mAIData.mPick.mUnsafeAreaId, 0, 9999999, 1, 0, 0);
    }
}

// 0x8014C0B4
void CharaTask::fn_8014C0B4(int index, int motionNo) {
    mUnk484[index] = motionNo;
    switch (index) {
        case 1: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 0.2f;
            mUnk500.x = speed * mUnk514;
            break;
        }
        case 2: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 0.8f;
            mUnk500.y = speed * mUnk514;
            break;
        }
        case 3: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 1.0f;
            mUnk500.z = speed * mUnk514;
            break;
        }
        case 27: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 0.25f;
            mUnk50C = speed * mUnk514;
            break;
        }
    }
}

// 0x8014C228
void CharaTask::fn_8014C228() {
    fn_8014C0B4(0, mUnk510);
    fn_8014C0B4(1, 20);
    fn_8014C0B4(2, 26);
    if (db::GetPlayerTypeFromCharaId(mCharaId) == 0) {
        fn_8014C0B4(3, 35);
    } else {
        fn_8014C0B4(3, 32);
    }
    fn_8014C0B4(4, 40);
    fn_8014C0B4(5, 405);
    fn_8014C0B4(6, 406);
    fn_8014C0B4(7, 433);
    fn_8014C0B4(8, 434);
    fn_8014C0B4(9, 407);
    fn_8014C0B4(10, 408);
    fn_8014C0B4(11, 435);
    fn_8014C0B4(12, 436);
    fn_8014C0B4(13, 409);
    fn_8014C0B4(14, 410);
    fn_8014C0B4(15, 437);
    fn_8014C0B4(16, 438);
    fn_8014C0B4(17, 411);
    fn_8014C0B4(18, 412);
    fn_8014C0B4(19, 342);
    fn_8014C0B4(20, 342);
    fn_8014C0B4(22, 348);
    fn_8014C0B4(21, 349);
    fn_8014C0B4(23, 350);
    fn_8014C0B4(24, 351);
    fn_8014C0B4(25, 448);
    fn_8014C0B4(26, 449);
    fn_8014C0B4(27, 454);
    fn_8014C0B4(28, 455);
    fn_8014C0B4(29, 456);
    fn_8014C0B4(30, 457);
    fn_8014FD30();
}

// 0x8014C468
void CharaTask::fn_8014C468() {
    if (mUnk648 == 0) {
        fn_8014C0B4(0, mUnk510);
        return;
    }
    switch (mUnk648->mCategory) {
        case 0:
            if (mParam->mUnk11C == 2) {
                fn_8014C0B4(0, 4);
            } else if (db::GetPlayerTypeFromCharaId(mCharaId) == 0) {
                fn_8014C0B4(0, 5);
            } else {
                fn_8014C0B4(0, 3);
            }
            break;
        case 1:
            fn_8014C0B4(0, 0);
            break;
        case 2:
            fn_8014C0B4(0, 1);
            break;
    }
}

// 0x8014C540
static const atn::Scene* GetModelScene(const atn::ModelBase& model) {
    return model.mScene == 0 ? atn::RenderManager::instance_->mScene : model.mScene;
}

void CharaTask::fn_8014C540() {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk56D4 == 0 && GameTask::instance_->mUnk54E4 != 8) {
        fn_8012E540(&mStatus);
    }
    mStatus.CalcBaseParam();
    fn_80178BFC();
    mUnk12A8_80 = 0;
    mUnk12A8_40 = 0;
    if (mType == 2) {
        for (const BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
            if ((skill->mUnk0C & 2) == 2) {
                if (Config::instance_->mPlayer.mCircleComboType == 0) {
                    mUnk12A8_80 = 1;
                } else {
                    mUnk12A8_40 = 1;
                }
                break;
            }
        }
    }
    if (mUnk640 > 0) {
        mUnk640--;
    }
    mUnkFB0--;
    if (mUnkFB0 < -60) {
        mUnkFB0 = -60;
        mUnkFB4 = 0;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk56D4 == 0 && mUnkF94 > 0 && !mUnk12A5_80) {
        mUnkF94--;
        if (mUnkF94 == 0) {
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnStone(this, 0));
        }
    }
    if (mUnk12A6_01 && mUnkF9C > 0) {
        mUnkF9C--;
    }
    if (mType == 0) {
        if ((mStatus.mUnk0C & 1) == 1) {
            atn::RenderConfig::ColorMatrix param = atn::RenderConfig::instance_->mColorMatrix;
            param.mUnk4C = 1.0f - mStatus.fn_801333A4(1) / 900.0f;
            atn::RenderConfig::instance_->mColorMatrix = param;
        }
        if (mUnkF84 > 0) {
            mUnkF84--;
            if (fn_8012476C(&Config::instance_->mUnk48C, 34)) {
                mUnkF84 -= 10;
            }
            if (mUnkF84 <= 0) {
                if ((mStatus.mUnk0C & 0x100) == 0x100) {
                    mStatus.ClearCondition(0x100);
                    fn_80167038();
                }
                if ((mStatus.mUnk0C & 0x10000) == 0x10000) {
                    mStatus.ClearCondition(0x10000);
                    fn_80167640();
                }
            }
        }
    }
    if (mUnk12AB_80 && (mType == 0 || mType == 3)) {
        mUnk1398--;
        if (mUnk1398 <= 0) {
            mUnk1398 = rand() % 60 + 60;
            if (ColliAttrManager::instance_ != 0) {
                ColliAttrManager::instance_->PlayMapEfp(this);
            }
        }
    }

    // The effect of water around the character: attributes 28 and 29.
    bool water = false;
    if (ColliAttrManager::instance_ != 0 && mUnk634 >= 28 && mUnk634 <= 29 && !mStatus.mUnkE8.fn_801404E0(0x200)) {
        water = true;
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        water = false;
    }
    if (mUnk12A8_10) {
        atn::Vector3 position = mPosition;
        position.y = -GetModelScene(mModel)->mUnk154.mDistance * GetModelScene(mModel)->mUnk154.mNormal.y + 0.01f;
        mUnkF20 = atn::TransMatrix(position);
        mUnkF20 *= atn::EulerMatrixYXZ(mRotation);
        if (!water) {
            atn::EffectManager::instance_->GroupClear(&mUnkF20, 0, 0);
            mUnk12A8_10 = 0;
        }
    } else if (water) {
        atn::Vector3 position = mPosition;
        position.y = -GetModelScene(mModel)->mUnk154.mDistance * GetModelScene(mModel)->mUnk154.mNormal.y + 0.01f;
        mUnkF20 = atn::TransMatrix(position);
        mUnkF20 *= atn::EulerMatrixYXZ(mRotation);
        atn::RenderManager* render = atn::RenderManager::instance_;
        atn::Color color = fn_800C122C(render, fn_80094F98(&mModel))->mUnk02C;
        const atn::EffFile* eff = ColliAttrManager::instance_->GetEff(mUnk634, 0);
        if (eff != 0) {
            fn_80232B7C(&mUnkF20, 0);
            atn::EffectManager::instance_->PlayEx(eff, -1, 5, &mUnkF20, 0, 0, 1.0f, &color, 0, -1, 1);
            mUnk12A8_10 = 1;
        }
    }

    if (GetUnk12A4_80() && !IsUnkM()) {
        mUnkC4C++;
        if (mUnkC4C > 30) {
            mStatus.mUnkE8.mUnk8C += mStatus.fn_80134168(56, -1) / 100.0f;
            if (IsMpMode01()) {
                mStatus.mUnkE8.mUnk8C += IsMpMode1() ? 0.1f : 0.15f;
            }
        }
    } else {
        mUnkC4C = 0;
    }
    if (mUnkFE0 > 0) {
        if (!mUnk12A8_80) {
            mUnkFE0--;
        }
    } else {
        mUnkFDC = 0;
        mUnkFE0 = 0;
        mUnkFE4 = 0;
    }
    if (BattleTask::instance_ != 0) {
        bool hide = false;
        if (HasEventManager() && fn_80481654(Event::Manager::s_Instance)) {
            hide = true;
        }
        fn_8010C00C(BattleTask::instance_, this);
        if (mUnk12A9_04) {
            if ((mStatus.mUnk0C & 0x100000) != 0x100000 || hide) {
                mUnk12A9_04 = 0;
                BattleTask::instance_->fn_80107CA8(this, 1);
            }
        } else if ((mStatus.mUnk0C & 0x100000) == 0x100000 && !hide) {
            mUnk12A9_04 = 1;
            BattleTask::instance_->fn_80107BE8(this, &mModel);
        }
    }
    if (mType == 0 && FindBufferedSkill(0, 0x440000) != 0) {
        const db::Skill* skill = FindBufferedSkill(0, 0x440000);
        if (skill != 0 && BattleTask::instance_ != 0) {
            // Hits everybody near the character.
            atn::Sphere sphere;
            sphere.mCenter = mPosition;
            sphere.mRadius = skill->mUnk58;
            int id = skill->mUnk70 + 100000;
            const db::Skill* attack = db::GetSkill(skill->mUnk70);
            for (PlayerTask* chara = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0; chara != 0;
                 chara = chara->GetNext()) {
                if (chara->IsUnkD() && chara->fn_8015EB2C() && !chara->IsUnkC() &&
                    chara->mUnk12A5_40 != 1 && !chara->fn_8016F3D0(this, 1) && !chara->fn_801533C8(id, attack)) {
                    atn::Sphere target;
                    target.mCenter = chara->mUnk614;
                    target.mRadius = chara->mUnk620;
                    if (atn::fn_80051A88(sphere, target)) {
                        fn_800FC410(BattleTask::instance_, this, chara, 0, attack, id, 30);
                    }
                }
            }
            for (EnemyTask* chara = EnemyManager::instance_ != 0 ? EnemyManager::instance_->GetHead() : 0; chara != 0;
                 chara = chara->GetNext()) {
                if (chara->IsUnkD() && chara->fn_8015EB2C() && !chara->IsUnkC() &&
                    chara->mUnk12A5_40 != 1 && !chara->fn_8016F3D0(this, 1) && !chara->fn_801533C8(id, attack)) {
                    atn::Sphere target;
                    target.mCenter = chara->mUnk614;
                    target.mRadius = chara->mUnk620;
                    if (atn::fn_80051A88(sphere, target)) {
                        fn_800FC410(BattleTask::instance_, this, chara, 0, attack, id, 30);
                    }
                }
            }
        }
    }
    if (mUnk12A4_10) {
        float rate = Config::instance_->mAttractHate.mExplsnAddTime;
        if (0.0f != rate) {
            mStatus.fn_8012F188(rate / 30.0f);
        }
    }
}

// 0x8014DEE4
void CharaTask::ChangeArms(int index, int a, int b) {
    if (mArms.size() == 0) {
        return;
    }
    if (index >= (int)mArms.size()) {
        return;
    }
    if (lbl_8087F610 != 0 && mParam->mUnk11C == 2 && mArms.size() > 2) {
        if ((index == 1 && mArms[1]->mCategory == 0) || (index == 0 && mArms[2]->mCategory == 0)) {
            Arms* arms = mArms[1];
            mArms[1] = mArms[2];
            mArms[2] = arms;
            mUnk64C = index == 0 ? arms : 0;
        }
    }
    if (mUnk648 != 0) {
        mUnk648->fn_80044E0C(1);
    }
    if (mUnk64C != 0) {
        mUnk64C->fn_80044E0C(1);
    }
    mUnk674 = index;
    mUnk648 = mArms[index];
    if (index == 0 && mUnk678 != 0 && mUnk678->VFunc01() == 0) {
        mUnk648 = mUnk678;
    }
    if (a != 0) {
        return;
    }
    if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8016F4D8(this)) {
        mAIData.mTarget->fn_8016F5EC(this);
    }
    if (mUnk648->mCategory == 0) {
        fn_8014EE48();
    }
    mStatus.CalcBaseParam();
    if (SkillEffectManager::instance_ != 0) {
        SkillEffectManager::instance_->fn_8059C088(this);
    }
    mStatus.fn_8013407C();
    if (BattleTask::instance_ != 0) {
        fn_8010C00C(BattleTask::instance_, this);
    }
    if (b == 0) {
        switch (mUnk648->mCategory) {
            case 0:
                if (mParam->mUnk11C == 2) {
                    fn_8014C0B4(0, 4);
                    fn_8014C0B4(1, 22);
                    fn_8014C0B4(2, 28);
                    fn_8014C0B4(3, 34);
                    fn_8014C0B4(4, 42);
                    fn_8014C0B4(5, 413);
                    fn_8014C0B4(6, 414);
                    fn_8014C0B4(7, 442);
                    fn_8014C0B4(8, 443);
                    fn_8014C0B4(9, 415);
                    fn_8014C0B4(10, 416);
                    fn_8014C0B4(11, 444);
                    fn_8014C0B4(12, 445);
                    fn_8014C0B4(13, 417);
                    fn_8014C0B4(14, 418);
                    fn_8014C0B4(15, 446);
                    fn_8014C0B4(16, 447);
                    fn_8014C0B4(17, 419);
                    fn_8014C0B4(18, 420);
                    fn_8014C0B4(19, 362);
                    fn_8014C0B4(20, 362);
                    fn_8014C0B4(22, 348);
                    fn_8014C0B4(21, 349);
                    fn_8014C0B4(23, 350);
                    fn_8014C0B4(24, 351);
                } else {
                    if (db::GetPlayerTypeFromCharaId(mCharaId) == 0) {
                        fn_8014C0B4(0, 5);
                    } else {
                        fn_8014C0B4(0, 3);
                    }
                    fn_8014C0B4(1, 21);
                    fn_8014C0B4(2, 27);
                    fn_8014C0B4(3, 33);
                    fn_8014C0B4(4, 41);
                    fn_8014C0B4(5, 405);
                    fn_8014C0B4(6, 406);
                    fn_8014C0B4(7, 433);
                    fn_8014C0B4(8, 434);
                    fn_8014C0B4(9, 407);
                    fn_8014C0B4(10, 408);
                    fn_8014C0B4(11, 435);
                    fn_8014C0B4(12, 436);
                    fn_8014C0B4(13, 409);
                    fn_8014C0B4(14, 410);
                    fn_8014C0B4(15, 437);
                    fn_8014C0B4(16, 438);
                    fn_8014C0B4(17, 411);
                    fn_8014C0B4(18, 412);
                    if (mUnk648->mParam->mUnk7C == 1) {
                        fn_8014C0B4(19, 357);
                        fn_8014C0B4(20, 357);
                        fn_8014C0B4(22, 358);
                        fn_8014C0B4(21, 359);
                        fn_8014C0B4(23, 360);
                        fn_8014C0B4(24, 361);
                    } else {
                        fn_8014C0B4(19, 342);
                        if (mModel.GetMotion(343) != 0) {
                            fn_8014C0B4(20, 343);
                        } else {
                            fn_8014C0B4(20, 342);
                        }
                        fn_8014C0B4(22, 348);
                        fn_8014C0B4(21, 349);
                        fn_8014C0B4(23, 350);
                        fn_8014C0B4(24, 351);
                    }
                }
                break;
            case 1: {
                fn_8014C0B4(0, 0);
                fn_8014C0B4(1, 18);
                fn_8014C0B4(2, 24);
                fn_8014C0B4(3, 30);
                int type = db::GetPlayerTypeFromCharaId(mCharaId);
                int motion = 37;
                if (type == 0) {
                    motion = 38;
                }
                fn_8014C0B4(4, motion);
                fn_8014C0B4(5, 389);
                fn_8014C0B4(6, 390);
                fn_8014C0B4(7, 421);
                fn_8014C0B4(8, 422);
                fn_8014C0B4(9, 391);
                fn_8014C0B4(10, 392);
                fn_8014C0B4(11, 423);
                fn_8014C0B4(12, 424);
                fn_8014C0B4(13, 393);
                fn_8014C0B4(14, 394);
                fn_8014C0B4(15, 425);
                fn_8014C0B4(16, 426);
                fn_8014C0B4(17, 395);
                fn_8014C0B4(18, 396);
                fn_8014C0B4(19, 342);
                fn_8014C0B4(20, 342);
                fn_8014C0B4(22, 348);
                fn_8014C0B4(21, 349);
                fn_8014C0B4(23, 350);
                fn_8014C0B4(24, 351);
                break;
            }
            case 2:
                fn_8014C0B4(0, 1);
                fn_8014C0B4(1, 19);
                fn_8014C0B4(2, 25);
                fn_8014C0B4(3, 31);
                fn_8014C0B4(4, 39);
                fn_8014C0B4(5, 397);
                fn_8014C0B4(6, 398);
                fn_8014C0B4(7, 427);
                fn_8014C0B4(8, 428);
                fn_8014C0B4(9, 399);
                fn_8014C0B4(10, 400);
                fn_8014C0B4(11, 429);
                fn_8014C0B4(12, 430);
                fn_8014C0B4(13, 401);
                fn_8014C0B4(14, 402);
                fn_8014C0B4(15, 431);
                fn_8014C0B4(16, 432);
                fn_8014C0B4(17, 403);
                fn_8014C0B4(18, 404);
                fn_8014C0B4(19, 342);
                fn_8014C0B4(20, 342);
                fn_8014C0B4(22, 348);
                fn_8014C0B4(21, 349);
                fn_8014C0B4(23, 350);
                fn_8014C0B4(24, 351);
                break;
        }
        if (mParam->mUnk11C == 2) {
            fn_8014C0B4(25, 452);
            fn_8014C0B4(26, 453);
            fn_8014C0B4(27, 462);
            fn_8014C0B4(28, 463);
            fn_8014C0B4(29, 464);
            fn_8014C0B4(30, 465);
        } else if (mUnk680[4] != 0) {
            fn_8014C0B4(25, 450);
            fn_8014C0B4(26, 451);
            fn_8014C0B4(27, 458);
            fn_8014C0B4(28, 459);
            fn_8014C0B4(29, 460);
            fn_8014C0B4(30, 461);
        } else if (mUnk648->mParam->mUnk7C == 1) {
            fn_8014C0B4(25, 452);
            fn_8014C0B4(26, 453);
            fn_8014C0B4(27, 462);
            fn_8014C0B4(28, 459);
            fn_8014C0B4(29, 464);
            fn_8014C0B4(30, 465);
        } else if (mCharaId == 100105) {
            fn_8014C0B4(25, 2);
            fn_8014C0B4(26, 51);
            fn_8014C0B4(27, 20);
            fn_8014C0B4(28, 20);
            fn_8014C0B4(29, 20);
            fn_8014C0B4(30, 20);
        } else {
            fn_8014C0B4(25, 448);
            fn_8014C0B4(26, 449);
            fn_8014C0B4(27, 454);
            fn_8014C0B4(28, 455);
            fn_8014C0B4(29, 456);
            fn_8014C0B4(30, 457);
        }
        fn_8014FD30();
    }
    fn_8014EF48();
}

// 0x8014EE48
void CharaTask::fn_8014EE48() {
    if (mParam->mUnk11C == 2 && mArms.size() >= 2) {
        mUnk64C = mArms[1];
        if (mUnk67C != 0 && mUnk67C->VFunc01() == 0) {
            mUnk64C = mUnk67C;
        }
    }
}

// 0x8014EEC4
void CharaTask::fn_8014EEC4(int a) {
    if (mUnk648 != 0) {
        mUnk648->fn_80044E0C(1);
    }
    if (mUnk64C != 0) {
        mUnk64C->fn_80044E0C(1);
    }
    mUnk674 = -1;
    mUnk648 = 0;
    mUnk64C = 0;
    if (a == 0) {
        fn_8014C228();
    }
}

// 0x8014EF48
void CharaTask::fn_8014EF48() {
    if (mUnk648 != 0) {
        mUnk648->mParentMtx = mModel.GetNodeMatrix("rightwepoint");
        mUnk648->mMtx = lbl_807C7060;
        if (mUnk64C != 0) {
            if (mUnk12AB_20) {
                mUnk64C->mParentMtx = mModel.GetNodeMatrix("leftwepoint");
                mUnk64C->mMtx = lbl_807C7060;
            } else {
                mUnk64C->mParentMtx = mModel.GetNodeMatrix("leftwepoint");
                atn::Matrix3x4 matrix = atn::EulerMatrix(atn::Vector3((float)M_PI, (float)M_PI, 0.0f));
                matrix = matrix * atn::TransMatrix(atn::Vector3(0.0f, 0.6f, 0.0f));
                mUnk64C->mMtx = matrix;
            }
        }
    }
}

// 0x8014F2B4
void CharaTask::EquipArms(int kind, int id, int a) {
    if (lbl_8087F610 != 0) {
        int player = db::GetPlayerTypeFromCharaId(mCharaId);
        if (0 <= player && player < 7 && mArms.size() < 2 && kind == 0) {
            int number = fn_804EB754(lbl_8087F610, this, a);
            if (number >= 0) {
                if (number >= 1000 && fn_80206B14(0, number) == 0) {
                    fn_80211940(db::GetItem(fn_80206BE4(fn_80206B14(0, number % 1000))), number / 1000);
                }
                id = number;
            }
        }
    } else if (Inventory::instance_ != 0 && a >= 0) {
        int number = Inventory::instance_->fn_8044D3A0(a, mCharaId);
        if (number >= 0) {
            id = number;
        }
    }
    Arms* arms = fn_800457A4(kind, id, 0, this, 0);
    if (arms != 0) {
        if (a >= 0) {
            mArms.insert(mArms.begin() + a, arms);
        } else {
            mArms.push_back(arms);
        }
    }
}

// 0x8014F4FC
void CharaTask::fn_8014F4FC(int kind, int id) {
    for (unsigned int i = 0; i < mArms.size(); i++) {
        if (kind == mArms[i]->mCategory && id == mArms[i]->mNumber) {
            delete *(mArms.begin() + i);
            mArms.erase(mArms.begin() + i);
            break;
        }
    }
}

// 0x8014F5D4
void CharaTask::fn_8014F5D4(int index, int kind, int id) {
    delete *(mArms.begin() + index);
    mArms.erase(mArms.begin() + index);
    EquipArms(kind, id, index);
}

// 0x8014F698
void CharaTask::fn_8014F698(int kind, int id, int notify) {
    fn_8014F960(0);
    Arms* arms = fn_800457A4(kind, id, 0, this, 0);
    mUnk678 = arms;
    arms->mUnk288 = 5;
    arms->mUnk28C = 1;
    if (mParam->mUnk11C == 2) {
        arms = fn_800457A4(kind, id, 0, this, 0);
        mUnk67C = arms;
        arms->mUnk288 = 5;
        arms->mUnk28C = 1;
    }
    mUnk12A9_20 = 1;
    if (notify) {
        EventHookList::Instance().Call(9, this, &id);
    }
}

// 0x8014F960
void CharaTask::fn_8014F960(int notify) {
    if (mUnk678 != 0) {
        delete mUnk678;
        mUnk678 = 0;
        if (mUnk67C != 0) {
            delete mUnk67C;
            mUnk67C = 0;
        }
        if (mUnk674 == 0) {
            ChangeArms(0, 0, 0);
        }
        if (notify) {
            EventHookList::Instance().Call(9, this, (int*)0);
        }
    }
}

// 0x8014FAD0
int CharaTask::IsLoadingArms() {
    int loading = 0;
    for (unsigned int i = 0; i < mArms.size(); i++) {
        if (mArms[i] != 0 && mArms[i]->VFunc01()) {
            loading = 1;
        }
    }
    return loading;
}

// 0x8014FB60
bool CharaTask::fn_8014FB60() {
    if (lbl_8087F610 != 0 && mUnk674 == 0) {
        if (mUnk678 != 0 && (mUnk678->VFunc01() || mUnk678 != mUnk648)) {
            return false;
        }
        if (mUnk67C != 0 && (mUnk67C->VFunc01() || mUnk67C != mUnk64C)) {
            return false;
        }
    }
    if (mUnk648 != 0 && !mUnk12A7_08 && mUnk1208 == 0 && mUnkF54 == 0 && mUnk139C == 0 && mUnk13FC == 0 &&
        !(mCtrlMode == 6 && (mUnk560 == 0x3A || mUnk560 == 0x54 || mUnk560 == 0x79 || mUnk560 == 0x8A))) {
        if (mUnk12A7_04) {
            int motion = mModel.GetMotionNo(0);
            return 108 <= motion && motion < 112;
        }
        return true;
    }
    return false;
}

// 0x8014FCC4
bool CharaTask::fn_8014FCC4() const {
    return mUnk648 != 0 && mUnk648->mCategory == 0;
}

// 0x8014FCE8
bool CharaTask::fn_8014FCE8() const {
    return mUnk648 != 0 && mUnk648->mCategory == 1;
}

// 0x8014FD0C
bool CharaTask::fn_8014FD0C() const {
    return mUnk648 != 0 && mUnk648->mCategory == 2;
}

// 0x8014FD30
void CharaTask::fn_8014FD30() {
    if (mUnkAC != 3) {
        return;
    }
    if (mUnk680[0] != 0 && mUnk680[0]->mNumber % 1000 / 10 == 46) {
        fn_80093F1C(&mModel, "leftcoat1", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
        fn_80093F1C(&mModel, "leftcoat2", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
        fn_80093F1C(&mModel, "rightcoat1", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
        fn_80093F1C(&mModel, "rightcoat2", lbl_807C7030, lbl_807C7030, atn::Vector3(1.0f, 1.0f, 1.0f), 8);
        if (mUnk484[0] == 2) {
            fn_8014C0B4(0, 6);
        }
        if (mUnk484[1] == 20) {
            fn_8014C0B4(1, 23);
        }
        if (mUnk484[2] == 26) {
            fn_8014C0B4(2, 29);
        }
        if (mUnk484[3] == 32) {
            fn_8014C0B4(3, 36);
        }
    } else {
        fn_80094778(&mModel, "leftcoat1");
        fn_80094778(&mModel, "leftcoat2");
        fn_80094778(&mModel, "rightcoat1");
        fn_80094778(&mModel, "rightcoat2");
        if (mUnk484[0] == 6) {
            fn_8014C0B4(0, 2);
        }
        if (mUnk484[1] == 23) {
            fn_8014C0B4(1, 20);
        }
        if (mUnk484[2] == 29) {
            fn_8014C0B4(2, 26);
        }
        if (mUnk484[3] == 36) {
            fn_8014C0B4(3, 32);
        }
    }
}

// 0x8014FF9C
void CharaTask::fn_8014FF9C(int kind, int number, int a) {
    if (mUnk680[kind] != 0) {
        delete mUnk680[kind];
        mUnk680[kind] = 0;
    }
    const Inventory::Unk8450::Unk00C* color = 0;
    int colorNo = 0;
    if (kind < 4) {
        if (lbl_8087F610 != 0) {
            int player = db::GetPlayerTypeFromCharaId(mCharaId);
            if (0 <= player && player < 7 && fn_804EB654(lbl_8087F610, this, kind) != 0) {
                const MP::ArmorInfo* info = fn_804EB654(lbl_8087F610, this, kind);
                number = info->mNumber;
                if (number >= 1000 && db::GetEquipParam(kind, number) == 0) {
                    fn_80211940(db::GetItem(db::GetItemIdByArmor(db::GetEquipParam(kind, number % 1000))), number / 1000);
                }
                colorNo = 0;
                if (info->mUnk004_8000) {
                    color = &info->mUnk04C;
                    a = info->mUnk004_4000;
                }
            }
        } else if (Inventory::instance_ != 0) {
            colorNo = Inventory::instance_->fn_8044D1A4(kind, mCharaId);
            if (colorNo >= 0) {
                color = Inventory::instance_->fn_8044D034(colorNo);
            }
        }
    }
    mUnk680[kind] = new (MEMORY_TAG_0, "", "", 0) Unk680(kind, number, colorNo, this, color, 0, a, 1, 1);
    if (kind == 0) {
        fn_8014FD30();
    }
}

// 0x80150178
void CharaTask::fn_80150178(int kind, Unk680* a) {
    if (mUnk680[kind] != 0) {
        delete mUnk680[kind];
    }
    mUnk680[kind] = a;
    if (kind == 0) {
        fn_8014FD30();
    }
}

// 0x801501F0
void CharaTask::SetComboParam(CharaTask* attacker) {
    if (!attacker->fn_801789D8(0, 0x4000000) && attacker != 0 && attacker->fn_8017A450()) {
        return;
    }
    bool combo = false;
    if (mUnk12A8_80) {
        combo = true;
    } else {
        if (attacker != mUnkFDC) {
            if (lbl_8087F610 == 0) {
                if ((attacker != 0 && attacker->mType == 0) || (mUnkFDC != 0 && mUnkFDC->mType == 0)) {
                    combo = true;
                }
            } else if (!fn_804EB818(lbl_8087F610, attacker) && !fn_804EB818(lbl_8087F610, mUnkFDC)) {
                if (attacker != 0 && attacker->mUnkF14 > 0 && mUnkFDC != 0 && mUnkFDC->mUnkF14 > 0 &&
                    attacker->mUnkF14 == mUnkFDC->mUnkF14) {
                    combo = true;
                }
            }
        }
        if (attacker->fn_801789D8(0, 0x4000000)) {
            combo = true;
        }
    }
    if (combo) {
        fn_80150460(attacker, mUnkFE4 + 1);
    } else {
        fn_80150460(attacker, 1);
    }
}

// 0x80150460
void CharaTask::fn_80150460(CharaTask* attacker, int count) {
    CharaTask* previous = mUnkFDC;
    mUnkFE4 = count;
    mUnkFDC = attacker;
    mUnkFE0 = 60;
    if (attacker != 0) {
        CharaStatus& status = attacker->mStatus;
        if (status.fn_80133EE8(10) != 0) {
            mUnkFE0 += status.fn_80133F18(10, -1) * 30;
        } else if (previous != 0 && previous->mUnk648 != 0 && previous->mUnk648->HasSp(8, 0, 10, -1)) {
            mUnkFE0 += previous->mUnk648->fn_80045694(8, 0, 10, -1)->mUnk04 * 30;
        }
        if (attacker->fn_801789D8(0, 0x4000000) || (previous != 0 && previous->fn_801789D8(0, 0x4000000))) {
            mUnkFE0 += 150;
        }
    }
}

// 0x8015061C
int CharaTask::fn_8015061C(const CharaTask* chara) const {
    int result = 0;
    if (mUnk12A8_80) {
        result = 1;
    } else if (lbl_8087F610 == 0) {
        if (mUnkFDC != 0 && mUnkFDC->mType == 0) {
            result = 1;
        }
    } else if (mUnkFDC != 0 && mUnkFDC != chara && mUnkFDC->fn_8016F3D0(chara, 1)) {
        result = 1;
    }
    return result;
}

// 0x8015076C
void CharaTask::fn_8015076C(int a, const atn::Vector3& direction, const atn::Vector3& b, int c, unsigned int flags,
                            AttackInfo* info) {
    DamageEvent event;
    event.mUnk00 = a;
    event.mDirection = direction;
    event.mUnk10 = b;
    event.mUnk1C = c;
    event.mFlags = flags;
    if (info != 0 && info->mUnk64.mUnk1C_80) {
        event.mDirection = info->mUnk28 * 5.0f;
        event.mFlags |= 0x10000;
    }
    EventHookList::Instance().Call(14, this, &event);
    if (HasUnkF54()) {
        fn_80175A38();
    }
    if (mDamageInfos.full()) {
        return;
    }
    if (GetUnk12A7_04() && (flags & 0x10000000) != 0x10000000) {
        mDamageInfos.push_back(DamageInfo(a, c));
        return;
    }
    float power = direction.GetSquareLength();
    bool alleyWay = IsUnkE();
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 0x23:
            case 0x24:
            case 0x2E:
            case 0x34:
            case 0x35:
            case 0x79:
            case 0x84:
            case 0x8A:
            case 0x8E:
                power = 0.0f;
                break;
        }
    }
    if ((flags & 8) != 8 && mCtrlMode == 6 && mUnk560 == 0x1E && mSkill != 0 &&
        (mSkill->mType == 1 || mSkill->mType == 4)) {
        power = 0.0f;
    }
    if (fn_8017B16C() && mCtrlMode == 6 && (mUnk560 == 0x1D || mUnk560 == 0x1F) && mUnk674 >= 0) {
        ChangeArms(0, 0, 0);
    }
    if (GameTask::GetInstance()->GetGlobalFlag(103) && IsPlayer() && !mStatus.GetUnk0C_20()) {
        atn::ColliEntry entry;
        atn::Vector3 start = mPosition + atn::Vector3(0.0f, 5.0f, 0.0f);
        atn::Vector3 end = mPosition + atn::Vector3(0.0f, 5.0f, 0.0f) + direction * 8.0f;
        if (fn_801404F8()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) &&
            (entry.mUnk3C & 4) == 4) {
            entry.mUnk04 -= atn::Vector3(0.0f, 5.0f, 0.0f);
            fn_8016DA4C();
            if (mUnk1208 != 0) {
                fn_801750FC();
            }
            fn_8015CC70(mPosition, entry.mUnk04, entry.mUnk28);
            mDamageInfos.push_back(DamageInfo(a, c));
            return;
        }
    }
    bool release = mUnk1208 != 0;
    if (mActionMode != 3 && mActionMode != 4) {
        float limit = IsUnkG() ? 5.0f : 7.0f;
        if ((mUnk137C & 2) == 2) {
            atn::Vector3 rotation(mRotation);
            atn::ColliEntry entry;
            atn::Vector3 start = mPosition + fn_8014052C() * 10.0f;
            atn::Vector3 end = mPosition + fn_8014052C() * -10.0f;
            start.y -= 10.0f;
            end.y -= 10.0f;
            if (fn_801404F8()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                rotation = atn::fn_80011034(entry.mUnk28);
            }
            fn_8016DA4C();
            fn_801698E4(rotation);
        } else if (info != 0 && (info->mSkill->mUnk90 & 0x4000) == 0x4000 && mStatus.fn_8013A16C(0x4000)) {
            fn_801681B0(direction, 0, (info->mSkill->mUnkAC >> 9) & 1);
        } else if (info != 0 && info->mAttacker != 0 && info->mAttacker->GetStatus()->fn_80133EE8(24) != 0 &&
                   mStatus.fn_8013A16C(0x4000)) {
            fn_801681B0(direction, info->mAttacker->GetStatus()->fn_80133F18(24, -1) * 30, 0);
        } else if ((flags & 0x400) != 0x400 && (flags & 1) != 1) {
            if ((flags & 0x20) == 0x20) {
                if (!mUnk12A4_80 && !GetStatus()->mUnkE8.fn_801404E0(0x10) && !(mCtrlMode == 6 && mUnk560 == 0x17)) {
                    fn_8015E1B8(direction);
                }
            } else if ((flags & 8) == 8) {
                if (!mUnk12A4_80 && !GetStatus()->mUnkE8.fn_801404E0(0x10) && !(mCtrlMode == 6 && mUnk560 == 0x17)) {
                    if ((flags & 0x2000) == 0x2000) {
                        fn_8015DEC0(direction);
                    } else {
                        float speed = 0.1f;
                        if (info != 0 && (info->mSkill->mUnkAC & 0x20000000) == 0x20000000) {
                            speed = 0.6f;
                        }
                        fn_8015D8C0(direction, info != 0 ? info->mAttacker : 0, speed);
                    }
                }
            } else if (info != 0 && (info->mSkill->mUnk90 & 0x20000) == 0x20000 && mStatus.fn_8013A16C(0x20000)) {
                fn_80168824((info->mSkill->mUnkAC >> 9) & 1);
            } else if (power > limit * limit || (flags & 0x10000) == 0x10000) {
                fn_8016DA4C();
                if (!(mCtrlMode == 6 && mUnk560 == 0x17)) {
                    fn_8015E7A0(direction, info != 0 ? info->mUnk58 : -1, 0);
                }
                if (mAIData.mTarget != 0) {
                    mAIData.mTarget->fn_8016F5EC(this);
                }
            } else if (power > 0.1f * 0.1f) {
                bool damage = true;
                if (mCtrlMode == 6) {
                    switch (mUnk560) {
                        case 0x01:
                        case 0x02:
                        case 0x03:
                        case 0x06:
                        case 0x07:
                        case 0x0A:
                        case 0x0B:
                        case 0x0F:
                        case 0x11:
                        case 0x12:
                        case 0x13:
                        case 0x17:
                        case 0x18:
                        case 0x19:
                        case 0x1A:
                        case 0x1B:
                        case 0x1C:
                        case 0x23:
                        case 0x24:
                        case 0x28:
                        case 0x29:
                        case 0x2D:
                        case 0x2E:
                        case 0x30:
                        case 0x31:
                        case 0x32:
                        case 0x33:
                        case 0x34:
                        case 0x35:
                        case 0x3E:
                        case 0x44:
                        case 0x4C:
                        case 0x4D:
                        case 0x54:
                        case 0x55:
                        case 0x5B:
                        case 0x5D:
                        case 0x65:
                        case 0x6A:
                        case 0x6E:
                        case 0x6F:
                        case 0x70:
                        case 0x71:
                        case 0x72:
                        case 0x73:
                        case 0x74:
                        case 0x75:
                        case 0x76:
                        case 0x77:
                        case 0x7B:
                        case 0x7C:
                        case 0x7D:
                        case 0x7E:
                        case 0x7F:
                        case 0x82:
                        case 0x84:
                            damage = false;
                            break;
                        case 0x21:
                            if (mUnk1208 != 0 && mUnk1208->GetVisible()) {
                                damage = false;
                            }
                            break;
                        case 0x0E:
                            if (!mControl || mControl->VFunc19() == 0) {
                                damage = false;
                            }
                            break;
                    }
                }
                if (mUnk12A4_80 && IsPlayer() && power < 9.0f) {
                    damage = false;
                }
                if (damage) {
                    fn_8016DA4C();
                    fn_8015E4B0(direction, info != 0 ? info->mUnk54 : -1);
                    if (mAIData.mTarget != 0) {
                        mAIData.mTarget->fn_8016F5EC(this);
                    }
                } else {
                    release = false;
                }
            } else {
                release = false;
            }
        }
    }
    if (release) {
        fn_801750FC();
    }
    if (alleyWay && !IsUnkE()) {
        if (mStatus.fn_80134270() || mStatus.fn_80134290() || mStatus.fn_801342B0()) {
            if (mStatus.GetUnk0C_800()) {
                BattleCharaTask::NextActionCommand command(2);
                command.mUnk08 = 60;
                command.mUnk04 = rand() % 5;
                if ((IsUnkL() || IsUnkG()) && static_cast<BattleCharaTask*>(this)->GetUnk146C() <= 0) {
                    static_cast<BattleCharaTask*>(this)->SetNextAction(command);
                }
            } else {
                mAIData.mUnk2B4 = 30;
            }
        }
        fn_803E2110(GameUI::instance_, 1, this);
    }
    mDamageInfos.push_back(DamageInfo(a, c));
}

// 0x80151270
// Can the character be thrown off its feet?
static int fn_80151270(const CharaTask* chara) {
    if (chara == 0 || (chara->mStatus.mUnk0C & 0x20) == 0x20) {
        return 0;
    }
    if ((chara->mUnk54C & 0x1000000) == 0x1000000 || (chara->mUnk137C & 2) == 2) {
        return 0;
    }
    if ((chara->mUnk137C & 0x10000) == 0x10000) {
        return 0;
    }
    if (chara->mUnk12A7_08) {
        return 0;
    }
    switch (chara->mCtrlMode) {
        case 5:
            return 0;
        case 6:
            switch (chara->mUnk560) {
                case 2:
                    if (chara->mModel.GetMotionNo(0) == 490) {
                        return 0;
                    }
                    break;
                case 24:
                case 25:
                case 26:
                case 40:
                case 41:
                case 44:
                    return 0;
                case 68:
                    return 0;
            }
            break;
        case 7:
            if (chara->mType == 0) {
                return 0;
            }
            break;
        case 10:
            return 0;
    }
    if ((chara->mStatus.mUnk0C & 0x10) == 0x10 || (chara->mStatus.mUnk0C & 0x40) == 0x40 ||
        (chara->mStatus.mUnk0C & 0x4000) == 0x4000 || (chara->mStatus.mUnk0C & 0x80) == 0x80) {
        return 0;
    }
    return 1;
}

// 0x801513D0
void CharaTask::Damaged(AttackInfo& info, int a) {
    if ((mFlags & 1) != 1 || fn_8021AA48(info.mSkill)) {
        fn_80151448(info);
        DamagedSub(info);
    }
}

bool CharaTask::IsUnkK() const {
    if (mType == 0 && Config::instance_->mPlayer.mUnk34 != 0 && mParam->mUnk11C == 1) {
        return true;
    }
    if (mType == 0 && mUnk12A9_02) {
        return true;
    }
    return false;
}

// 0x80151448
static bool IsZero(float value) {
    return atn::fn_80011220(value) < FLT_EPSILON;
}

void CharaTask::fn_80151448(AttackInfo& info) {
    unsigned int ignore = info.mUnk50;
    unsigned int flags = info.mUnk0C;
    mUnk12A6_02 = 0;
    if ((ignore & 0x40) != 0x40 && mUnk12A6_04) {
        flags |= 0x40;
    }
    if ((ignore & 0x400) != 0x400 && mCtrlMode == 6 && mUnk560 >= 1 && mUnk560 <= 2) {
        flags |= 0x400;
    }
    if ((ignore & 0x1000) != 0x1000) {
        if (mCtrlMode == 6 && mUnk560 == 0x60) {
            flags |= 0x1000;
        }
        if ((mAIData.mPick.fn_8011D21C() == 0 && (mAIData.mPick.mFlags & 2) == 2) ||
            (mAIData.mPick.mFlags & 4) == 4) {
            flags |= 0x1000;
        }
    }
    if ((info.mSkill->mUnkAC & 4) == 4) {
        ignore |= 8;
    }
    if (info.mAttacker != 0 && info.mAttacker->mStatus.fn_80133EE8(0x48) != 0) {
        ignore |= 8;
    }
    if ((ignore & 8) != 8 && info.mUnk48 != 0) {
        flags |= 8;
    }
    if ((ignore & 8) == 8) {
        flags |= 0x400000;
    }
    if ((ignore & 0x20) != 0x20 && (info.mSkill->mUnkAC & 0x400) == 0x400 && mUnk12A4_80) {
        flags |= 0x20;
    }
    if ((ignore & 0x20000) != 0x20000 && mUnk12A8_40) {
        flags |= 0x20000;
    }
    if (info.mUnk44 == 0) {
        atn::Vector3 direction(0.0f, 0.0f, mUnk12A4_80 ? 1.0f : -1.0f);
        direction.fn_80011410(atn::RotMatrixY(mRotation.y));
        float dot = direction.fn_801A03E8(info.mUnk28);
        if ((ignore & 0x10) == 0x10) {
            flags &= ~0x10;
            if (info.mAttacker != 0) {
                info.mAttacker->mStatus.fn_80133E24(-1, 0x10);
                if (info.mAttacker->mStatus.fn_80133F6C(-1, -1) <= 0) {
                    info.mUnk0C &= ~0x2000000;
                    info.mUnk94 &= ~0x2000000;
                }
            }
        }
        if ((ignore & 8) != 8 && mUnk12A7_20 &&
            (dot > (float)cos(0.5f * Config::GetInstance()->mGuard.mTheta) || mUnk12A9_01 || (lbl_8087F610 != 0 && mType == 0)) &&
            !mStatus.fn_80267B30() && !IsZero(mStatus.mUnkE8.mUnk1C)) {
            flags |= 8;
        }
        if (BattleTask::instance_ != 0 && fn_8010CD3C(BattleTask::instance_, 5, this, this)) {
            fn_8010CF28(BattleTask::instance_, 5, this, this);
            flags |= 0x20;
        }
        if ((ignore & 0x80) != 0x80 && info.mTarget != 0) {
            if (info.mTarget->mStatus.fn_8013A16C(0x10)) {
                flags |= 0x80;
            }
            if (info.mTarget->mStatus.fn_8013A16C(0x4000)) {
                flags |= 0x80;
            }
        }
        bool combo = false;
        if (info.mAttacker != 0) {
            if (info.mAttacker->fn_8017A450() == 0) {
                combo = true;
            }
            if (info.mAttacker->fn_8017A450() % 2 == 0 && info.mAttacker->FindBufferedSkill(0, 0x4000000) != 0) {
                combo = true;
            }
            if (info.mAttacker->mCtrlMode == 6 && info.mAttacker->mUnk560 == 9) {
                combo = true;
            }
        }
        if (combo) {
            SetComboParam(info.mAttacker);
            info.mUnk64.mUnk10 = mUnkFE4;
        } else {
            info.mUnk64.mUnk10 = 0;
        }
        if (GameTask::instance_->GetGlobalFlag(1352) == 1 && mType != 0 && info.mSkill->mId != 0xD0) {
            flags |= 0x2008;
            info.mAttacker->StartGuarded(1);
        } else if (GameTask::instance_->GetGlobalFlag(40) == 0 && info.mAttacker != 0 &&
                   !info.mAttacker->mStatus.mUnkE8.fn_801404E0(4)) {
            bool guard = false;
            if ((flags & 8) == 8 && mUnk12A7_20 && !mUnk12A4_80 && !info.mUnk64.mUnk1C_80) {
                guard = true;
            }
            if (lbl_8087F610 == 0 && !mStatus.fn_801346C8(2, 0) && !mStatus.fn_801346C8(3, 0)) {
                guard = false;
            }
            if (guard) {
                if (fn_80041A28(1, this, info.mAttacker) == 3) {
                    flags |= 0x2008;
                    info.mAttacker->StartGuarded(1);
                } else {
                    mUnk12A6_02 = mUnk12A7_20 && mUnkF58 >= 15;
                }
            }
        }
        SkillOption option;
        option.mUnk00 = info.mUnk64.mUnk10;
        option.mUnk04 = info.mUnk5C;
        option.mUnk08 = info.mUnk60;
        option.mUnk14 = mUnk12A5_40;
        fn_8003EA3C(&info.mUnk64, info.mSkill, info.mAttacker, info.mTarget, flags, &option, 0, 0);
        if (info.mUnk64.mUnk1C_40) {
            flags = (flags & ~8) | 0x200000;
        }
        if (info.mUnk64.mUnk1C_20) {
            flags &= ~0x2000000;
        }
        if (info.mUnk64.mUnk1C_10) {
            flags &= ~0x8000;
        }
        if (info.mTarget != 0 && info.mTarget->mType == 2 && info.mUnk64.mAmount < 0) {
            fn_80150460(info.mAttacker, 1);
        }
        if (info.mUnk64.mKind == 1) {
            fn_8015076C(info.mUnk34, info.mUnk10, info.mUnk1C, info.mUnk38, flags, &info);
        }
        info.mUnk88 = info.mSkill->mUnkC4;
        if ((flags & 0x20) == 0x20) {
            info.mUnk84 = 2;
        } else if ((flags & 8) == 8) {
            info.mUnk84 = 1;
        } else {
            info.mUnk84 = 0;
        }
        info.mUnk8C = 1;
        info.mUnk90 = 1;
    } else if (info.mUnk44 == 1) {
        if ((ignore & 8) != 8) {
            Config* config = Config::GetInstance();
            if (mUnk12A7_20) {
                atn::Vector3 direction(0.0f, 0.0f, mUnk12A4_80 ? 1.0f : -1.0f);
                direction.fn_80011410(atn::RotMatrixY(mRotation.y));
                float dot = direction.fn_801A03E8(info.mUnk28);
                if ((dot > (float)cos(0.5f * config->mGuard.mTheta) || (lbl_8087F610 != 0 && mType == 0)) &&
                    !mStatus.fn_80267B30() && !IsZero(mStatus.mUnkE8.mUnk1C)) {
                    flags |= 8;
                }
            }
        }
        if ((ignore & 1) != 1 && (mType == 0 || lbl_8087F610 != 0) && mUnk12A4_80 &&
            !IsUnkM()) {
            flags |= 1;
        }
        SkillOption option(0);
        option.mUnk14 = mUnk12A5_40;
        if (GameTask::instance_ != 0 && info.mAttacker != 0 && info.mAttacker->mType == 0 && info.mSkill != 0 &&
            info.mSkill->mId == 0x133) {
            option.mUnk0C = GameTask::instance_->GetGlobalFlag(218);
        }
        if (info.mAttacker != 0 && info.mAttacker->mStatus.fn_80134134(0x43) != 0) {
            option.mUnk10 = 100.0f / (100.0f + info.mAttacker->mStatus.fn_80134168(0x43, -1));
        }
        fn_8003EA3C(&info.mUnk64, info.mSkill, info.mAttacker, info.mTarget, flags, &option, 0, 0);
        if (info.mUnk64.mUnk1C_40) {
            flags = (flags & ~8) | 0x200000;
        }
        if (info.mUnk64.mUnk1C_20) {
            flags &= ~0x2000000;
        }
        if (info.mUnk64.mUnk1C_10) {
            flags &= ~0x8000;
        }
        if (info.mUnk64.mKind == 1) {
            fn_8015076C(info.mUnk34, info.mUnk10, info.mUnk1C, info.mUnk38, flags, &info);
        }
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk84 = (flags & 8) ? 1 : 0;
        info.mUnk8C = 1;
        info.mUnk90 = 1;
        if ((info.mSkill->mUnkAC & 0x8000) == 0x8000 && fn_80151270(this) && !mUnk12A7_04) {
            if (mUnk1208 != 0) {
                gmk::ScriptParam param;
                param.mState = 3;
                param.mUnk10 = this;
                mUnk1208->ScriptTrigger(&param);
                mUnk1208->SetUnk520(0xFF);
                mUnk1208 = 0;
            }
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSlip(this, 1));
        }
        if (info.mSkill->mId == 0x147) {
            info.mUnk90 = 0;
        }
    } else if (info.mUnk44 == 2) {
        if ((ignore & 8) != 8) {
            if (info.mSkill->mType == 1) {
                if ((mType == 0 || lbl_8087F610 != 0) && GetUnk12A4_80() && !IsUnkM()) {
                    flags |= 0x80009;
                } else if (mUnk12A7_20 && !mStatus.fn_80267B30() &&
                           !(atn::fn_80011220(mStatus.mUnkE8.mUnk1C) < FLT_EPSILON)) {
                    flags |= 0x80008;
                }
            } else if (mUnk12A7_20 && !mStatus.fn_80267B30() && !IsZero(mStatus.mUnkE8.mUnk1C)) {
                flags |= 8;
            }
        }
        SkillOption option;
        option.mUnk04 = info.mUnk5C;
        fn_8003EA3C(&info.mUnk64, info.mSkill, info.mAttacker, info.mTarget, flags, &option, 0, 0);
        if (info.mUnk64.mUnk1C_40) {
            flags = (flags & ~8) | 0x200000;
        }
        if (info.mUnk64.mUnk1C_20) {
            flags &= ~0x2000000;
        }
        if (info.mUnk64.mUnk1C_10) {
            flags &= ~0x8000;
        }
        if (info.mUnk64.mKind == 1) {
            fn_8015076C(info.mUnk34, info.mUnk10, info.mUnk1C, info.mUnk38, flags, &info);
        }
        info.mUnk88 = -1;
        if (info.mSkill != 0 && info.mSkill->mId == 0xA4) {
            info.mUnk88 = 2;
        }
        info.mUnk84 = 0;
        info.mUnk8C = info.mAttacker != 0;
        info.mUnk90 = 1;
        if ((info.mSkill->mUnkAC & 0x8000) == 0x8000 && fn_80151270(this) && !mUnk12A7_04) {
            if (mUnk1208 != 0) {
                gmk::ScriptParam param;
                param.mState = 3;
                param.mUnk10 = this;
                mUnk1208->ScriptTrigger(&param);
                mUnk1208->SetUnk520(0xFF);
                mUnk1208 = 0;
            }
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSlip(this, 1));
        }
        if (info.mSkill->mId == 0x147) {
            info.mUnk90 = 0;
        }
    } else if (info.mUnk44 == 3) {
        fn_8003EA3C(&info.mUnk64, info.mSkill, info.mAttacker, info.mTarget, flags, &lbl_807C6B90, 0, 0);
        if (info.mUnk64.mUnk1C_40) {
            flags = (flags & ~8) | 0x200000;
        }
        if (info.mUnk64.mUnk1C_20) {
            flags &= ~0x2000000;
        }
        if (info.mUnk64.mUnk1C_10) {
            flags &= ~0x8000;
        }
        info.mUnk88 = -1;
        info.mUnk84 = 0;
        info.mUnk8C = info.mAttacker != 0;
        if (info.mUnk64.mAmount == 0 && info.mUnk64.mUnk08 == 0 && info.mUnk64.mUnk0C == 0 &&
            !info.mUnk64.mUnk1C_80) {
            info.mUnk90 = 0;
        } else {
            info.mUnk90 = 1;
        }
    }
    info.mUnk94 = flags;
    if (info.mUnk64.mAmount > 0) {
        mUnkC4C = 0;
    }
    if (mUnk12A4_10 && !fn_8016DCD4()) {
        fn_80164DCC(1);
    }
}

// 0x80152A20
void CharaTask::DamagedSub(AttackInfo& info) {}

// 0x80152A24
int CharaTask::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                 const atn::Vector3& b) const {
    if (mUnk12A4_80) {
        return 0;
    }
    if (mStatus.fn_80267B30()) {
        return 0;
    }
    if (skill->mType == 1) {
        if (mType == 0) {
            if (mUnk12A7_20 && mCtrlMode != 6) {
                bool guard = mUnkF58 < 30 || (mStatus.mUnk14 & 1) == 1;
                if (b.fn_801A03E8(-fn_8014052C()) > -0.70710677f && guard) {
                    if (mStatus.fn_801346C8(2, 0) || mStatus.fn_801346C8(3, 0) || mStatus.fn_801346C8(46, 0) ||
                        lbl_8087F610 != 0) {
                        return 2;
                    }
                    return 1;
                }
            }
        } else if (mType == 3 && BattleTask::instance_ != 0) {
            bool guard = false;
            if (mUnk12A7_20 && mCtrlMode != 6 && (mStatus.mUnk14 & 1) == 1) {
                guard = true;
            }
            if (fn_8010CD3C(BattleTask::instance_, 8, this, attacker)) {
                guard = true;
            }
            if (b.fn_801A03E8(-fn_8014052C()) > -0.70710677f && guard) {
                if (FindBufferedSkill(6025) != 0) {
                    return 2;
                }
                return 1;
            }
        }
    }
    return 0;
}

// 0x80152D10
void CharaTask::SetDead() {
    ClearConditionEffect();
    fn_80178A6C();
    mActionMode = 2;
    mStatus.fn_8012DD70();
    mAIData.fn_8011BEB8(0);
    if (GetUnk12A4_80()) {
        fn_801539E0();
    }
    if (GetUnk12A7_20()) {
        SetUnk12A7_20(0);
    }
    if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8016F4D8(this)) {
        mAIData.mTarget->fn_8016F5EC(this);
    }
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801059F8(this);
        BattleTask::instance_->fn_80105B3C(this);
    }
    mUnk12AA_01 = 0;
    mUnkFB8 = 0.0f;
    mUnkFBC = 0.0f;
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801059F8(this);
        BattleTask::instance_->fn_80105B3C(this);
    }
    mUnk12AA_01 = 0;
    mUnkFB8 = 0.0f;
    mUnkFBC = 0.0f;
    fn_80164DCC(1);
    mUnkFC0 = 0;
    mUnk12AA_04 = 1;
}

// 0x80153004
void CharaTask::ClearConditionEffect() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107850(&mModel);
        BattleTask::instance_->fn_80107798(&mModel, 1);
        BattleTask::instance_->fn_80107A68(&mModel);
        BattleTask::instance_->fn_80107B20(&mModel);
        BattleTask::instance_->fn_80107E58(&mModel);
        BattleTask::instance_->fn_80107FC8(&mModel);
        BattleTask::instance_->fn_80108080(&mModel);
    }
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801079B0(&mModel);
    }
    if (mUnk12A5_10 && mType == 0) {
        mUnk12A5_10 = 0;
        atn::RenderConfig::ColorMatrix param = atn::RenderConfig::instance_->mColorMatrix;
        param.mEnabled = mUnk12A5_08;
        param.mUnk48 = 0;
        param.mUnk4C = 0.0f;
        atn::RenderConfig::instance_->mColorMatrix = param;
    }
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107F10(&mModel);
    }
    if (mActionMode == 3) {
        mActionMode = 0;
        SetControlMode(mPrevCtrlMode);
    }
    mStatus.ClearCondition(0x40);
    mUnkF94 = -1;
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107BD8(&mModel);
        BattleTask::instance_->fn_80107380(this);
    }
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107D94(&mModel);
    }
}

// 0x801533C8
bool CharaTask::fn_801533C8(int id, const db::Skill* skill) const {
    for (const DamageInfo* info = mDamageInfos.begin(); info != mDamageInfos.end(); info++) {
        if (info->mUnk00 == id) {
            return true;
        }
    }
    if (GameTask::instance_->mUnk54E4 == 9) {
        return true;
    }
    if (!IsUnkD()) {
        return true;
    }
    if (mUnk12AA_02) {
        return true;
    }
    if (IsUnkF() && (skill == 0 || (skill->mUnkAC & 0x20000) != 0x20000)) {
        return true;
    }
    if ((mUnk54C & 4) == 4) {
        return true;
    }
    if (mDamageInfos.full()) {
        return true;
    }
    if (skill != 0 && (skill->mUnkAC & 0x4000) == 0x4000) {
        return false;
    }
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 27:
            case 141:
                if (mType != 2) {
                    return true;
                }
                break;
            case 28:
            case 59:
            case 64:
            case 75:
            case 76:
            case 77:
            case 81:
            case 95:
            case 100:
            case 101:
            case 102:
            case 103:
            case 105:
            case 110:
            case 111:
            case 113:
            case 116:
            case 117:
            case 118:
            case 119:
            case 123:
            case 126:
            case 127:
            case 133:
            case 134:
            case 135:
            case 136:
            case 139:
            case 140:
            case 142:
                return true;
            case 10:
            case 128:
                if (mType == 0) {
                    return true;
                }
                break;
            case 132:
                if (skill == 0 || (!fn_8021A8D0(skill) && !fn_8021A918(skill))) {
                    return true;
                }
                break;
            case 30:
                if (skill == 0 || (!fn_8021A8D0(skill) && !fn_8021A918(skill) && !fn_8021A888(skill))) {
                    if (!mStatus.mUnkE8.fn_801404E0(0x100)) {
                        return true;
                    }
                }
                break;
            case 5:
                if (SetConfig::instance_->mUnk28 == 0) {
                    return mModel.GetMotionFrame(0) < 8.0f;
                }
                break;
        }
    } else if (mCtrlMode == 5) {
        return true;
    }
    return false;
}

// 0x80153698
void CharaTask::fn_80153698(const GameScene::HideWall& edge, int a) {
    mUnk12A4_80 = 1;
    mUnkC48 = 0;
    mUnkC14 = (edge.mEnd - edge.mStart).GetNormalize();
    mUnkC20 = edge.mStart;
    mUnkC2C = edge.mEnd;
    mUnkC44 = edge.mFlags;
    mUnkC40 = edge.mUnk34;
    mUnkC38 = edge.mStartNo;
    mUnkC3C = edge.mEndNo;
    mUnk12A4_40 = mUnkC40 != 0;
    mUnk12A6_40 = 1;
    atn::ColliSegment segment;
    segment.mStart = mUnkC20;
    segment.mEnd = mUnkC2C;
    atn::Vector3 nearest;
    atn::fn_80050A1C(mPosition, segment, &nearest);
    mPosition = nearest;
    if (fn_8014052C().fn_801A03E8(mUnkC14) >= 0.0f) {
        mUnk12A4_20 = 1;
    } else {
        mUnk12A4_20 = 0;
    }
    GameScene* scene = GameTask::instance_->GetScene();
    if (scene != 0 && mUnkC44 == 0) {
        scene->mUnkAC[mUnkC38 - 1].mUnk3C = 1;
        scene->mUnkAC[mUnkC3C - 1].mUnk3C = 1;
    }
    if (a == 0) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        if (mUnk12A4_40) {
            mModel.SetMotion(0, mUnk12A4_20 ? GetUnk484(5) : GetUnk484(6), 0.0f, 1, 0, 0.1f, 1);
        } else {
            mModel.SetMotion(0, mUnk12A4_20 ? GetUnk484(7) : GetUnk484(8), 0.0f, 1, 0, 0.1f, 1);
        }
        atn::SE::Play(sSoundNames[3], mPosition, 1.0f, 0, -1);
        if (Config::instance_->mAttractHate.mHideReset != 0) {
            fn_80164DCC(1);
        }
    }
    if (mType == 0 && GameTask::instance_->GetGlobalFlag(0xED) == 0 && GameTask::instance_->GetGlobalFlag(0xEA) == 1) {
        GameTask::instance_->SetGlobalFlag(0xED, 1, 0);
    }
}

// 0x801539E0
void CharaTask::fn_801539E0() {
    mUnk12A4_80 = 0;
    mUnk12A4_40 = 0;
    GameScene* scene = GameTask::instance_->GetScene();
    if (scene != 0 && mUnkC38 > 0 && mUnkC3C > 0) {
        scene->mUnkAC[mUnkC38 - 1].mUnk3C = 0;
        scene->mUnkAC[mUnkC3C - 1].mUnk3C = 0;
    }
    if (IsUnkK()) {
        if (GameTask::instance_->GetGlobalFlag(0x25) >= 1) {
            fn_8014EEC4(0);
        } else if (mUnk674 >= 0) {
            ChangeArms(0, 0, 0);
        }
    }
}

// 0x80153B44
int CharaTask::fn_80153B44() {
    int side = 0;
    if ((mUnkC44 & 1) == 1 && (mPosition - mUnkC20).GetSquareLength() < 2.0f) {
        side = 1;
    }
    if ((mUnkC44 & 2) == 2 && (mPosition - mUnkC2C).GetSquareLength() < 2.0f) {
        side = 2;
    }
    if (side == 0 && (mUnkC44 & 4) == 4) {
        side = 3;
    }
    bool retry = true;
    while (retry) {
        retry = false;
        if (side != 0 && mType == 0) {
            atn::Vector3 start = mPosition;
            if (side == 1) {
                start -= mUnkC14 * 6.0f;
            } else if (side == 2) {
                start += mUnkC14 * 6.0f;
            }
            start.y += mUnk12A4_40 && side != 3 ? 6.0f : 12.0f;
            atn::Vector3 end = start + fn_8014052C() * 5.0f;
            if (fn_801404F8()->fn_8004ED34(0, start, end, 0x80000006, 0, 0)) {
                if (mUnk12A4_40 && side != 3) {
                    retry = true;
                    side = 3;
                } else {
                    side = 0;
                }
            }
            if (side == 1 || side == 2) {
                start = mPosition;
                start.y += 6.0f;
                end = start;
                if (side == 1) {
                    end -= mUnkC14 * 6.0f;
                } else if (side == 2) {
                    end += mUnkC14 * 6.0f;
                }
                if (fn_801404F8()->fn_8004ED34(0, start, end, 0x80000006, 0, 0)) {
                    if (mUnk12A4_40 && side != 3) {
                        retry = true;
                        side = 3;
                    } else {
                        side = 0;
                    }
                }
            }
        }
    }
    return side;
}

// 0x80153FA0
void CharaTask::fn_80153FA0() {
    fn_80153FD8(fn_80153B44());
}

// 0x80153FD8
bool CharaTask::fn_80153FD8(int side) {
    mUnkC48 = side;
    if (side == 1) {
        mUnk12A4_20 = 0;
    } else if (side == 2) {
        mUnk12A4_20 = 1;
    }
    if (mUnkC48 != 0) {
        if (IsUnkK()) {
            if (mUnk674 >= 0 || GameTask::instance_->GetGlobalFlag(0x25) == 1 ||
                (GameTask::instance_->GetGlobalFlag(0x25) == 2 && fn_8013539C())) {
                ChangeArms(1, 0, 0);
            }
        }
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        if (mUnkC48 == 3) {
            if (mType == 0) {
                atn::Vector3 start = mPosition;
                start.y += 6.0f;
                atn::Vector3 end = start;
                if (mUnk12A4_20) {
                    end += mUnkC14 * 8.0f;
                } else {
                    end -= mUnkC14 * 8.0f;
                }
                if (fn_801404F8()->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
                    mUnk12A4_20 = !mUnk12A4_20;
                }
            }
            mModel.SetMotion(0, mUnk12A4_20 ? GetUnk484(17) : GetUnk484(18), 0.0f, 1, 0, 0.1f, 1);
        } else if (mUnk12A4_40) {
            mModel.SetMotion(0, mUnk12A4_20 ? GetUnk484(13) : GetUnk484(14), 0.0f, 1, 0, 0.1f, 1);
        } else {
            mModel.SetMotion(0, mUnk12A4_20 ? GetUnk484(15) : GetUnk484(16), 0.0f, 1, 0, 0.1f, 1);
        }
        atn::SE::Play(sSoundNames[4], mPosition, 1.0f, 0, -1);
        atn::EffectManager::instance_->GroupSetFlag(this, 4, 0x20);
        return true;
    }
    return false;
}

// 0x80154344
void CharaTask::fn_80154344() {
    const GameCamera& camera = GameTask::instance_->GetCamera();
    if (camera.mMode == 3 && camera.mMode == camera.mPrevMode) {
        mUnk12A6_40 = 0;
    }
    mUnkC48 = 0;
    if (IsUnkK()) {
        if (GameTask::instance_->GetGlobalFlag(0x25) >= 1) {
            fn_8014EEC4(0);
        } else if (mUnk674 >= 0) {
            ChangeArms(0, 0, 0);
        }
    }
    fn_8023A098(atn::EffectManager::instance_, this, 4, 0x20);
}

// 0x80154488
void CharaTask::fn_80154488() {
    if (!mUnk12A7_04 && (mAIData.mTarget != 0 || mAIData.mUnkD0 != 0) && mUnk12A4_80 && (mUnkC44 & 4) != 4 &&
        (mUnkC44 & 3) == 3) {
        atn::Vector3 direction;
        if (mAIData.mUnkD0 != 0) {
            direction = mAIData.mUnkD0->Slot19() - mPosition;
        } else {
            direction = mAIData.mTarget->mPosition - mPosition;
        }
        direction.fn_800F7FF0();
        atn::Vector3 side = mUnkC14.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
        side.fn_800F7FF0();
        if (atn::fn_80011220(side.fn_801A03E8(direction)) < (float)cos(M_PI / 12.0)) {
            if (side.fn_8013C394(direction).y > 0.0f) {
                mAIData.mPointMove.mUnk1C = 2;
            } else {
                mAIData.mPointMove.mUnk1C = 1;
            }
        }
    }
}

// 0x80154654
void CharaTask::fn_80154654(int a, int b) {
    static const int sNumbers[7] = {9101, 9101, 9101, 9101, 9101, 9101, -1};
    mUnkC50 = a;
    mUnkC54 = b;
    mUnk68[0] = fn_80204E04(a, b);
    int number = sNumbers[fn_8015487C()];
    if (number > 0) {
        mUnk68[2] = fn_80204E04(a, number);
    }
    mUnk68[3] = fn_80204E04(a, 9501);
    mUnk68[4] = fn_80204E04(a, 9601);
    fn_80154C08();
}

// 0x801546F4
void CharaTask::fn_801546F4(int a, atn::Vector3 position, float b) {
    int kind = fn_8015487C();
    if (kind != 6 && GameTask::instance_ != 0) {
        int idKind = fn_80179AB4();
        int number = fn_80179A34();
        if (idKind == 1 && number / 10000 == 53) {
            return;
        }
        if (idKind == 0 && number / 10000 == 8) {
            return;
        }
        const AiNumbers* numbers = GameTask::instance_->fn_80375254();
        if (numbers != 0) {
            fn_80154654(mUnkC50, numbers->mUnk08[kind]);
        }
    }
}

// 0x8015487C
int CharaTask::fn_8015487C() const {
    int kind = 0;
    switch (mParam->mUnk122) {
        case 4:
            if (mCharaId != 101101) {
                kind = 1;
            }
            break;
        case 2:
            kind = 2;
            if (mStatus.mUnk2CC.size() != 0) {
                if (mStatus.mUnk2CC[0].mUnk00 > 0 && fn_8021A8D0(db::GetSkill(mStatus.mUnk2CC[0].mUnk00))) {
                    kind = 5;
                } else if (mStatus.mUnk2CC.size() >= 2 && mStatus.mUnk2CC[1].mUnk00 > 0 &&
                           fn_8021A8D0(db::GetSkill(mStatus.mUnk2CC[1].mUnk00))) {
                    kind = 5;
                }
            }
            break;
        case 3:
            kind = 3;
            break;
    }
    return kind;
}

// 0x8015495C
void CharaTask::fn_8015495C(int a, int b, int c, int d) {
    mAIData.fn_8011BEB8(a);
    if (b && GetUnk12A4_80()) {
        fn_801539E0();
    }
    if (c && GetUnk12A7_20()) {
        SetUnk12A7_20(0);
    }
    if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8016F4D8(this)) {
        mAIData.mTarget->fn_8016F5EC(this);
    }
    if (d) {
        fn_8016DA4C();
    }
}

// 0x80154C08
bool CharaTask::HasAiTarget() const {
    if (mType != 3 || mUnk68[1] == 0) {
        return false;
    }
    return (lbl_8087EE68 != 0 ? lbl_8087EE68->fn_800185B4(this, 0) : 0) != 0;
}

void CharaTask::fn_80154C08() {
    const AiParam* previous = mUnk64;
    mUnk64 = mUnk68[0];
    if ((mStatus.mUnk0C & 0x800) == 0x800 && fn_8017A9A8()) {
        mUnk64 = mUnk68[2];
    }
    if (HasAiTarget()) {
        mUnk64 = mUnk68[1];
    }
    if (!mStatus.fn_80134208() && (mStatus.fn_80134270() || mStatus.fn_80134290() || mStatus.fn_801342B0()) &&
        (mStatus.mUnk0C & 4) == 4) {
        mUnk64 = mUnk68[3];
    }
    if (mAIData.mUnk2B8 > 0) {
        mUnk64 = mUnk68[4];
        mAIData.mUnk2B8--;
    }
    if (mUnk64 != previous) {
        mAIData.fn_8011BE54();
        mAIData.fn_8011BEB8(0);
        if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8016F4D8(this)) {
            mAIData.mTarget->fn_8016F5EC(this);
        }
        if (mUnk64 != 0) {
            mAIData.mUnk114 = mUnk64->mUnk88;
            mAIData.mUnk118 = mUnk64->mUnk8C;
        } else {
            mAIData.mUnk114 = 1;
            mAIData.mUnk118 = 0;
        }
        mStatus.fn_8012D180();
    }
}

// 0x80154E38
bool CharaTask::fn_80154E38(const CharaTask* other) const {
    if (other != 0 && this == other) {
        return false;
    }
    return Config::instance_->mUnk0CC != 0 || mStatus.fn_80134134(6) != 0 || mStatus.fn_8013A16C(0x200000);
}

// 0x80154EC4
void CharaTask::fn_80154EC4(const atn::Vector3& a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSwatTurn(this, a, b));
}

// 0x801551AC
void CharaTask::fn_801551AC() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCoverSlip(this));
}

// 0x80155494
void CharaTask::StartMountle(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMountle(this, a, 1.0f));
}

// 0x80155790
void CharaTask::fn_80155790(const atn::Vector3& direction) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDive(this, direction));
}

// 0x80155A88
void CharaTask::fn_80155A88(const atn::Vector3& a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlBackStep(this, a, b));
}

// 0x80155D70
bool CharaTask::fn_80155D70() const {
    if (mCtrlMode == 6 && mUnk560 == 2 && mModel.GetMotionFrame(0) <= 30.0f) {
        return true;
    }
    return false;
}

// 0x80155DAC
void CharaTask::fn_80155DAC(int enable) {
    if (mUnk12A7_04 && mUnk12A7_40 == enable) {
        return;
    }
    mUnk12A7_40 = enable | mUnk12AB_04;
    if (mUnk12A7_40) {
        if (mCharaId == 700022) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotion(0, GetUnk484(4), 0.0f, 0, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 0.0f);
            mModel.SetMotionFrame(0, 50.0f);
        } else if (mCharaId == 700023) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotion(0, GetUnk484(4), 0.0f, 0, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 0.0f);
            mModel.SetMotionFrame(0, 34.0f);
        } else {
            if (IsUnkK()) {
                if (mUnk674 >= 0 || GameTask::instance_->GetGlobalFlag(0x25) == 1 ||
                    (GameTask::instance_->GetGlobalFlag(0x25) == 2 && fn_8013539C())) {
                    ChangeArms(1, 0, 0);
                    atn::SE::Play(sSoundNames[4], mPosition, 1.0f, 0, -1);
                }
            }
            if (mUnk674 >= 0) {
                mModel.SetUnk34C(1);
                mModel.SetUnk20(0, 1.0f);
                mModel.SetMotion(0, GetUnk484(4), 0.0f, 1, 0, 0.1f, 1);
                mModel.SetMotionSpeed(0, 1.0f);
            } else {
                mModel.SetUnk34C(1);
                mModel.SetUnk20(0, 1.0f);
                mModel.SetMotion(0, GetUnk484(0), 0.0f, 1, 0, 0.1f, 1);
                mModel.SetMotionSpeed(0, 1.0f);
            }
        }
        atn::EffectManager::instance_->GroupSetFlag(this, 4, 0x20);
    } else {
        if (IsUnkK()) {
            if (GameTask::instance_->GetGlobalFlag(0x25) >= 1) {
                fn_8014EEC4(0);
            } else if (mUnk674 >= 0) {
                ChangeArms(0, 0, 0);
            }
        }
        fn_8023A098(atn::EffectManager::instance_, this, 4, 0x20);
    }
}

// 0x80156120
bool CharaTask::fn_80156120(const CharaTask* other) const {
    bool result = false;
    if (other != 0) {
        atn::Vector3 direction(other->mPosition.x - mPosition.x, 0.0f, other->mPosition.z - mPosition.z);
        direction.fn_800F7FF0();
        if (direction.fn_801A03E8(fn_8014052C()) > 0.707107f) {
            result = true;
        }
    }
    return result;
}

// 0x801561E4
void CharaTask::fn_801561E4(const db::Skill* skill) {
    atn::Vector3 target(GetPosition() + fn_8014052C());
    fn_801562A0(skill, target, 0, 0.0f, 0, 0, 0);
}

// 0x801562A0
void CharaTask::fn_801562A0(const db::Skill* skill, const atn::Vector3& target, int a, float b, int c, int d,
                            const CharaTask* chara) {
    mUnk59D = 0;
    mUnk59C = 0;
    mUnk59F = 0;
    if (skill != 0) {
        SetSkill(skill);
    } else {
        SetSkill(db::GetSkill(200));
    }
    atn::Vector3 direction;
    direction = target - mPosition;
    direction.y = 0.0f;
    float rest = direction.fn_8000D3A4() - 0.9f * b;
    if (direction.GetSquareLength() > 0.0001f) {
        direction.fn_800F7FF0();
    } else {
        direction = fn_8014052C();
    }
    if (mUnk648 != 0) {
        mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
    }
    if (c == 0 && (mUnk12A4_80 || Config::GetInstance()->mPlayer.mUnk1C == 0 || rest < mStatus.mUnkE8.mUnk28)) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAttack(this, direction));
    } else if (a > 0) {
        atn::Vector3 position = mPosition + mUnkC14.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f)) * 5.0f;
        position.y = mPosition.y;
        position = position - mPosition;
        switch (a) {
            case 1:
                if (chara != 0) {
                    position = chara->mPosition - mPosition;
                    position.y = 0.0f;
                }
                SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlJumpAttack(this, target, position));
                break;
            case 2:
                SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlJumpAttack2(this, target, position));
                break;
        }
    } else {
        // Is there a low wall in front that it can jump over?
        atn::Vector3 hit;
        atn::Vector3 start = mPosition;
        atn::Vector3 end = mPosition + direction * 20.0f;
        bool jump = false;
        start.y += 3.0f;
        end.y += 3.0f;
        if (atn::ColliList::GetInstance()->fn_8004ECC0(&hit, start, end, 0x80000000, 0, 0)) {
            start.y += 8.0f;
            end.y += 8.0f;
            if (!atn::ColliList::GetInstance()->fn_8004ECC0(0, start, end, 0x80000000, 0, 0) &&
                GameTask::instance_->mUnk10D8->fn_803CC198(mPosition, direction, this)) {
                jump = true;
            }
        }
        if (jump) {
            atn::Vector3 position = hit;
            position.y = mPosition.y;
            position = position - mPosition;
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlJumpAttack(this, target, position));
        } else {
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDashAttack(this, target));
        }
    }
}

// 0x80157444
void CharaTask::fn_80157444(const db::Skill* skill, const atn::Vector3& target, float distance) {
    mUnk59D = 0;
    mUnk59C = 1;
    mUnk59F = 0;
    if (skill != 0) {
        SetSkill(skill);
    } else {
        SetSkill(db::GetSkill(200));
    }
    if (mUnk648 != 0) {
        mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
    }
    atn::Vector3 direction(target.x - mPosition.x, 0.0f, target.z - mPosition.z);
    if (direction.GetSquareLength() > 0.0001f) {
        direction.fn_800F7FF0();
    } else {
        direction = fn_8014052C();
    }
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAttackNext(this, direction));
}

// 0x8015783C
void CharaTask::fn_8015783C(const db::Skill* skill, const atn::Vector3& target, float distance) {
    mUnk59D = 1;
    mUnk59C = 0;
    mUnk59F = 0;
    if (skill != 0) {
        SetSkill(skill);
    } else {
        SetSkill(db::GetSkill(200));
    }
    if (mUnk648 != 0) {
        mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
    }
    atn::Vector3 direction(target.x - mPosition.x, 0.0f, target.z - mPosition.z);
    if (direction.GetSquareLength() > 0.0001f) {
        direction.fn_800F7FF0();
    } else {
        direction = fn_8014052C();
    }
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMultiAttack(this, direction));
}

// 0x80157C34
void CharaTask::fn_80157C34(const db::Skill* skill, const atn::Vector3& target, float distance) {
    mUnk59D = 1;
    mUnk59C = 0;
    mUnk59F = 0;
    if (skill != 0) {
        SetSkill(skill);
    } else {
        SetSkill(db::GetSkill(200));
    }
    if (mUnk648 != 0) {
        mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
    }
    atn::Vector3 direction(target.x - mPosition.x, 0.0f, target.z - mPosition.z);
    if (direction.GetSquareLength() > 0.0001f) {
        direction.fn_800F7FF0();
    } else {
        direction = fn_8014052C();
    }
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSideWallAttack(this, direction));
}

// 0x8015802C
void CharaTask::fn_8015802C(const db::Skill* skill, CharaTask* target) {
    mUnk59D = 0;
    mUnk59C = 0;
    mUnk59F = 0;
    if (skill != 0) {
        SetSkill(skill);
    } else {
        SetSkill(db::GetSkill(200));
    }
    if (mUnk648 != 0) {
        mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
    }
    target->fn_80161570(70, 0, 0, -1.0f, -1.0f);
    target->fn_8015495C(0, 1, 1, 1);
    target->mActionMode = 0;
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSwapAttack(this, target));
}

// 0x801588A0
void CharaTask::fn_801588A0(const db::Skill* skill, const atn::Vector3& position) {
    if (skill != 0) {
        SetSkill(skill);
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlHighJumpAttack(this, position, 0, 100.0f));
    }
}

// 0x80158BB4
bool CharaTask::fn_80158BB4() {
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 0x8D:
                if (mModel.GetMotionNo(0) == 0x162) {
                    return mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 3.0f;
                }
                return mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0);
            case 11:
                return mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 6.0f;
        }
    }
    return true;
}

// 0x80158CA4
int CharaTask::fn_80158CA4() {
    if (mControl) {
        return mControl->VFunc07();
    }
    return 0;
}

// 0x80158D60
int CharaTask::IsAttackingFrame() const {
    if (mControl) {
        return mControl->VFunc08();
    }
    return 0;
}

// 0x80158E1C
atn::Vector3 CharaTask::fn_80158E1C() {
    if (mControl) {
        return mControl->VFunc04();
    }
    return atn::Vector3(0.0f, 0.0f, 1.0f);
}

// 0x80158EF0
void CharaTask::fn_80158EF0(int time) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAttackSetup(this, time));
}

// Inlined in 0x801591E8, 0x80172EFC and 0x8017380C, descriptive name.
static void StartWallUp(CharaTask* chara, const atn::Vector3& position, const atn::Vector3& direction) {
    chara->mUnk13AC = 0;
    chara->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlWallUp(chara, position, direction));
}

// 0x801591E8
void CharaTask::fn_801591E8(const atn::Vector3& direction) {
    atn::ColliEntry entry;
    atn::Vector3 start(mPosition.x, mPosition.y + 18.0f, mPosition.z);
    atn::Vector3 end = start + direction * mUnk620 * 2.0f;
    if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, 0x80000020, 0, 0)) {
        StartWallUp(this, entry.mUnk04, -entry.mUnk28);
    }
}

// 0x801595BC
void CharaTask::fn_801595BC(const atn::Matrix3x4* node, int a, int motionNo, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCaught(this, node, a, motionNo, b));
}

// 0x801598B4
void CharaTask::fn_801598B4(CharaTask* chaser, int a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseCaught(this, chaser, a, b));
}

// 0x80159BA4
void CharaTask::fn_80159BA4(CharaTask* a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseCatch(this, a));
}

// 0x80159E9C
void CharaTask::fn_80159E9C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseAssist(this));
}

// 0x8015A184
void CharaTask::fn_8015A184() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseFollow(this));
}

// 0x8015A46C
void CharaTask::fn_8015A46C(const atn::Vector3& direction) {
    fn_8015495C(0, 1, 1, 1);
    SetControlMode(mPrevCtrlMode);
    mUnkF1C = 0;
    if (mType == 0 && IsUnkI()) {
        SetDead();
    }
    fn_8015E7A0(direction, -1, 0);
}

// 0x8015AC48
void CharaTask::fn_8015AC48(int motionNo) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRelease(this, motionNo));
}

// 0x8015AF40
void CharaTask::fn_8015AF40(const atn::Matrix3x4* node) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMatHold(this, node));
}

// 0x8015B238
void CharaTask::fn_8015B238() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMatHoldRelease(this));
}

// 0x8015B520
void CharaTask::fn_8015B520() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMatHoldDamage(this));
}

// 0x8015B808
void CharaTask::fn_8015B808(const atn::Vector3& target, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrown(this, target, a));
}

// 0x8015BAF0
void CharaTask::fn_8015BAF0(const atn::Matrix3x4* a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrownAway(this, a, b));
}

// 0x8015BDD8
void CharaTask::fn_8015BDD8(const atn::Matrix3x4* node, const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrownAvoid(this, node, a));
}

// 0x8015C0C0
void CharaTask::fn_8015C0C0(CharaTask* enemy, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThreadCatch(this, enemy, a));
}

// 0x8015C3A8
void CharaTask::fn_8015C3A8(CharaTask* enemy) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThreadDead(this, enemy));
}

// 0x8015C6A0
void CharaTask::fn_8015C6A0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThreadRelease(this));
}

// 0x8015C988
void CharaTask::fn_8015C988(CharaTask* enemy, const db::Skill* skill) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAbsorbedHP(this, enemy, skill));
}

// 0x8015CC70
void CharaTask::fn_8015CC70(const atn::Vector3 a, const atn::Vector3 b, const atn::Vector3 c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCliffhangZanGurg(this, a, b, c));
}

// 0x8015CF98
void CharaTask::fn_8015CF98(const atn::Vector3 a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlEndCliffhangZanGurg(this, a));
}

// 0x8015D2A0
void CharaTask::fn_8015D2A0(const atn::Vector3 a, const atn::Vector3 b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStickZanGurgStand(this, a, b));
}

// 0x8015D5B0
void CharaTask::fn_8015D5B0(const atn::Vector3 a, const atn::Vector3 b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStickZanGurgCliff(this, a, b));
}

// 0x8015D8C0
void CharaTask::fn_8015D8C0(const atn::Vector3& direction, CharaTask* attacker, float b) {
    if (mCharaId != 700023) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuard(this, direction, attacker, b));
    }
}

// 0x8015DBC8
void CharaTask::StartGuarded(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuarded(this, a));
}

// 0x8015DEC0
void CharaTask::fn_8015DEC0(const atn::Vector3& direction) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuardCounter(this, direction));
}

// 0x8015E1B8
void CharaTask::fn_8015E1B8(const atn::Vector3& direction) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAvoid(this, direction));
}

// 0x8015E4B0
void CharaTask::fn_8015E4B0(const atn::Vector3& a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDamage(this, a, b));
    mSkill = 0;
}

// 0x8015E7A0
void CharaTask::fn_8015E7A0(const atn::Vector3& a, int b, int c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlKnockdown(this, a, b, c));
    mSkill = 0;
    if (mUnk12A4_10 && GameTask::instance_ != 0) {
        GameTask::instance_->fn_803750E4(0xB5);
    }
    fn_80164DCC(1);
    if (mUnk1208 != 0) {
        fn_801750FC();
    }
}

// 0x8015EB2C
int CharaTask::fn_8015EB2C() const {
    if (mCtrlMode != 6) {
        return 1;
    }
    if (mUnk12A7_04) {
        if (mUnk12A4_02) {
            return 1;
        }
        return mModel.IsMotionEnd(0);
    }
    chr::ControlBase* control = mControl.get();
    if (control != 0) {
        if (mUnk560 == 0x43) {
            return static_cast<chr::ControlStickSwordSp*>(control)->fn_80196C68();
        }
        if (mUnk560 == 0x17) {
            return static_cast<chr::ControlKnockdown*>(control)->fn_801AE41C();
        }
        if (mUnk560 == 0x3B) {
            return static_cast<chr::ControlFallDead*>(control)->fn_801AF81C();
        }
        if (mUnk560 == 0x8E) {
            return static_cast<chr::ControlDamageLastOne*>(control)->fn_801B0260();
        }
    }
    if (mUnk574.y > -0.01f) {
        return mModel.IsMotionEnd(0);
    }
    return 0;
}

// 0x8015ECC4
void CharaTask::fn_8015ECC4() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGetUp(this));
}

// 0x8015EFAC
void CharaTask::fn_8015EFAC(int a) {
    if (mUnk60->mUnk24 == 2 || mUnk60->mUnk24 == 3) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRevivalSkelton(this, 60));
    } else {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRevival(this, a));
    }
}

// 0x8015F568
void CharaTask::fn_8015F568(const atn::Vector3& position, CharaTask* target, const db::Skill* skill) {
    if (mUnk648 == 0) {
        return;
    }
    if (mUnk12A4_80) {
        int side = fn_80153B44();
        atn::Vector3 newPosition = mPosition;
        if (side == 1) {
            newPosition.x += -5.0f * cosf(mRotation.y);
            newPosition.z += 5.0f * sinf(mRotation.y);
        } else if (side == 2) {
            newPosition.x += 5.0f * cosf(mRotation.y);
            newPosition.z += -5.0f * sinf(mRotation.y);
        } else {
            newPosition += fn_8014052C() * -1.5f;
        }
        newPosition += atn::Vector3(0.0f, 1.0f, 0.0f).fn_8013C394(mUnkC14) * 2.0f;
        atn::Vector3 start = mPosition;
        atn::Vector3 end = newPosition;
        start.y += 5.0f;
        end.y += 5.0f;
        if (!atn::ColliList::GetInstance()->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
            mPosition = newPosition;
        }
        fn_801539E0();
    }
    if (skill == 0) {
        return;
    }
    AiTarget* aiTarget = lbl_8087EE68 != 0 ? lbl_8087EE68->fn_800185B4(this, skill) : 0;
    if (aiTarget != 0 && aiTarget->mType == 0 && aiTarget->mChara != 0) {
        CharaTask* chara = aiTarget->mChara;
        if (!chara->IsUnkJ() && chara->IsUnkD() && !mStatus.fn_8013A16C(0x100) && !mStatus.fn_8013A16C(0x10000)) {
            target = chara;
        } else if (chara == this) {
            target = chara;
        } else if (mAIData.mTarget != 0) {
            target = mAIData.mTarget;
        }
    }
    if (IsUnkS(this)) {
        // Only the test is left in the game.
    }
    mUnkFB8 = 0.0f;
    SetSkill(skill);
    mUnkFBC = skill->mUnkC0;
    if (mType == 2 && mUnk12A5_40 != 1 && mUnk12AA_04 && skill != 0 && (fn_8021A8D0(skill) || fn_8021A918(skill))) {
        mUnkFBC = 30.0f;
    }
    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->fn_805ADCC4(this, mSkill, 0)) {
        if ((mSkill->mUnkAC & 0x40000) != 0x40000) {
            mUnkFBC = 90.0f;
        }
        lbl_8087F9F8->fn_805ADD84(this, mSkill);
    }
    mUnkF60 = mPosition;
    mUnkF7C = target;
    mUnkF6C = position;
    mUnkF78 = mSkill->mUnk58;
    if (mSkill->mUnk02 == 4) {
        mUnkF7C = this;
        mUnkF6C = mPosition;
    }
    if (mUnkFBC <= 0.0f) {
        mPrevSkill = mSkill;
        fn_801603CC(0, 1.0f);
    } else {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                              chr::ControlChant(this, mUnkF7C, mUnkF6C, mUnkF78, (int)mUnkFBC));
    }
}

// 0x80160170
void CharaTask::fn_80160170(const db::Skill* skill, CharaTask* target) {
    if (!IsUnkE()) {
        return;
    }
    if (IsUnkS(this)) {
        AiTarget* aiTarget = lbl_8087EE68 != 0 ? lbl_8087EE68->fn_800185B4(this, skill) : 0;
        if (db::GetPlayerTypeFromCharaId(mCharaId) == 4 && aiTarget != 0) {
            // Only the test is left in the game.
        }
    }
    SetSkill(skill);
    mUnkFBC = skill->mUnkC0;
    mUnkF78 = skill->mUnk58;
    if (fn_8021A888(skill)) {
        mUnkF7C = 0;
    } else {
        mUnkF7C = target;
    }
    if (mSkill->mUnk02 == 4) {
        mUnkF7C = this;
        mUnkF6C = mPosition;
    }
    chr::ControlChant* control = static_cast<chr::ControlChant*>(mControl.get());
    control->SetTime((int)mUnkFBC);
    control->SetTarget(mUnkF7C);
}

// 0x8016034C
void CharaTask::fn_8016034C() {
    fn_8016DA4C();
    StartDropDown(lbl_807C7030);
}

// 0x801603CC
void CharaTask::fn_801603CC(int a, float b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMagic(this, mUnkF7C, mUnkF6C, a, b));
}

// 0x801606DC
void CharaTask::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    if (mUnk60->mUnk24 == 2 || mUnk60->mUnk24 == 3) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppearSkelton(this, a));
    } else if (mUnk60->mUnk24 == 44) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppearCoffin(this, a));
    } else if (mModel.GetMotion(43) != 0) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppear(this, a, b));
    }
}

// 0x80160F54
void CharaTask::StartAppearEnd(int a, float b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppearEnd(this, a, b));
}

// 0x8016125C
void CharaTask::fn_8016125C(const SkillPack* pack, CharaTask* target, int motionNo, const char* node, float frame) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlUseSkill(this, db::GetSkill(pack->mUnk00), target,
        motionNo, node, frame));
}

// 0x80161570
void CharaTask::fn_80161570(int motion, int a, int b, float c, float d) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotion(this, motion, a, b, c, d));
}

// 0x80161880
void CharaTask::fn_80161880(int motionNo, const atn::Matrix3x4* target, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotionTarget(this, motionNo, target, a));
}

// 0x80161B70
void CharaTask::fn_80161B70(int motion, const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotionTransition(this, motion, a));
}

// 0x80161E58
void CharaTask::fn_80161E58() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDuckUnderA(this));
}

// 0x80162140
void CharaTask::fn_80162140(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDuckUnderB(this, a, b));
}

// 0x80162428
void CharaTask::fn_80162428(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDuckJoist(this, a));
}

// 0x80162720
void CharaTask::fn_80162720(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAlleyWay(this, a, b));
}

// 0x80162A08
void CharaTask::fn_80162A08(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLadder(this, a, b));
}

// 0x80162CF0
void CharaTask::fn_80162CF0(const atn::Vector3& a, const atn::Vector3& b, float c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlConstrict(this, a, b, c));
}

// 0x80162FE8
void CharaTask::fn_80162FE8(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlBumpHead(this, a, b));
}

// 0x801632D0
void CharaTask::fn_801632D0(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStepOn(this, a, b));
}

// 0x801635B8
void CharaTask::fn_801635B8(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThroughRope(this, a, b));
}

// 0x801638A0
void CharaTask::fn_801638A0(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCrawling(this, a, b));
}

// 0x80163B88
void CharaTask::fn_80163B88(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDiveIntoWater(this, a, b));
}

// 0x80163E70
void CharaTask::fn_80163E70(CharaTask* beast) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRideBeast(this, beast));
}

// 0x80164168
void CharaTask::fn_80164168(int time, int skillId) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlBoundShade(this, time, skillId, 15));
}

// 0x80164454
void CharaTask::fn_80164454(int skillId, CharaTask* attacker, CharaTask* target) {
    BattleTask* battle = BattleTask::GetInstance();
    if (battle != 0) {
        const db::Skill* skill = skillId > 0 ? db::GetSkill(skillId) : 0;
        BattleTask::GetInstance()->fn_800FD658(attacker, target, skill, battle->GetHitId(), 0, 30);
    }
}

// 0x801644D4
void CharaTask::fn_801644D4(const atn::Vector3 position, CharaTask* target) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlJumpAt(this, position, target));
}

// 0x801647BC
void CharaTask::fn_801647BC() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAttractHateCharge(this));
    if (GameTask::instance_ != 0) {
        if (!GameTask::instance_->GetGlobalFlag(0x135)) {
            GameTask::instance_->SetGlobalFlag(0x135, 1, 0);
        } else if (!GameTask::instance_->GetGlobalFlag(0x136)) {
            GameTask::instance_->SetGlobalFlag(0x136, 1, 0);
        }
    }
}

// 0x80164B00
void CharaTask::fn_80164B00(const AttractHateParam& param) {
    mAttractHateParam = param;
    mAttractHateParam.mUnk10 = GameTask::instance_ != 0 ? GameTask::instance_->mUnk5744 : 0;
    mUnk12A4_10 = 1;
    mUnk12A4_08 = 0;
    BattleTask::instance_->fn_80105F4C(this, &mModel);
    mStatus.mUnk20 = mAttractHateParam.mUnk00;
    mStatus.mUnk24 = mAttractHateParam.mUnk00;
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010337C(0, this);
    }
    if (GameTask::instance_ != 0 && !GameTask::instance_->fn_80375184() &&
        GameTask::instance_->GetGlobalFlag(0xD6) == 1) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        for (; player != 0; player = player->GetNext()) {
            if (player->IsUnkD() && !player->IsUnkJ()) {
                int type = db::GetPlayerTypeFromCharaId(player->mCharaId);
                if (type == 11 || type == 14) {
                    BattleCharaTask::NextActionCommand command(9);
                    command.mUnk08 = 90;
                    player->mNextAction = command;
                }
            }
        }
    }
}

// 0x80164D24
void CharaTask::fn_80164D24() {
    if (!mUnk12A4_10) {
        return;
    }
    float step = atn::RenderConfig::instance_->mFrameStep;
    if (mAttractHateParam.mUnk0C > 0.0f) {
        mAttractHateParam.mUnk0C -= step;
        if (mAttractHateParam.mUnk0C <= 0.0f) {
            mAttackedMax = Config::instance_->mPlayer.mHateAttackedNum;
        }
    }
    if (mAttractHateParam.mUnk04 > 0.0f) {
        mAttractHateParam.mUnk04 -= step;
        return;
    }
    if (mAttractHateParam.mUnk08 > 0.0f) {
        mAttractHateParam.mUnk08 -= step;
    }
    if (mAttractHateParam.mUnk08 <= 0.0f && Config::instance_->mAttractHate.mTimeReset != 0) {
        mStatus.mUnk20 = 0.0f;
        fn_80164DCC(1);
    }
}

// 0x80164DCC
void CharaTask::fn_80164DCC(int a) {
    if (!mUnk12A4_10 && !(mCtrlMode == 6 && mUnk560 == 0x2E)) {
        return;
    }
    if (mCtrlMode == 6 && mUnk560 == 0x2E) {
        fn_8016EB48(0, 0, 0);
    }
    mUnk12A4_10 = 0;
    mUnk12A4_08 = 0;
    mStatus.mUnk20 = 0.0f;
    mStatus.mUnk24 = 0.0f;
    mStatus.mUnk42C = 0.0f;
    mAttractHateParam.mUnk00 = 0.0f;
    mAttractHateParam.mUnk04 = 0.0f;
    mAttractHateParam.mUnk08 = 0.0f;
    mAttractHateParam.mUnk0C = 0.0f;
    mAttackedMax = 1;
    BattleTask::instance_->fn_8010607C(this);
    BattleTask::instance_->fn_80105F3C(this);
    if (a) {
        BattleTask::instance_->fn_8010608C(this, &mModel);
        atn::SE::Play(sSoundNames[2], mPosition, 1.0f, 0, -1);
    }
    BattleTask::instance_->fn_8010652C(this);
}

// 0x80164EF4
int CharaTask::fn_80164EF4() const {
    if (mUnk12A4_10) {
        return (int)mAttractHateParam.mUnk08 - fn_80210220(Config::instance_->mAttractHate.mParamIndex)->mUnk4C;
    }
    return 0;
}

// 0x80164F54
void CharaTask::fn_80164F54(int time) {
    if (!mUnk12AB_10 && ((mCtrlMode == 6 && mUnk560 == 0x2F) || mCtrlMode == 2) && mModel.GetMotionNo(0) != 0x1ED) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDetect(this, time));
    }
}

// 0x80165284
void CharaTask::fn_80165284(CharaTask* chara) {
    bool a = false;
    bool b = false;
    if (mCtrlMode == 2) {
        a = true;
    } else if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 0x15:
                break;
            case 0x02:
            case 0x04:
            case 0x0C:
            case 0x14:
            case 0x16:
            case 0x1F:
            case 0x2F:
            case 0x61:
            case 0x62:
            case 0x63:
                a = true;
                break;
        }
    }
    if (mUnk12A5_40 == 1 || (mUnk54C & 0x2000000) == 0x2000000 || mUnk12A7_08) {
        a = false;
    }
    if (mUnk138A > 0) {
        a = false;
    }
    if (a && chara != 0) {
        b = chara->mUnk12A4_10;
        if (mModel.GetMotion(0x1ED) == 0) {
            b = false;
        }
        if (mAIData.mUnkB4 > 0 && chara->mAIData.mUnkB4 > 0 && mAIData.mUnkB4 != chara->mAIData.mUnkB4) {
            b = false;
        }
    }
    if (a && b) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDetectHateAtt(this));
    }
}

// 0x801656A4
void CharaTask::fn_801656A4(int time) {
    if (mUnk60->mUnk24 == 24) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLookAroundEgg(this, 90));
    } else {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLookAround(this, time));
    }
}

// 0x80165C5C
void CharaTask::fn_80165C5C(int skillId, const atn::Vector3& a, const atn::Vector3& b) {
    if (skillId >= 0) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlShoot(this, skillId, a, b));
    }
}

// 0x80165F54
void CharaTask::fn_80165F54(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlClimbDeck(this, a));
}

// 0x8016624C
void CharaTask::fn_8016624C(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnStone(this, a));
}

// 0x80166544
void CharaTask::fn_80166544() {
    if (mActionMode == 3) {
        mActionMode = 0;
        SetControlMode(mPrevCtrlMode);
    }
    mStatus.ClearCondition(0x40);
    mUnkF94 = -1;
}

// 0x80166760
void CharaTask::fn_80166760() {
    mUnkF94 = mUnkF98;
}

// 0x8016676C
void CharaTask::fn_8016676C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnParalyzed(this));
}

// 0x80166A54
void CharaTask::fn_80166A54() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestoreParalyzed(this));
}

// 0x80166D3C
void CharaTask::fn_80166D3C(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnBetray(this, a, 0));
}

// 0x80167038
void CharaTask::fn_80167038() {
    mStatus.ClearCondition(0x100);
    BattleTask::instance_->fn_80107850(&mModel);
    if (mType != 2) {
        mUnkF18 = mUnkF14;
        mUnkF14 = 0;
    } else {
        mUnkF18 = mUnkF14;
        mUnkF14 = 1;
    }
    fn_8015495C(0, 1, 1, 1);
    mAIData.mTarget = 0;
    if (mType == 0) {
        mCtrlMode = 1;
        mPrevCtrlMode = 1;
    }
    atn::SE::Play("SE_BTCOM_076", mPosition, 1.0f, 0, -1);
}

// 0x80167344
void CharaTask::fn_80167344(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnBetray(this, a, 1));
}

// 0x80167640
void CharaTask::fn_80167640() {
    mStatus.ClearCondition(0x10000);
    BattleTask::instance_->fn_80107B20(&mModel);
    if (mType != 2) {
        mUnkF18 = mUnkF14;
        mUnkF14 = 0;
    } else {
        mUnkF18 = mUnkF14;
        mUnkF14 = 1;
    }
    fn_8015495C(0, 1, 1, 1);
    mAIData.mTarget = 0;
    if (mType == 0) {
        mCtrlMode = 1;
        mPrevCtrlMode = 1;
    }
    atn::SE::Play("SE_BTCOM_076", mPosition, 1.0f, 0, -1);
}

// 0x8016794C
void CharaTask::fn_8016794C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnSleep(this));
}

// 0x80167C34
void CharaTask::fn_80167C34() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestoreSleep(this));
}

// 0x80167F1C
void CharaTask::fn_80167F1C() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107908(&mModel, &mModel);
    }
    if (mType == 0) {
        mUnk12A5_10 = 1;
        atn::RenderConfig::ColorMatrix param = atn::RenderConfig::instance_->mColorMatrix;
        mUnk12A5_08 = param.mEnabled;
        param.mEnabled = 1;
        param.mUnk48 = 1;
        param.mUnk4C = 0.0f;
        atn::RenderConfig::instance_->mColorMatrix = param;
    }
}

// 0x80168048
void CharaTask::fn_80168048() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801079B0(&mModel);
    }
    if (mUnk12A5_10 && mType == 0) {
        mUnk12A5_10 = 0;
        atn::RenderConfig::ColorMatrix param = atn::RenderConfig::instance_->mColorMatrix;
        param.mEnabled = mUnk12A5_08;
        param.mUnk48 = 0;
        param.mUnk4C = 0.0f;
        atn::RenderConfig::instance_->mColorMatrix = param;
    }
}

// 0x80168170
void CharaTask::fn_80168170() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107E68(&mModel, &mModel);
    }
}

// 0x80168190
void CharaTask::fn_80168190() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107F10(&mModel);
    }
}

// 0x801681B0
void CharaTask::fn_801681B0(const atn::Vector3& direction, int a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnPiyo(this, direction, a, b));
}

// 0x801684A0
void CharaTask::fn_801684A0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestorePiyo(this));
}

// 0x80168788
void CharaTask::fn_80168788() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107B30(&mModel, &mModel);
        BattleTask::instance_->fn_80107274(this);
    }
}

// 0x801687D8
void CharaTask::fn_801687D8() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107BD8(&mModel);
        BattleTask::instance_->fn_80107380(this);
    }
}

// 0x80168824
void CharaTask::fn_80168824(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnPsycho(this, a));
}

// 0x80168B1C
void CharaTask::fn_80168B1C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestorePsycho(this));
}

// 0x80168E04
void CharaTask::fn_80168E04() {
    BattleTask* battle = BattleTask::instance_;
    if (battle != 0) {
        battle->fn_80107CEC(&mModel, &mModel, GetConditionEffScale());
    }
}

// 0x80168E60
void CharaTask::fn_80168E60() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107D94(&mModel);
    }
}

// 0x80168E80
void CharaTask::fn_80168E80() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801079C0(&mModel, &mModel);
    }
}

// 0x80168EA0
void CharaTask::fn_80168EA0() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107A68(&mModel);
    }
}

// 0x80168EC0
void CharaTask::fn_80168EC0() {
    BattleTask* battle = BattleTask::instance_;
    if (battle != 0) {
        atn::Vector3 offset = GetConditionEffOffset();
        battle->fn_80107DA4(&mModel, &mModel, offset, GetConditionEffScale());
    }
}

// 0x80168F3C
void CharaTask::fn_80168F3C() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107E58(&mModel);
    }
}

// 0x80168F5C
void CharaTask::fn_80168F5C() {
    mStatus.CalcNakedParam();
    mStatus.CalcBaseParam();
}

// 0x80168F94
void CharaTask::fn_80168F94() {
    mStatus.CalcNakedParam();
    mStatus.CalcBaseParam();
}

// 0x80168FCC
void CharaTask::StartBombDead() {
    atn::Vector3 direction(0.0f, 0.0f, -0.001f);
    direction.fn_80011410(atn::RotMatrixY(mRotation.y));
    SetDead();
    fn_8015E7A0(direction, -1, 0);
}

// 0x8016939C
void CharaTask::fn_8016939C(int a, int flags, float b) {
    fn_8016DA4C();
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCliffhang(this, a, flags, b));
}

// 0x801696E0
void CharaTask::fn_801696E0() {
    if (mCtrlMode == 6 && mUnk560 == 0x3A) {
        SetControlMode(mPrevCtrlMode);
    }
}

// 0x801698E4
void CharaTask::fn_801698E4(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlFallDead(this, a));
    mUnk12A5_01 = 0;
    if (mType == 2 && !fn_8013C404(0x400)) {
        static_cast<BattleCharaTask*>(this)->fn_800EE360();
    }
}

// 0x80169C0C
void CharaTask::StartDropDown(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDropDown(this, a));
}

// 0x80169F04
void CharaTask::fn_80169F04(const atn::Vector3& position, float angle) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkCoffinOpening(this, position, angle));
}

// 0x8016A20C
void CharaTask::fn_8016A20C(const atn::Vector3& position, float angle, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkCoffinOpen(this, position, angle, a));
}

// 0x8016A504
void CharaTask::fn_8016A504(const atn::Vector3& position, const atn::Vector3& rotation) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkCoffinGetUp(this, position, rotation));
}

// 0x8016A7EC
bool CharaTask::fn_8016A7EC() const {
    if (mCtrlMode == 6 && mUnk560 == 0x5D) {
        return false;
    }
    return true;
}

// 0x8016A814
void CharaTask::fn_8016A814(float damage) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkTrapBat(this, damage));
}

// 0x8016AB0C
void CharaTask::fn_8016AB0C(GimmickCommon* gimmick, Np131LivingArmor* armor) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkBreakArmor(this, gimmick, armor));
}

// 0x8016ADF4
bool CharaTask::fn_8016ADF4(const CharaTask* other) const {
    if (IsUnkF() || fn_8016F368(other->mType)) {
        return false;
    }
    if (lbl_8087F610 != 0) {
        return false;
    }
    if (mModel.GetMotion(70) == 0) {
        return false;
    }
    if (mUnk12A4_80) {
        return false;
    }
    if (IsUnkI()) {
        return false;
    }
    if (mStatus.mUnkE8.fn_801404E0(0x80)) {
        return false;
    }
    if (mUnk12A5_40 == 1) {
        return false;
    }
    if (mCtrlMode == 6 && mUnk560 != 0x14 && mUnk560 != 0x15 && mUnk560 != 0x16 && mUnk560 != 4) {
        return false;
    }
    atn::Vector3 direction = other->mPosition - mPosition;
    if (fabsf(direction.y) > 3.0f) {
        return false;
    }
    return !(direction.fn_801A03E8(fn_8014052C()) < 0.5f);
}

// The character in front of owner that can change places with it. Inlined in 0x8016AFE8, the name is descriptive.
static CharaTask* FindSwapTarget(const CharaTask* owner, const atn::Vector3& direction) {
    atn::ColliEntry entry;
    atn::Vector3 start = owner->mPosition;
    start.y += 5.0f;
    atn::Vector3 end = start + direction * 20.0f;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x20, &owner->mColliCapsule, 0) && entry.mOwner != 0 &&
        (entry.mOwner->GetFlags() & 2) == 2) {
        CharaTask* chara = static_cast<CharaTask*>(entry.mOwner->GetOwner());
        if (chara->fn_8016ADF4(owner)) {
            return chara;
        }
    }
    return 0;
}

// 0x8016AFE8
bool CharaTask::fn_8016AFE8(const atn::Vector3& direction) {
    CharaTask* chara = FindSwapTarget(this, direction);
    if (chara == 0) {
        return false;
    }
    chara->fn_80161570(70, 0, 0, -1.0f, -1.0f);
    chara->fn_8015495C(0, 1, 1, 1);
    chara->mActionMode = 0;
    mUnkFC0 = chara;
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSwapPos(this, direction));
    return true;
}

// 0x8016B8D4
void CharaTask::fn_8016B8D4(const atn::Vector3& direction, int a, int b, int c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlPushedDown(this, direction, a, b, c));
}

// 0x8016BBCC
void CharaTask::fn_8016BBCC(const atn::Vector3& direction, int time, int motionNo) {
    if (mModel.GetMotion(0x52) != 0 && mUnk139C == 0) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOttotto(this, direction, time, motionNo));
    }
}

// 0x8016BEDC
void CharaTask::fn_8016BEDC(CharaTask* enemy, atn::Vector3 offset) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrust(this, enemy, offset, 1));
}

// 0x8016C1E0
void CharaTask::fn_8016C1E0(CharaTask* enemy) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrustForCrab(this, enemy));
}

// 0x8016C4D8
void CharaTask::fn_8016C4D8(Em302Kraken* kraken, const atn::Vector3 position) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrustForKraken(this, kraken, position));
}

// 0x8016C7D8
void CharaTask::fn_8016C7D8(CharaTask* enemy) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStickByQuark(this, static_cast<EnemyQuarkStand*>(enemy)));
}

// 0x8016CAD0
void CharaTask::fn_8016CAD0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAbsorbed(this));
}

// 0x8016CDB8
void CharaTask::fn_8016CDB8(int time, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStagger(this, time, a));
}

// 0x8016D0A0
void CharaTask::fn_8016D0A0(int a) {
    fn_801750FC();
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSlip(this, a));
}

// 0x8016D3F8
bool CharaTask::fn_8016D3F8() const {
    return mCtrlMode == 6 && (mUnk560 == 0x63 || (mUnk560 == 0x27 && mModel.GetMotionNo(0) == 0x8E));
}

// 0x8016D454
void CharaTask::fn_8016D454(float a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlTurnQuadruped(this, a));
}

// 0x8016D74C
void CharaTask::StartCharge(const db::Skill* skill, int a, const atn::Vector3* b) {
    if (skill != 0) {
        mPrevSkill = mSkill;
        mSkill = skill;
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCharge(this, a, b, 0));
    }
}

// 0x8016DA4C
void CharaTask::fn_8016DA4C() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801059F8(this);
        BattleTask::instance_->fn_80105B3C(this);
    }
    mUnk12AA_01 = 0;
    mUnkFB8 = 0.0f;
    mUnkFBC = 0.0f;
}

// 0x8016DAB0
int CharaTask::fn_8016DAB0() const {
    int time = 0;
    if (IsUnkE() && mSkill != 0) {
        time = (int)(mUnkFBC - mUnkFB8) > 0 ? (int)(mUnkFBC - mUnkFB8) : 0;
        if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
            if (lbl_8087F9F8->fn_805ADCC4(this, mSkill, 1) && (mSkill->mUnkAC & 0x40000) != 0x40000) {
                time = time > 89 ? 89 : time;
            }
            time = time / 30 * 30 + 15;
        }
    } else if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
        const db::Skill* skill = lbl_8087F9F8->fn_805ADD40(this);
        if (skill != 0) {
            time = 75;
            if ((skill->mUnkAC & 0x40000) == 0x40000) {
                time = skill->mUnkC0 - 15;
            }
        }
    }
    return time;
}

// 0x8016DC14
void CharaTask::fn_8016DC14(CharaTask* chara, int silent) {
    if (mUnkFC4 != chara) {
        mUnkFC4 = chara;
        if (GameUI::instance_ != 0) {
            GameUI::instance_->fn_803E6BB4(chara);
            if (!silent) {
                if (chara != 0) {
                    atn::SE::Play(sSoundNames[8], 1.0f, 0, -1);
                } else {
                    atn::SE::Play(sSoundNames[9], 1.0f, 0, -1);
                }
            }
        }
    }
}

// 0x8016DCD4
bool CharaTask::fn_8016DCD4() const {
    if (!IsUnkD()) {
        return false;
    }
    if (mStatus.fn_8013A16C(0x40) && mUnkF94 == 0) {
        return false;
    }
    if (mCtrlMode == 6 && mUnk560 >= 0x11 && mUnk560 <= 0x13) {
        return false;
    }
    return true;
}

// 0x8016DDB0
bool CharaTask::fn_8016DDB0(int a) const {
    if (!a && !fn_8016DCD4()) {
        return false;
    }
    if (mUnk12A7_40 || mUnk1208 != 0 || mUnk12A7_08 || mUnkF54 != 0 || mUnk139C != 0) {
        return false;
    }
    if (mType == 0) {
        if (mCtrlMode != 1) {
            return false;
        }
    } else if (mCtrlMode != 2 || mAIData.mUnk2B4 > 0) {
        return false;
    }
    if (mUnk12AA_02) {
        return false;
    }
    return true;
}

// 0x8016DF3C
void CharaTask::fn_8016DF3C(int type) {
    if (mType != type) {
        if (mType == 0) {
            if (mCtrlMode == 1) {
                mCtrlMode = 2;
            }
            if (mPrevCtrlMode == 1) {
                mPrevCtrlMode = 2;
            }
            fn_8015495C(0, 1, 1, 1);
        } else if (type == 0) {
            if (mCtrlMode == 2) {
                mCtrlMode = 1;
            }
            if (mPrevCtrlMode == 2) {
                mPrevCtrlMode = 1;
            }
            fn_8015495C(0, 1, 1, 1);
        }
        mUnk4C = mType;
        mType = type;
    }
}

// 0x8016E484
bool CharaTask::fn_8016E484() const {
    int type = db::GetPlayerTypeFromCharaId(mCharaId);
    return 0 <= type && type < 7;
}

// 0x8016E4C4
void CharaTask::fn_8016E4C4(int visible) {
    if (visible) {
        mUnk54C &= ~8;
        PlayModelEfp();
    } else {
        mUnk54C |= 8;
        StopModelEfp(0);
    }
    if (visible) {
        if (mUnk648 != 0 && mUnk648->fn_80044C50(this)) {
            mUnk648->fn_80044CCC();
        }
    } else {
        if (mUnk648 != 0) {
            mUnk648->fn_80044E0C(1);
        }
        if (mUnk64C != 0) {
            mUnk64C->fn_80044E0C(1);
        }
        Unk680** a = mUnk680.begin();
        for (unsigned int i = 0; i < 8; i++, a++) {
            if (*a != 0) {
                (*a)->fn_8056639C(0);
            }
        }
        if (mUnk12A9_04) {
            mUnk12A9_04 = 0;
            BattleTask::instance_->fn_80107CA8(this, 0);
        }
    }
}

// 0x8016E5F0
void CharaTask::fn_8016E5F0(int visible) {
    if (visible) {
        mUnk54C &= ~8;
        PlayModelEfp();
    } else {
        mUnk54C |= 8;
        StopModelEfp(0);
        fn_8016E71C(visible, 1);
    }
}

// 0x8016E71C
void CharaTask::fn_8016E71C(int visible, int a) {
    if (visible) {
        if (mUnk648 != 0 && mUnk648->fn_80044C50(this)) {
            mUnk648->fn_80044CCC();
        }
    } else {
        if (mUnk648 != 0) {
            mUnk648->fn_80044E0C(a);
        }
        if (mUnk64C != 0) {
            mUnk64C->fn_80044E0C(a);
        }
        fn_8016E800(0);
        if (mUnk12A9_04) {
            mUnk12A9_04 = 0;
            BattleTask::instance_->fn_80107CA8(this, 0);
        }
    }
}

// 0x8016E800
void CharaTask::fn_8016E800(int a) {
    Unk680** p = mUnk680.begin();
    for (unsigned int i = 0; i < 8; i++, p++) {
        if (*p != 0) {
            (*p)->fn_8056639C(a);
        }
    }
}

// 0x8016E864
float CharaTask::fn_8016E864() const {
    float speed = 1.0f;
    if (mStatus.fn_8013A16C(0x40)) {
        speed *= 0.3f > 1.0f - (1.0f - (float)mUnkF94 / mUnkF98) ? 0.3f : 1.0f - (1.0f - (float)mUnkF94 / mUnkF98);
    }
    if (mStatus.fn_8013A16C(0x8000)) {
        speed *= 0.5f;
    }
    speed *= mStatus.fn_8012DB04();
    if ((mStatus.mUnk14 & 0x2000) == 0x2000) {
        speed *= BattleTask::instance_->fn_8010CA34();
    }
    return speed;
}

// 0x8016E970
void CharaTask::SetControlMode(int mode) {
    if (mCtrlMode != mode) {
        if (mCtrlMode != 6 && mCtrlMode != 8) {
            mPrevCtrlMode = mCtrlMode;
        }
        if (mCtrlMode == 6) {
            SetProgramControl(0);
        }
    }
    mCtrlMode = mode;
}

// 0x8016EB48
void CharaTask::fn_8016EB48(int a, int b, int c) {
    SetProgramControl(0);
    if (mType == 0 && !mStatus.fn_8013A16C(0x100) && !mStatus.fn_8013A16C(0x10000)) {
        SetControlMode(1);
    } else {
        SetControlMode(2);
    }
    if (!a && GetUnk12A4_80()) {
        fn_801539E0();
    }
    if (!b && GetUnk12A7_20()) {
        SetUnk12A7_20(0);
    }
    if (!c) {
        fn_8016DA4C();
    }
}

// 0x8016F368
bool CharaTask::fn_8016F368(int type) const {
    return mType == type || (mType == 0 && type == 3) || (mType == 3 && type == 0);
}

// 0x8016F3D0
int CharaTask::fn_8016F3D0(const CharaTask* other, int a) const {
    if (a && this != other) {
        if (lbl_8087F610 != 0 && lbl_8087F610->mMode540 == 0) {
            return 0;
        }
        if (mStatus.fn_8013A16C(2) || other->mStatus.fn_8013A16C(2) || Config::instance_->mUnk0CC != 0) {
            return 0;
        }
    }
    if (a && mUnkF14 >= 0 && other->mUnkF14 >= 0) {
        return mUnkF14 == other->mUnkF14;
    }
    return fn_8016F368(other->mType);
}

// 0x8016F4D8
bool CharaTask::fn_8016F4D8(const CharaTask* chara) const {
    for (int i = 0; i < GetAttackedMax(); i++) {
        if (mUnkFE8[i] == chara) {
            return true;
        }
    }
    return false;
}

// 0x8016F530
bool CharaTask::fn_8016F530(CharaTask* chara) {
    if (fn_8016F4D8(chara)) {
        return true;
    }
    for (int i = 0; i < GetAttackedMax(); i++) {
        if (mUnkFE8[i] == 0) {
            mUnkFE8[i] = chara;
            return true;
        }
    }
    return false;
}

// 0x8016F5EC
bool CharaTask::fn_8016F5EC(const CharaTask* chara) {
    for (int i = 0; i < 16; i++) {
        if (mUnkFE8[i] == chara) {
            mUnkFE8[i] = 0;
            return true;
        }
    }
    return false;
}

// 0x8016F634
void CharaTask::fn_8016F634() {
    for (int i = 0; i < 16; i++) {
        mUnkFE8[i] = 0;
    }
}

// 0x8016F67C
bool CharaTask::fn_8016F67C() {
    atn::Vector3 hit;
    atn::Vector3 direction = fn_8014052C();
    direction *= 2.0f + mUnk620;
    atn::Vector3 start = mPosition;
    atn::Vector3 end = mPosition + direction;
    start.y += 3.0f;
    end.y += 3.0f;
    if (lbl_8087EE98->fn_8004ECC0(&hit, start, end, 0x80000000, 0, 0)) {
        start = mPosition;
        end = mPosition + direction;
        start.y += 10.0f;
        end.y += 10.0f;
        if (!lbl_8087EE98->fn_8004ECC0(&hit, start, end, 0x80000000, 0, 0)) {
            return true;
        }
    }
    return false;
}

// 0x8016F824
void CharaTask::fn_8016F824(int id, int flags) {
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene != 0) {
        if (id > 0) {
            mPointMove.fn_80128508(scene->fn_803C17FC(id), mPosition, flags);
            if (mPointMove.fn_801255C8()) {
                fn_801718F8();
                return;
            }
        }
        if (atn::ErrorMessage::instance_ != 0) {
            char text[256];
            sprintf(text, "error: invalid pointmove chara[%d:%s] -> movepoint[%d]\n", mUnk58, GetCharaIdName(), id);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
}

// 0x8016FDCC
void CharaTask::fn_8016FDCC(int id, int flags) {
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene != 0) {
        if (id > 0) {
            int no = scene->fn_803C1840(id);
            if (mUnk12A4_80 && (mUnkC38 == no || mUnkC3C == no)) {
                return;
            }
            mPointMove.fn_801286F0(no, mPosition, flags);
            if (mPointMove.fn_801255C8()) {
                fn_801718F8();
                return;
            }
        }
        if (atn::ErrorMessage::instance_ != 0) {
            char text[256];
            sprintf(text, "error: invalid pointmove chara[%d:%s] -> hidepoint[%d]\n", mUnk58, GetCharaIdName(), id);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
}

// 0x8017039C
void CharaTask::fn_8017039C(int id, int flags) {
    if (mUnk13FC != 0) {
        mUnk13FC->fn_8017039C(id, flags);
        return;
    }
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene != 0) {
        if (id > 0) {
            mPointMove.fn_80128818(id, mPosition, flags);
            if (mPointMove.fn_801255C8()) {
                fn_801718F8();
                return;
            }
        }
        if (atn::ErrorMessage::instance_ != 0) {
            char text[256];
            sprintf(text, "error: invalid pointmove chara[%d:%s] -> warppoint[%d]\n", mUnk58, GetCharaIdName(), id);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
}

// 0x80170A20
void CharaTask::fn_80170A20(CharaTask* target, float distance, int flags) {
    mPointMove.fn_80128930(target, mPosition, flags);
    if (distance >= 1.0f) {
        mPointMove.mUnk28 = distance;
    }
    if (mPointMove.fn_801255C8()) {
        fn_801718F8();
    }
}

// 0x80170F20
void CharaTask::fn_80170F20(const atn::Vector3& target, int flags, float a, float distance) {
    mPointMove.fn_80128A30(target, mPosition, flags, a);
    if (distance >= 1.0f) {
        mPointMove.mUnk28 = distance;
    }
    if (mPointMove.fn_801255C8()) {
        fn_801718F8();
    }
}

// 0x80171420
void CharaTask::fn_80171420(CharaTask* target, int flags, float distance) {
    mPointMove.fn_80128B20(target, mPosition, flags, distance);
    if (mPointMove.fn_801255C8()) {
        fn_801718F8();
    }
}

// 0x801718F8
void CharaTask::fn_801718F8() {
    fn_8015495C(0, 1, 1, 1);
    mAIData.fn_8011C044(0);
    lbl_8087EE68->fn_80017064(this);
    SetControlMode(7);
    if (mUnk1208 != 0) {
        fn_801750FC();
    }
}

// 0x80171DB0
void CharaTask::fn_80171DB0() {
    if (mPointMove.mUnk2C == 0 && mPointMove.fn_80127EF4()) {
        fn_8015495C(0, 0, 1, 1);
        mAIData.fn_8011C044(0);
        lbl_8087EE68->fn_80017064(this);
        GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
        if (scene != 0) {
            scene->mEventScript->fn_803AB37C(this);
        }
    }
}

// 0x80171F3C
int CharaTask::fn_80171F3C(const atn::Vector3& position, const atn::Vector3& direction) {
    if (GameTask::instance_ == 0) {
        return 0;
    }
    if (IsUnkI()) {
        return 0;
    }
    if (IsUnkF()) {
        if (mUnkC54 == 0) {
            return 0;
        }
        if ((mColliCapsule.GetFlags() & 1) != 1) {
            return 0;
        }
        if (!mAIData.mUnkE0_8000 && mUnk80 % 4 == lbl_8087EE68->GetUnk90()) {
            return 0;
        }
    }
    if (IsPlayer()) {
        if (direction.GetSquareLength() < 0.002f) {
            return 0;
        }
    } else if (IsUnkG()) {
        if (direction.GetSquareLength() < 0.02f) {
            return 0;
        }
    } else {
        if (direction.GetSquareLength() < 0.1f) {
            return 0;
        }
    }
    return GameTask::instance_->fn_8036DBC0(position, direction, this);
}

// 0x801720AC
bool CharaTask::fn_801720AC(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (!(mUnk12A7_20 || mUnk12A7_10)) {
        return false;
    }
    if (mUnk1208 != 0 || mUnk139C != 0) {
        return false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    if (forward.GetSquareLength() < 0.1f) {
        return false;
    }
    forward.fn_800F7FF0();
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 10.0f;
    end.y += 10.0f;
    end += forward * (3.0f + mUnk620);
    atn::ColliEntry entry;
    if (!lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
        start = position;
        end = position;
        start.y += 5.0f;
        end.y += 5.0f;
        end += forward * (3.0f + mUnk620);
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) &&
            GameTask::instance_->GetScene()->fn_803CC198(position, forward, this)) {
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuardMountle(this, forward));
            return true;
        }
    }
    return fn_801725EC(position, direction, 0);
}

// 0x801725EC
bool CharaTask::fn_801725EC(const atn::Vector3& position, const atn::Vector3& direction, CharaTask** result) {
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    float length = forward.fn_8000D3A4();
    if (length < 0.1f) {
        return false;
    }
    forward.fn_800F7FF0();
    if (mType != 0 && forward.fn_801A03E8(fn_8014052C()) < 0.2f) {
        return false;
    }
    if (mModel.GetMotion(65) == 0) {
        return false;
    }
    if (mUnk12A7_08) {
        return false;
    }
    if (lbl_8087F610 != 0) {
        return false;
    }
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 5.0f;
    end.y += 5.0f;
    end += forward * (3.0f + mUnk620);
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0, &mColliCapsule, 0) && entry.mOwner != 0 &&
        (entry.mOwner->GetFlags() & 2) == 2) {
        CharaTask* chara = static_cast<CharaTask*>(entry.mOwner->GetOwner());
        if (!chara->fn_8016F368(mType)) {
            return false;
        }
        if (chara->mCtrlMode == 1) {
            if (!chara->mUnk12A7_40) {
                return false;
            }
        } else if (chara->mCtrlMode == 7) {
            if (chara->GetType() == 0) {
                return false;
            }
        } else if (chara->mCtrlMode != 2) {
            return false;
        }
        if (chara->mUnk12A4_80 || chara->GetUnk12A7_08()) {
            return false;
        }
        if (chara->mModel.GetMotion(mUnk484[4]) == 0) {
            return false;
        }
        atn::Vector3 move(chara->mUnk574.x, 0.0f, chara->mUnk574.y);
        if (move.fn_8000D3A4() > 0.5f * length && forward.fn_801A03E8(move.GetNormalize()) > 0.7f) {
            return false;
        }
        if (fabsf(chara->mPosition.y - mPosition.y) > 6.0f) {
            return false;
        }
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuardMountle(this, forward));
        chara->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStool(chara));
        if (result != 0) {
            *result = chara;
        }
        return true;
    }
    return false;
}

// 0x80172EFC
bool CharaTask::fn_80172EFC(const atn::Vector3& position, const atn::Vector3& direction) {
    if (fn_8017380C(position, direction)) {
        mUnk13AC = 0;
        return true;
    }
    bool enable = true;
    if (mType != 0) {
        enable = false;
    }
    if (enable && (mCtrlMode == 6 || mCtrlMode == 8)) {
        enable = false;
    }
    if (enable && !mStatus.fn_801346C8(16, 0) && !(lbl_8087F610 != 0 && mStatus.fn_80134208())) {
        enable = false;
    }
    if (enable && (!fn_8016DCD4() || mUnk1208 != 0 || mUnk139C != 0)) {
        enable = false;
    }
    if (enable && (GameTask::instance_ == 0 || !GameTask::instance_->fn_80375184())) {
        enable = false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    if (enable) {
        if (mUnk570 < 1.2f * atn::RenderConfig::instance_->GetFrameStep()) {
            enable = false;
        } else {
            forward.fn_800F7FF0();
            if (forward.fn_801A03E8(fn_8014052C()) < 0.8660254f) {
                enable = false;
            }
        }
    }
    int limit = 12;
    if (GameTask::instance_ != 0) {
        int flag = GameTask::instance_->GetGlobalFlag(0x120);
        if (flag == 1) {
            limit = 4;
        } else if (flag == 2) {
            limit = 24;
        }
    }
    if (!enable) {
        mUnk13AC = 0;
        return false;
    }
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 10.0f;
    end.y += 10.0f;
    end += forward * (5.0f + (3.0f + mUnk620));
    atn::ColliEntry entry;
    unsigned int mask = 0x80000020;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, 0)) {
        mUnk13AC++;
        if (mUnk13AC > limit && GameTask::instance_->GetScene()->fn_803CC3BC(position, forward, this) &&
            entry.mUnk28.fn_801A03E8(-forward) > 0.8660254f) {
            atn::Vector3 wallPosition = entry.mUnk04;
            atn::Vector3 normal = entry.mUnk28;
            bool corner = false;
            for (int i = 0; i < 2; i++) {
                atn::Vector3 side = forward.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
                side.fn_80011410(atn::RotMatrix(forward, (float)M_PI * i));
                side *= 3.0f;
                start = position;
                end = position;
                start.y += 10.0f;
                end.y += 10.0f;
                end += forward * (3.0f + mUnk620);
                if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, 0) &&
                    entry.mUnk28.fn_801A03E8(normal) < 0.25881904f) {
                    corner = true;
                    break;
                }
            }
            if (!corner) {
                wallPosition.y += 8.0f;
                StartWallUp(this, wallPosition, forward);
            }
        }
        return true;
    }
    mUnk13AC = 0;
    return false;
}

// 0x8017380C
bool CharaTask::fn_8017380C(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (mUnk1208 != 0 || mUnk139C != 0) {
        return false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    float frameStep = atn::RenderConfig::instance_->mFrameStep;
    if (forward.GetSquareLength() < 0.9f * frameStep) {
        return false;
    }
    forward.fn_800F7FF0();
    float limit = cos(M_PI / 6.0);
    if (forward.fn_801A03E8(fn_8014052C()) < limit) {
        return false;
    }
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 5.0f;
    end.y += 5.0f;
    end += forward * (3.0f + mUnk620);
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000020, 0, 0) &&
        ((entry.mUnk3C & 0x400) == 0x400 || Config::instance_->mPlayer.mWallMountleTest != 0)) {
        if (entry.mUnk28.fn_801A03E8(-forward) > limit) {
            if (GetPosition().y >= 90.0f) {
                fn_801591E8(forward);
            } else {
                SetProgramControl(new (MEMORY_TAG_1, "", "", 0)
                                      chr::ControlWallMountle(this, -entry.mUnk28, entry.mUnk04, 0));
            }
        }
        return true;
    }
    return false;
}

// 0x80174104
bool CharaTask::fn_80174104(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (GameTask::instance_ != 0 &&
        (GameTask::instance_->GetGlobalFlag(0x1F) > 0 || GameTask::instance_->GetGlobalFlag(0xD2) > 0)) {
        return false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    if (forward.GetSquareLength() < 0.01f) {
        forward = fn_8014052C();
        return false;
    }
    forward.fn_800F7FF0();
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 5.0f;
    end.y += 5.0f;
    end += forward * (1.154f * mUnk620);
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) && (entry.mUnk3C & 4) != 4) {
        if ((entry.mUnk3C & 0x10) == 0x10) {
            return false;
        }
        if (entry.mUnk28.fn_801A03E8(-forward) > (float)cos(M_PI / 9.0) && (entry.mUnk3C & 0x800) == 0x800) {
            atn::ColliEntry sideEntry;
            atn::Vector3 side = forward.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f)) * 3.0f;
            entry.mUnk3C = 0;
            if (lbl_8087EE98->fn_8004ED34(&sideEntry, start + side, end + side, 0x80000000, 0, 0) &&
                (sideEntry.mUnk3C & 0x800) == 0x800) {
                entry.mUnk3C = 0;
                if (lbl_8087EE98->fn_8004ED34(&sideEntry, start - side, end - side, 0x80000000, 0, 0) &&
                    (sideEntry.mUnk3C & 0x800) == 0x800) {
                    atn::Vector3 seat = entry.mUnk04 + entry.mUnk28 * 3.0f;
                    atn::Vector3 rotation = atn::fn_80011034(entry.mUnk28);
                    SetProgramControl(new (MEMORY_TAG_1, "", "", 0)
                                          chr::ControlSitting(this, position, seat, rotation));
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x801749EC
bool CharaTask::fn_801749EC(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (mUnk1208 != 0 || mUnk139C != 0) {
        return false;
    }
    if (direction.fn_8000D3A4() < 0.1f) {
        return false;
    }
    atn::Vector3 start = position;
    start += direction;
    start.y += 3.0f;
    atn::Vector3 end = start;
    end.y -= 5.0f;
    if (!lbl_8087EE98->fn_8004ED34(0, start, end, 0x80000000, 0, 0)) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlJump(this, position, direction.GetNormalize()));
        return true;
    }
    return false;
}

// 0x80174E04
void CharaTask::fn_80174E04(gmk::Cannonball* ball) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCannonLift(this, ball));
}

// 0x801750FC
void CharaTask::fn_801750FC() {
    if (mUnk1208 != 0) {
        gmk::ScriptParam param;
        param.mState = 3;
        param.mUnk10 = this;
        mUnk1208->ScriptTrigger(&param);
        mUnk1208->SetUnk520(0xFF);
        mUnk1208 = 0;
    }
}

// 0x8017518C
void CharaTask::fn_8017518C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCannonThrow(this, mUnkF6C, mUnkF78));
}

// 0x8017547C
void CharaTask::fn_8017547C(CharaTask* chara) {
    if (chara != 0 && chara->IsUnkI()) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDraggingStart(this, chara));
        chara->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDraggedStart(chara, this));
    }
}

// 0x80175A38
void CharaTask::fn_80175A38() {
    CharaTask* chara = mUnkF54;
    chara->mModel.mUnk34C = 1;
    chara->mModel.mMotionSets[0].mUnk20 = 1.0f;
    chara->mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
    chara->mModel.SetMotionSpeed(0, 1.0f);
    chara->mModel.SetMotionFrame(0, chara->mModel.GetMotionEndFrame(0));
    chara->mControl.reset();
    chara->mUnkF50 = 0;
    mUnkF54 = 0;
}

// 0x80175AEC
bool CharaTask::fn_80175AEC() const {
    if (mCtrlMode == 6 && mUnk560 >= 0x74 && mUnk560 <= 0x77) {
        return true;
    }
    return false;
}

// 0x80175B18
void CharaTask::fn_80175B18(float distance) {
    if (!mUnk12A4_01) {
        return;
    }
    if (mCtrlMode == 8) {
        return;
    }
    if (mCtrlMode == 6) {
        if (mUnk560 != 0x2F) {
            mSightControl.fn_80129A48(0.3f);
        }
        return;
    }
    if (mUnk12BC >= 0) {
        mUnk580 *= 0.5f;
        mUnk584 *= 0.5f;
        mSightControl.fn_80129A48(0.3f);
        return;
    }
    if (IsUnkF() && mUnkC54 == 0 && (mUnk137C & 4) != 4) {
        return;
    }
    CharaTask* target = mUnkFC4 != 0 ? mUnkFC4 : mUnkFC0;
    if (GetType() == 0 && target != 0 && target->GetModel()->GetNodeMatrix("neck") != 0) {
        mSightControl.fn_80129978(&target->mModel, "neck", lbl_807C7030, 0.3f);
        return;
    }
    if (mUnk139C != 0) {
        if (mUnk12A4_80) {
            float angle = (float)M_PI * (mUnk12A4_20 ? -0.1f : 0.1f);
            if (mUnk12A4_40) {
                mSightControl.fn_80129954(atn::Vector3(0.0f, 2.0f * angle, 0.0f), 0.3f);
            } else {
                mSightControl.fn_80129954(atn::Vector3((float)M_PI * 0.07f, 3.0f * angle, 0.0f), 0.3f);
            }
        } else {
            mSightControl.fn_80129A48(0.3f);
        }
        return;
    }
    if (mUnk12A7_40) {
        mSightControl.fn_80129A48(0.3f);
        return;
    }
    if (GameTask::instance_ == 0 || GameTask::instance_->GetScene() == 0) {
        return;
    }
    if (GetType() == 0 && GameTask::instance_->GetCamera().mMode == 9) {
        mUnk580 = (float)M_PI / 3.0f;
        mUnk584 = 0.0f;
        mSightControl.fn_80129A48(1.0f);
        return;
    }
    if (distance > atn::RenderConfig::instance_->mUnk21C * atn::RenderConfig::instance_->mUnk21C) {
        mSightControl.fn_80129A48(0.3f);
        return;
    }
    if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != 0 && IsUnkF()) {
        CharaTask* nearest = PlayerManager::instance_->GetHead();
        float nearestDistance = (nearest->mPosition - mPosition).GetSquareLength();
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            float enemyDistance = (enemy->mPosition - mPosition).GetSquareLength();
            if (nearestDistance > enemyDistance) {
                nearestDistance = enemyDistance;
                nearest = enemy;
            }
        }
        if (nearestDistance < 900.0f) {
            mSightControl.fn_80129978(&nearest->mModel, "neck", lbl_807C7030, 0.3f);
            return;
        }
    }
    GameScene* scene = GameTask::instance_->GetScene();
    int priority = 0;
    for (unsigned int i = 0; i < scene->mUnkFC.size(); i++) {
        const gs::AttentionPoint& point = scene->mUnkFC[i];
        int enable = point.mEnable;
        int pointPriority = point.mPriority;
        atn::Vector3 position = point.mPosition;
        if (point.mLinkId > 0) {
            const gs::AttentionPoint* link = scene->fn_803A2DD8(point.mLinkId);
            if (link != 0) {
                enable = enable && link->mEnable;
                pointPriority = link->mPriority;
                position = link->mPosition;
            }
        }
        if (enable && pointPriority > priority) {
            atn::Vector3 direction = point.mPosition - mPosition;
            if (direction.fn_8000D3A4() - point.mRadius < 10.0f) {
                mSightControl.fn_80129930(position, 0.3f);
                priority = pointPriority;
            }
        }
    }
    if (GetType() == 0) {
        GimmickCommon* gimmick = GimmickManager::instance_ != 0 ? GimmickManager::instance_->GetHead() : 0;
        float nearestDistance = 10000.0f;
        for (; gimmick != 0; gimmick = gimmick->mNext) {
            if (!gimmick->IsFreezeTask() && gimmick->mVisible && gimmick->mId == 34100 &&
                static_cast<gmk::WaitObject*>(gimmick)->fn_80176070() &&
                !((mPosition - gimmick->mPosition).GetSquareLength() > nearestDistance)) {
                mSightControl.fn_80129930(gimmick->mPosition, 0.3f);
                priority = 999999;
            }
        }
    }
    if (priority == 0 && IsUnkF()) {
        CharaTask* player = PlayerManager::instance_->GetHead();
        atn::Vector3 direction = player->mPosition - mPosition;
        float playerDistance = direction.GetSquareLength();
        if (playerDistance < 4900.0f && playerDistance > 0.1f) {
            direction.fn_800F7FF0();
            if (direction.fn_801A03E8(fn_8014052C()) > -0.5f) {
                int kind = GameTask::instance_->fn_803761DC();
                if (IsPlayerType(db::GetPlayerTypeFromCharaId(mCharaId))) {
                    kind = 2;
                }
                if (kind != 1) {
                    if (kind >= 2) {
                        mSightControl.fn_80129978(&player->mModel, "neck", lbl_807C7030, 0.3f);
                        priority = 1;
                    } else {
                        atn::Vector3 head = GetNodeMatrix(mModel, mUnk520)->GetTranslation();
                        atn::Vector3 playerHead = GetNodeMatrix(player->mModel, player->mUnk520)->GetTranslation();
                        atn::Vector3 side = head - playerHead;
                        side.y = 0.0f;
                        side.fn_800F7FF0();
                        atn::Vector3 position = head + side * 2.0f;
                        position.y -= 1.0f;
                        mSightControl.fn_80129930(position, 0.3f);
                        priority = 1;
                    }
                }
            }
        }
    }
    if (priority == 0) {
        mSightControl.fn_80129A48(0.3f);
    }
}

// 0x8017639C
bool CharaTask::fn_8017639C(SkillEffect* effect) {
    for (int i = 0; i < 4; i++) {
        if (mUnk120C[i] == 0) {
            mUnk120C[i] = effect;
            return true;
        }
    }
    return false;
}

// 0x801763E0
bool CharaTask::fn_801763E0(const SkillEffect* effect) {
    for (int i = 0; i < 4; i++) {
        if (mUnk120C[i] == effect) {
            mUnk120C[i] = 0;
            return true;
        }
    }
    return false;
}

// 0x80176428
bool CharaTask::fn_80176428(int index) const {
    if (!(0 <= index && index < 4)) {
        int count = 0;
        for (int i = 0; i < 4; i++) {
            if (mUnk120C[i] != 0) {
                count++;
            }
        }
        return count > 0;
    }
    const db::Skill* skill = db::GetSkill(mStatus.mUnk2CC[index].mUnk00);
    for (int i = 0; i < 4; i++) {
        if (mUnk120C[i] != 0 && mUnk120C[i]->mSkill == skill) {
            return true;
        }
    }
    return false;
}

// 0x80176548
atn::Sphere CharaTask::fn_80176548(const atn::Vector3& position) const {
    atn::Sphere sphere;
    sphere.mCenter = mUnk614;
    sphere.mRadius = mUnk620;
    sphere.mCenter = position + mUnk5A4;
    if (mStatus.mUnkE8.fn_801404E0(0x40)) {
        sphere.mCenter.y -= sphere.mRadius;
    } else {
        sphere.mCenter.y += sphere.mRadius;
    }
    return sphere;
}

// 0x801765D8
void CharaTask::fn_801765D8() {
    FreezeTask();
    mColliCapsule.ClearFlags(1);
    SetEnableExtraColli(0);
    StopModelEfp(0);
    if (mUnk648 != 0) {
        mUnk648->fn_80044E0C(0);
    }
    if (mUnk64C != 0) {
        mUnk64C->fn_80044E0C(0);
    }
    if (mControl && mCtrlMode == 6 && mUnk560 == 0x1D) {
        SetProgramControl(0);
    }
    fn_8016DA4C();
    atn::EffectManager::instance_->GroupClear(&mUnkF20, 0, 0);
    mUnk12A8_10 = 0;
    ClearConditionEffect();
    fn_80178A6C();
    if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8016F4D8(this)) {
        mAIData.mTarget->fn_8016F5EC(this);
    }
    mMotionCommand.fn_80121E14(0);
    if (GameTask::instance_ != 0) {
        GameScene* scene = GameTask::instance_->GetScene();
        if (scene != 0 && scene->IsQueriedTask()) {
            scene->fn_803CC718(this, 0);
        }
    }
}

// 0x80176ACC
void CharaTask::fn_80176ACC() {
    MeltTask();
    mColliCapsule.SetFlags(1);
    SetEnableExtraColli(1);
    PlayModelEfp();
    if (GameTask::instance_ != 0) {
        GameScene* scene = GameTask::instance_->GetScene();
        if (scene != 0 && scene->IsQueriedTask()) {
            scene->fn_803CC718(this, 1);
        }
    }
}

// 0x80176B68
void CharaTask::PlayModelEfp() {
    bool play = mUnk121C && !mUnk12A5_04;
    if (mType == 0 && GameTask::instance_ != 0 && db::GetPlayerTypeFromCharaId(mCharaId) == 0) {
        play = play && GameTask::instance_->fn_80376150();
    }
    if (mCharaId == 700023) {
        play = play && mUnk12A7_20;
    }
    if (play) {
        fn_80232B7C(mUnk121C.get(), 0);
        atn::EffectManager::instance_->mUnkB8 = 2;
        atn::EffectManager::instance_->PlayEfp(*mUnk121C, &mModel, 1.0f);
        atn::EffectManager::instance_->mUnkB8 = 0;
        mUnk12A5_04 = 1;
    }
}

// 0x80176D2C
void CharaTask::StopModelEfp(unsigned int a) {
    if (mUnk121C && mUnk12A5_04) {
        atn::EffectManager::instance_->GroupClear(mUnk121C.get(), 0, a);
        mUnk12A5_04 = 0;
    }
}

// 0x80176DFC
void CharaTask::fn_80176DFC(int a, int b, int c) {
    mUnk1254 = (b != 0 ? 2 : 0) | (a != 0 ? 1 : 0) | (c != 0 ? 4 : 0);
}

// 0x80176E30
void CharaTask::fn_80176E30() {
    if (mUnk12A0 > 0) {
        mUnk12A0--;
        return;
    }
    BattleTask::HateStruct* hate = BattleTask::instance_ != 0 ? BattleTask::instance_->mHate : 0;
    if (hate == 0) {
        return;
    }
    mSurroundCharas.clear();
    for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
        if (mSurroundCharas.full()) {
            break;
        }
        CharaTask* chara = hate[i].mChara;
        if (chara == 0 || !chara->IsUnkD() || chara == this) {
            continue;
        }
        bool attack = false;
        if (chara->mType == 0) {
            if (chara->mUnkFC0 == this) {
                attack = true;
            } else {
                atn::Vector3 direction = mPosition - chara->mPosition;
                SafeNormalize(direction);
                if (direction.fn_801A03E8(chara->fn_8014052C()) < -0.5f) {
                    attack = true;
                }
            }
        } else {
            if (chara->mAIData.mUnkE2 != 4 && chara->mAIData.mUnkE2 != 5) {
                continue;
            }
            if (chara->mAIData.mTarget == this) {
                attack = true;
            }
        }
        if (attack) {
            atn::Vector3 direction = chara->mPosition - mPosition;
            SafeNormalize(direction);
            float angle = atn::NormalizeAngle(atn::fn_80011034(direction).y - mRotation.y);
            mSurroundCharas.push_back(SurroundChara(angle, chara));
        }
    }
    std::sort(mSurroundCharas.begin(), mSurroundCharas.end(), CompareSurroundChara);
    if (mSurroundCharas.size() <= 1) {
        mUnk12A6_04 = 0;
        return;
    }
    float rangeScale = 1.0f;
    float angleScale = 1.0f;
    if (mUnk12A6_04) {
        rangeScale = 1.75f;
        angleScale = 1.75f;
    }
    if (mCharaId == 100801 && GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0 &&
        GameTask::instance_->GetCurrentMap()->mType == 2 && GameTask::instance_->GetCurrentMap()->mId == 13) {
        rangeScale *= 2.0f;
        angleScale *= 1.5f;
    }
    SurroundChara* it = mSurroundCharas.begin();
    bool last = false;
    unsigned int count = 0;
    while (!last) {
        float angle = it->mUnk00;
        CharaTask* chara = it->mChara;
        it++;
        if (it == mSurroundCharas.end()) {
            it = mSurroundCharas.begin();
            angle -= 2.0f * (float)M_PI;
            last = true;
        }
        float nextAngle = it->mUnk00;
        CharaTask* next = it->mChara;
        atn::Vector3 direction = chara->mPosition - mPosition;
        atn::Vector3 nextDirection = next->mPosition - mPosition;
        float distance = direction.GetSquareLength();
        float nextDistance = nextDirection.GetSquareLength();
        float range = rangeScale * (1.2f * chara->mUnk64->mUnk30);
        float width = angleScale * chara->vfunc38();
        if (chara->mType != 2) {
            range *= 1.75f;
            width *= 1.2f;
        }
        float nextRange = rangeScale * (1.2f * next->mUnk64->mUnk30);
        float nextWidth = angleScale * next->vfunc38();
        if (chara->mType != 2) {
            nextRange *= 1.75f;
            nextWidth *= 1.2f;
        }
        if (distance > range * range || nextDistance > nextRange * nextRange) {
            continue;
        }
        if (distance > 0.0f) {
            direction.fn_800F7FF0();
        }
        if (nextDistance > 0.0f) {
            nextDirection.fn_800F7FF0();
        }
        if (nextAngle - angle <= 0.5f * (width + nextWidth)) {
            count++;
        }
    }
    if (count >= mSurroundCharas.size()) {
        if (!mUnk12A6_04) {
            mUnk12A6_04 = 1;
            if (mType == 0 && GameTask::instance_ != 0 && GameTask::instance_->fn_80375184()) {
                BattleTask::instance_->fn_801092C8(5, this, 0, 0);
            }
            mUnk12A0 = mType == 2 ? 60 : 30;
        }
    } else {
        mUnk12A6_04 = 0;
    }
}

// 0x80178018
atn::Vector3 CharaTask::fn_80178018() {
    atn::Vector3 rotation;
    if (Config::instance_->mUnk48C.fn_801248DC(&rotation) < 0.4f) {
        rotation = mRotation;
    }
    return rotation;
}

// 0x80178078
float CharaTask::fn_80178078() {
    return Config::instance_->mUnk48C.fn_801248DC(0);
}

// 0x80178088
atn::Vector3 CharaTask::fn_80178088() const {
    if (mCtrlMode == 6 && mControl) {
        return mControl->VFunc03();
    }
    return mPosition;
}

// 0x80178164
atn::Vector3 CharaTask::fn_80178164() const {
    return mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
}

// 0x801781B0
atn::Vector3 CharaTask::fn_801781B0() const {
    return (mColliCapsule.GetStart() + mColliCapsule.GetEnd()) * 0.5f;
}

// 0x80178208
void CharaTask::SetProgramControl(chr::ControlBase* control) {
    if (mCtrlMode == 6 && mControl) {
        mControl->VFunc05();
    }
    SetControlMode(6);
    mControl.reset(control);
}

// 0x801784BC
int CharaTask::fn_801784BC(const SkillEffect* effect, int a) {
    int result = 0;
    const db::SkillBase* skill = effect->GetSkill();
    const db::Skill* next = skill->mUnk6C > 0 ? db::GetSkill(skill->mUnk6C) : 0;
    if (skill != 0) {
        int time = next != 0 ? 2 : skill->mUnk5C;
        unsigned int flags = fn_80179730(static_cast<const db::Skill*>(skill), a);
        if ((flags & 2) == 2 || (flags & 8) == 8 || (flags & 0x100) == 0x100) {
            time = 2;
        }
        if ((flags & 0x20) == 0x20 || (flags & 0x40) == 0x40 || (flags & 0x200) == 0x200 || (flags & 0x400) == 0x400) {
            time = 60;
        }
        result = fn_80178668(static_cast<const db::Skill*>(skill), 0, time, effect->mOwner, a);
    }
    if (next != 0) {
        int time = next->mUnk5C;
        unsigned int flags = fn_80179730(next, a);
        if ((flags & 2) == 2 || (flags & 8) == 8 || (flags & 0x100) == 0x100) {
            time = 2;
        }
        if ((flags & 0x20) == 0x20 || (flags & 0x40) == 0x40 || (flags & 0x200) == 0x200 || (flags & 0x400) == 0x400) {
            time = 60;
        }
        result |= fn_80178668(next, skill, time, effect->mOwner, a);
    }
    return result;
}

const db::Skill* CharaTask::FindBufferedSkill(int id) const {
    const BufferedSkill* skill = mBufferedSkills.begin();
    for (unsigned int i = 0; i < mBufferedSkills.size(); i++, skill++) {
        if (skill->mSkill->mId == id) {
            return db::GetSkill(skill->mSkill->mId);
        }
    }
    return 0;
}

const db::Skill* CharaTask::FindBufferedSkill(int id, unsigned int a) const {
    const BufferedSkill* skill = mBufferedSkills.begin();
    for (unsigned int i = 0; i < mBufferedSkills.size(); i++, skill++) {
        if ((id <= 0 || skill->mSkill->mId == id) && (a == 0 || (a & skill->mSkill->mUnkAC) == a) &&
            skill->mSkill->mId > 0) {
            return db::GetSkill(skill->mSkill->mId);
        }
    }
    return 0;
}

// 0x80178668
bool CharaTask::fn_80178668(const db::Skill* skill, const db::SkillBase* a, int b, const CharaTask* chara, int c) {
    for (BufferedSkill* buffered = mBufferedSkills.begin(); buffered != mBufferedSkills.end(); buffered++) {
        if (buffered->mSkill == skill &&
            (buffered->mChara == 0 || chara == 0 || buffered->mChara->fn_8016F3D0(chara, 1))) {
            buffered->mUnk04 = a;
            buffered->mUnk08 = b;
            buffered->mChara = chara;
            return true;
        }
    }
    if (!mBufferedSkills.full()) {
        mBufferedSkills.push_back(BufferedSkill(skill, a, b, fn_80179730(skill, c), c, chara));
        return true;
    }
    return false;
}

// 0x80178864
bool CharaTask::fn_80178864(const db::Skill* skill, const CharaTask* chara) {
    bool removed = false;
    const db::Skill* base = skill->mUnk6C > 0 ? db::GetSkill(skill->mUnk6C) : 0;
    BufferedSkill* buffered = mBufferedSkills.begin();
    while (buffered != mBufferedSkills.end()) {
        if ((buffered->mSkill == skill || (base != 0 && buffered->mSkill == base)) && buffered->mChara == chara) {
            for (BufferedSkill* other = mBufferedSkills.begin(); other != mBufferedSkills.end(); other++) {
                if (other->mUnk04 == buffered->mSkill) {
                    other->mUnk04 = 0;
                }
            }
            mBufferedSkills.erase(buffered);
            removed = true;
        } else {
            buffered++;
        }
    }
    return removed;
}

// 0x801789D8
bool CharaTask::fn_801789D8(int id, unsigned int a) const { return FindBufferedSkill(id, a) != 0; }

// 0x80178A6C
void CharaTask::fn_80178A6C() {
    if ((mUnk1374 & 0x1) == 0x1) {
        SkillEffectManager::instance_->fn_8059C8DC(this);
    }
    if ((mUnk1374 & 0x4) == 0x4) {
        SkillEffectManager::instance_->fn_8059CA78(this);
    }
    if ((mUnk1374 & 0x2) == 0x2) {
        SkillEffectManager::instance_->fn_8059C990(this);
    }
    if ((mUnk1374 & 0x8) == 0x8) {
        SkillEffectManager::instance_->fn_8059CB30(this);
    }
    if ((mUnk1374 & 0x100) == 0x100) {
        SkillEffectManager::instance_->fn_8059CCA0(this);
    }
    if ((mUnk1374 & 0x10) == 0x10) {
        SkillEffectManager::instance_->fn_8059CBE8(this);
    }
    if ((mUnk1374 & 0x20) == 0x20) {
        SkillEffectManager::instance_->fn_8059CFB4(this, 0);
    }
    if ((mUnk1374 & 0x40) == 0x40) {
        SkillEffectManager::instance_->fn_8059D008(this, 0);
    }
    if ((mUnk1374 & 0x200) == 0x200) {
        SkillEffectManager::instance_->fn_8059D05C(this, 0);
    }
    if ((mUnk1374 & 0x400) == 0x400) {
        SkillEffectManager::instance_->fn_8059D0B0(this, 0);
    }
    if ((mUnk1374 & 0x800) == 0x800) {
        SkillEffectManager::instance_->fn_8059D16C(this);
    }
    mUnk1374 = 0;
    mBufferedSkills.clear();
    mUnk1410 = 0.0f;
    mUnk1414.Stop(0, 0);
}

// 0x80178BFC
void CharaTask::fn_80178BFC() {
    if (!mStatus.fn_8013A16C(0x20) && !IsUnkJ() && SkillEffectManager::instance_ != 0) {
        SkillEffectManager::instance_->fn_8059C088(this);
    }
    int keep = 0;
    if (mUnk674 != 0 || mUnk1208 != 0) {
        for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end();) {
            if ((skill->mUnk0C & 0x20) == 0x20 || (skill->mUnk0C & 0x40) == 0x40 || (skill->mUnk0C & 0x200) == 0x200 ||
                (skill->mUnk0C & 0x400) == 0x400) {
                mBufferedSkills.erase(skill);
                keep = 1;
            } else {
                skill++;
            }
        }
    }
    int elements = 0;
    unsigned int groups = 0;
    bool a = false;
    bool b = false;
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
        groups |= skill->mUnk0C;
        if (skill->mSkill->mUnk6C == 2 || skill->mSkill->mUnk6C == 5) {
            b = true;
        }
        if ((skill->mSkill->mUnkAC & 0x2000) == 0x2000) {
            a = true;
        }
    }
    if (SkillEffectManager::instance_ != 0 && !SkillEffectManager::instance_->IsDeletedTask() &&
        !SkillEffectManager::instance_->IsFreezeTask() && !a) {
        mStatus.mUnk2F4 = 0.0f;
    }
    if ((mStatus.mUnkE8.mUnk9C & 0x800) == 0x800) {
        b = true;
    }
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
        if (!skill->mUnk0E && skill->mUnk04 == 0 && !((b || mCtrlMode == 5) && (skill->mUnk0C & 2) == 2) &&
            !((skill->mUnk0C & 0x100) == 0x100 && (skill->mChara == 0 || skill->mChara == this))) {
            mStatus.fn_8012E244(skill->mSkill);
            if (skill->mSkill->mType != 1 && skill->mSkill->mType != 4) {
                elements |= skill->mSkill->mUnk90;
            }
        }
        if ((skill->mUnk0C & 0x100) == 0x100 && skill->mChara == this) {
            groups |= 0x80;
            groups &= ~0x100;
        }
    }
    if (IsVisible() && !mUnk12AB_02) {
        if ((mUnk1374 & 1) != 1 && (groups & 1) == 1) {
            SkillEffectManager::instance_->fn_8059C804(this);
        }
        if ((mUnk1374 & 4) != 4 && (groups & 4) == 4) {
            SkillEffectManager::instance_->fn_8059C9A0(this);
        }
        if ((mUnk1374 & 2) != 2 && (groups & 2) == 2) {
            SkillEffectManager::instance_->fn_8059C8EC(this);
        }
        if ((mUnk1374 & 8) != 8 && (groups & 8) == 8 && (mType != 2 || IsMpMode01())) {
            SkillEffectManager::instance_->fn_8059CA88(this);
        }
        if ((mUnk1374 & 0x100) != 0x100 && (groups & 0x100) == 0x100) {
            SkillEffectManager::instance_->fn_8059CBF8(this);
        }
        if ((mUnk1374 & 0x10) != 0x10 && (groups & 0x10) == 0x10) {
            SkillEffectManager::instance_->fn_8059CB40(this);
        }
        if ((mUnk1374 & 0x20) != 0x20 && (groups & 0x20) == 0x20) {
            SkillEffectManager::instance_->fn_8059CF74(this);
        }
        if ((mUnk1374 & 0x40) != 0x40 && (groups & 0x40) == 0x40) {
            SkillEffectManager::instance_->fn_8059CFC8(this);
        }
        if ((mUnk1374 & 0x200) != 0x200 && (groups & 0x200) == 0x200) {
            SkillEffectManager::instance_->fn_8059D01C(this);
        }
        if ((mUnk1374 & 0x400) != 0x400 && (groups & 0x400) == 0x400) {
            SkillEffectManager::instance_->fn_8059D070(this);
        }
        if ((mUnk1374 & 0x800) != 0x800 && (groups & 0x800) == 0x800) {
            SkillEffectManager::instance_->fn_8059D0C4(this);
        }
    }
    if ((mUnk1374 & 1) == 1 && (groups & 1) != 1) {
        SkillEffectManager::instance_->fn_8059C8DC(this);
    }
    if ((mUnk1374 & 4) == 4 && (groups & 4) != 4) {
        SkillEffectManager::instance_->fn_8059CA78(this);
    }
    if ((mUnk1374 & 2) == 2 && (groups & 2) != 2) {
        SkillEffectManager::instance_->fn_8059C990(this);
    }
    if ((mUnk1374 & 8) == 8 && (groups & 8) != 8) {
        SkillEffectManager::instance_->fn_8059CB30(this);
    }
    if ((mUnk1374 & 0x100) == 0x100 && (groups & 0x100) != 0x100) {
        SkillEffectManager::instance_->fn_8059CCA0(this);
    }
    if ((mUnk1374 & 0x10) == 0x10 && (groups & 0x10) != 0x10) {
        SkillEffectManager::instance_->fn_8059CBE8(this);
    }
    if ((mUnk1374 & 0x20) == 0x20 && (groups & 0x20) != 0x20) {
        SkillEffectManager::instance_->fn_8059CFB4(this, keep);
    }
    if ((mUnk1374 & 0x40) == 0x40 && (groups & 0x40) != 0x40) {
        SkillEffectManager::instance_->fn_8059D008(this, keep);
    }
    if ((mUnk1374 & 0x200) == 0x200 && (groups & 0x200) != 0x200) {
        SkillEffectManager::instance_->fn_8059D05C(this, keep);
    }
    if ((mUnk1374 & 0x400) == 0x400 && (groups & 0x400) != 0x400) {
        SkillEffectManager::instance_->fn_8059D0B0(this, keep);
    }
    if ((mUnk1374 & 0x800) == 0x800 && (groups & 0x800) != 0x800) {
        SkillEffectManager::instance_->fn_8059D16C(this);
    }
    mUnk1374 = groups;
    mStatus.mUnk240 = elements;
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end();) {
        if (--skill->mUnk08 <= 0) {
            for (BufferedSkill* other = mBufferedSkills.begin(); other != mBufferedSkills.end(); other++) {
                if (other->mUnk04 == skill->mSkill) {
                    other->mUnk04 = 0;
                }
            }
            mBufferedSkills.erase(skill);
        } else {
            skill++;
        }
    }
    if (mType == 0) {
        bool enemySkill = false;
        bool friendSkill = false;
        for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
            if (fn_8021A960(skill->mSkill) && skill->mSkill->mUnk98[2] < 0 && skill->mChara != 0 &&
                !skill->mChara->fn_8016F3D0(this, 1)) {
                enemySkill = true;
            }
            if (fn_8021A984(skill->mSkill) && skill->mChara != 0 && skill->mChara->fn_8016F3D0(this, 1)) {
                friendSkill = true;
            }
        }
        if (enemySkill && !friendSkill) {
            mUnk1410 = 1.0f;
            if (mUnk1414.GetCore() == 0) {
                mUnk1414 = atn::SE::Play(sSoundNames[6], 1.0f, 0, -1);
            } else {
                mUnk1414.SetVolume(1.0f, 10);
            }
        } else {
            mUnk1410 = MIN(MAX(mUnk1410 - 1.0f / 30.0f, 0.0f), 1.0f);
            if (mUnk1410 > 0.0f) {
                mUnk1414.SetVolume(mUnk1410, 10);
            } else if (mUnk1414.GetCore() != 0) {
                mUnk1414.Stop(0, 0);
            }
        }
    }
}

// 0x80179730
int CharaTask::fn_80179730(const db::Skill* skill, int a) {
    unsigned int result = 0;
    if (fn_8021A8D0(skill)) {
        for (int i = 0; i < 4; i++) {
            if (skill->mUnk98[i] != 0) {
                result |= 1;
                break;
            }
        }
    }
    if (fn_8021A918(skill)) {
        if ((skill->mUnkAC & 0x2000) == 0x2000) {
            result |= 0x10;
        } else if (fn_8021A9A8(skill)) {
            for (int i = 0; i < 4; i++) {
                if (skill->mUnk98[i] != 0) {
                    result |= 4;
                    break;
                }
            }
        }
    }
    if (a != 0) {
        if (skill->mUnk74[0] > 0.0f) {
            result |= 0x20;
        }
        if (skill->mUnk74[1] > 0.0f) {
            result |= 0x40;
        }
        if (skill->mUnk74[4] > 0.0f) {
            result |= 0x200;
        }
        if (skill->mUnk74[3] > 0.0f) {
            result |= 0x400;
        }
        if ((skill->mUnkAC & 0x40000000) == 0x40000000) {
            result |= 0x1000;
        }
    } else if (fn_8021A960(skill)) {
        result |= 2;
    }
    if (skill->mUnk98[0] != 0) {
        if ((float)skill->mUnk98[0] > 0.0f) {
            result |= 8;
        }
        result &= ~0x14;
    }
    if ((skill->mUnkAC & 0x100000) == 0x100000) {
        result |= 0x100;
        result &= ~0x1C;
        GameTask::instance_->fn_803750E4(233);
    }
    if ((skill->mUnkAC & 0x400000) == 0x400000 && skill->mUnk98[0] == 0) {
        result |= 0x800;
        result &= ~0x1D;
    }
    if ((result & 0x10) == 0x10 && (mType == 2 || mStatus.HasUnk2F4())) {
        result &= ~0x10;
    }
    return result;
}

// 0x801799BC
int CharaTask::fn_801799BC() {
    int result = 0;
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
        result |= fn_80179730(skill->mSkill, skill->mUnk0E);
    }
    return result;
}

// 0x80179A34
int CharaTask::fn_80179A34() const {
    if (mUnk60 != 0) {
        return atoi(mUnk60->mUnk10 + 2) * 10000 + atoi(mUnk60->mUnk10 + 8) * 100 + atoi(mUnk60->mUnk10 + 11);
    }
    return 0;
}

// 0x80179AB4
int CharaTask::fn_80179AB4() const {
    if (mUnk60 != 0) {
        return fn_80208748(mUnk60->mUnk10);
    }
    return 0;
}

// 0x80179AD0
void CharaTask::fn_80179AD0(unsigned int attributes, int visible) {
    if (visible) {
        mModel.mAttributes &= ~attributes;
        if (mUnk648 != 0) {
            mUnk648->mModel.mAttributes &= ~attributes;
            if (mUnk64C != 0) {
                mUnk64C->mModel.mAttributes &= ~attributes;
            }
        }
        Unk680** equipment = mUnk680.begin();
        for (int i = 0; i < 8; i++, equipment++) {
            if (*equipment != 0) {
                (*equipment)->mModel.mAttributes &= ~attributes;
            }
        }
        for (unsigned int i = 0; i < mProtectors.size(); i++) {
            mProtectors[i]->mModel.mAttributes &= ~attributes;
        }
    } else {
        mModel.mAttributes |= attributes;
        if (mUnk648 != 0) {
            mUnk648->mModel.mAttributes |= attributes;
            if (mUnk64C != 0) {
                mUnk64C->mModel.mAttributes |= attributes;
            }
        }
        Unk680** equipment = mUnk680.begin();
        for (int i = 0; i < 8; i++, equipment++) {
            if (*equipment != 0) {
                (*equipment)->mModel.mAttributes |= attributes;
            }
        }
        for (unsigned int i = 0; i < mProtectors.size(); i++) {
            mProtectors[i]->mModel.mAttributes |= attributes;
        }
    }
}

// Is it the mode without rule items?
// 0x80179D44
unsigned int CharaTask::fn_80179D44() const {
    unsigned int mask = 0;
    if (mType == 0) {
        mask |= 0x20;
    } else if (mType == 3) {
        mask |= 0x40;
    } else if (mType == 2) {
        if (GameTask::instance_ == 0 || GameTask::instance_->mOption.mMapType != 2 ||
            GameTask::instance_->mOption.mMapId != 25 || GameTask::instance_->mOption.mMapSubId != 2) {
            mask |= 0x80;
        }
    } else if (IsUnkF()) {
        mask |= 0x800;
    }
    if (mUnk12A7_08) {
        mask |= 0x10000;
    }
    if (mUnk60 != 0) {
        if (mUnk60->mUnk24 == 26 || mUnk60->mUnk24 == 59 || mUnk60->mUnk24 == 60 || mUnk60->mUnk24 == 25 ||
            (mUnk60->mUnk24 == 23 && (float)__fabs(mMoveSpeed) < FLT_EPSILON)) {
            mask |= 0x20000000;
        }
        if (mUnk60->mUnk24 == 35) {
            mask |= 0x80000000;
        }
        if (IsMpMode2() && mType == 2 &&
            GameTask::instance_->mOption.mMapId == 3 && GameTask::instance_->mOption.mMapSubId == 6) {
            mask |= 0x80000000;
        }
    }
    if (mUnk12A5_40 == 1) {
        mask |= 0x20000;
    }
    if (mUnk12AB_02) {
        mask |= 0x80000000;
    }
    return mask;
}

// 0x80179EBC
bool CharaTask::fn_80179EBC(int voice) const {
    const Config* config = Config::instance_;
    if ((mType == 0 && config->mPlayer.mPlayableVoice == 0) || (mFlags & 4) == 4 || fn_8013C404(0x2000) ||
        mUnkC54 == 0) {
        return false;
    }
    if (mUnk7C == 0) {
        return false;
    }
    if (voice != 10 && mStatus.fn_8013A16C(0x20)) {
        return false;
    }
    if (mUnk1380 > 0 && !(voice >= 0x24 && voice <= 0x27) && !(voice >= 10 && voice <= 11)) {
        if (voice == 2) {
            if (mUnk1384 != 0 && mUnk1384 != 1) {
                return false;
            }
        } else {
            return false;
        }
    }
    return true;
}

// 0x80179F98
void CharaTask::fn_80179F98(int a) {
    mUnk1384 = a;
    mUnk1380 = 90;
}

// 0x80179FA8
bool CharaTask::fn_80179FA8() const {
    if (GameTask::instance_ == 0 || !GameTask::instance_->fn_803761A4()) {
        return false;
    }
    if (!fn_8016DCD4()) {
        return false;
    }
    if (lbl_8087F610 == 0 && !mStatus.fn_801346C8(14, 0)) {
        return false;
    }
    return HasSword(this) && IsSwordType(this);
}

// 0x8017A160
int CharaTask::fn_8017A160() {
    if (mCtrlMode == 6 && mControl) {
        return mControl->VFunc11();
    }
    return 0;
}

// 0x8017A228
int CharaTask::fn_8017A228(int a) {
    if (mCtrlMode == 6 && mControl) {
        return mControl->VFunc12(a);
    }
    return -1;
}

// 0x8017A300
void CharaTask::fn_8017A300(const CharaParam* param) {
    mParam = param;
    mStatus.CalcNakedParam();
    mStatus.CalcBaseParam();
}

// 0x8017A33C
void CharaTask::fn_8017A33C(CharaTask* chara, int a) {
    if (chara != 0) {
        mModel.SetMotion(3, 0x1F3, 1.0f, 1, 0, 0.1f, 1);
        chara->mUnkF1C = mModel.GetNodeMatrix("spine");
        chara->mColliCapsule.ClearFlags(1);
        chara->mUnk12A6_08 = 1;
    } else if (mUnk139C != 0) {
        mModel.ClearMotion(3, 0.0f);
        if (a) {
            mUnk139C->mUnkF1C = 0;
            mUnk139C->mColliCapsule.SetFlags(1);
            mUnk139C->mUnk12A6_08 = 0;
        }
    }
    mUnk139C = chara;
}

// 0x8017A450
int CharaTask::fn_8017A450() {
    if (mControl) {
        return mControl->VFunc10();
    }
    return 0;
}

// 0x8017A504
void CharaTask::fn_8017A504() {
    mUnk54C |= 0x200000;
    if (gmk::Ocean::GetInstance() != 0) {
        const atn::Matrix3x4* matrix = GetNodeMatrix(mModel, mUnk520);
        gmk::Ocean* ocean = gmk::Ocean::GetInstance();
        float height = matrix->GetTranslation().y - mPosition.y;
        atn::Vector3 position = ocean->fn_804188A0(mPosition);
        position.y -= height;
        mUnk13B8[0].y = position.y;
        mUnk13B8[1].y = position.y;
    }
}

// 0x8017A5D8
void CharaTask::fn_8017A5D8(int enable) {
    if (mType != 2 || (mUnk54C & 4) == 4) {
        return;
    }
    if (enable && !mStatus.fn_8013A16C(0x800)) {
        mStatus.SetCondition(0x800, 0);
        if (mStatus.mUnk430 <= 0) {
            mStatus.fn_80134724(1);
        }
        if (fn_8017A9A8() && fn_8015487C() == 1) {
            ChangeArms(1, 0, 0);
        }
        if (BattleTask::instance_ != 0) {
            atn::Color color;
            if (mStatus.fn_80134270()) {
                color = ToColor(Config::instance_->mHate.mLineColorMagic);
            } else if (mStatus.fn_80134250()) {
                color = ToColor(Config::instance_->mHate.mLineColorArcher);
            } else {
                color = ToColor(Config::instance_->mHate.mLineColorSword);
            }
            BattleTask::instance_->fn_801065F4(this, &mModel, color);
        }
        if (mUnk1388 <= 0 && mUnk12A5_40 != 1) {
            mUnk1388 = 450;
            if (IsUnkE()) {
                fn_8016DA4C();
                StartDropDown(lbl_807C7030);
            }
        }
        if (mUnk138A <= 0 && mUnk12A5_40 != 1) {
            mUnk138A = 240;
        }
    } else if (!enable && mStatus.fn_8013A16C(0x800)) {
        mStatus.ClearCondition(0x800);
        mStatus.mUnk430 = 0;
        mStatus.mUnk434 = 0.0f;
        mStatus.mUnk438 = 0.0f;
        if (fn_8017A9A8() && fn_8015487C() == 1) {
            ChangeArms(0, 0, 0);
        }
    }
}

// 0x8017A9A8
bool CharaTask::fn_8017A9A8() const {
    const Config* config = Config::instance_;
    int kind = fn_8015487C();
    if (mUnk68[2] != 0 && sAiParamIds[kind] > 0) {
        bool change = false;
        switch (kind) {
            case 0:
                if ((mUnk137C & 0x200) != 0x200) {
                    change = true;
                }
                break;
            case 1:
                if (config->mAttractHate.mEnemyAIChange >= 1 && (mUnk137C & 0x200) != 0x200) {
                    change = true;
                }
                break;
            case 2:
            case 5:
                if (config->mAttractHate.mEnemyAIChange >= 2) {
                    if ((mUnk137C & 0x200) != 0x200) {
                        if (!(0 < mUnk1388 && mUnk1388 <= 300)) {
                            change = true;
                        }
                    } else if (mUnk1388 >= 445) {
                        change = true;
                    }
                    const db::Skill* skill =
                        mStatus.mUnk2CC[0].mUnk00 > 0 ? db::GetSkill(mStatus.mUnk2CC[0].mUnk00) : 0;
                    if (skill != 0 && fn_8021A960(skill) && (skill->mUnkAC & 0x20) == 0x20) {
                        change = false;
                    }
                }
                break;
            case 3:
            case 4:
                if (config->mAttractHate.mEnemyAIChange >= 3 && !(0 < mUnk1388 && mUnk1388 <= 300)) {
                    change = true;
                }
                break;
        }
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (change && player != 0) {
            bool same = mAIData.mUnkB4 == player->mAIData.mUnkB4;
            if (kind == 1) {
                bool gun = mArms.size() > 1 && mArms[1]->mParam->mCategory == 0;
                if (same && gun) {
                    return true;
                }
                return false;
            }
            return same;
        }
    }
    return false;
}

// 0x8017ABD4
void CharaTask::fn_8017ABD4(int number) {
    mUnk68[1] = fn_80204E04(mType, number);
}

// 0x8017AC08
int CharaTask::fn_8017AC08() const {
    if (mUnk68[1] != 0) {
        return mUnk68[1]->mNumber;
    }
    return 0;
}

// 0x8017AC24
float CharaTask::fn_8017AC24() const {
    return 1.0f;
}

// 0x8017AC2C
void CharaTask::fn_8017AC2C() {
    BattleTask::instance_->fn_80106680(this, &mModel);
}

// 0x8017AC3C
void CharaTask::fn_8017AC3C(CharaTask* chara) {
    mUnk13FC = chara;
}

// 0x8017AC44
void CharaTask::fn_8017AC44(int clear) {
    if (mUnk13FC != 0) {
        mUnk574.Set(0.0f, 0.0f, 0.0f);
        mUnk570 = 0.0f;
        mUnk580 = 0.0f;
        mUnk584 = 0.0f;
        mUnkF1C = 0;
        atn::Vector3 direction = fn_8014052C();
        atn::Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'y', -1.5707964f);
        PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
        direction *= 5.0f;
        mUnk574 = direction;
        if (clear != 0) {
            mUnk13FC = 0;
        }
    }
}

// 0x8017AD44
void CharaTask::fn_8017AD44(atn::SimpleVector<int>& models, atn::SimpleVector<int>& motions) {
    mModel.fn_80096218(models, motions);
    for (unsigned int i = 0; i < mArms.size(); i++) {
        mArms[i]->mModel.fn_80096218(models, motions);
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (mUnk680[i] != 0) {
            mUnk680[i]->fn_80563A64(models, motions);
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        mProtectors[i]->mModel.fn_80096218(models, motions);
    }
    models.push_back(mUnk98.fn_80473F34());
}

// 0x8017B0F8
bool CharaTask::HasWeakPoint(wchar_t* name) const {
    if (mParam != 0 && mParam->mUnkC4 > 0 && GameTask::instance_ != 0) {
        const GameMessage* message = GameTask::instance_->mUnk54F4.Find(mParam->mUnkC4);
        if (message != 0) {
            wcscpy(name, message->mText);
            return true;
        }
    }
    return false;
}

// 0x8017B16C
bool CharaTask::fn_8017B16C() const {
    if (mType == 0 && Config::instance_->mPlayer.mUnk34 != 0 && mParam->mUnk11C == 1) {
        return true;
    }
    if (mType == 0 && mUnk12A9_02) {
        return true;
    }
    return false;
}

// 0x8017B1C4
void CharaTask::fn_8017B1C4(const atn::SimpleVector<int>& points) {
    mUnk140C = -1;
    mUnk1400 = points;
}

// 0x8017B3C0
bool CharaTask::fn_8017B3C0() const {
    return (mAIData.mUnkC0 == 0 || (mAIData.mPick.fn_8011D1FC() && !mAIData.mPick.fn_8011D21C())) && mUnk12AA_40;
}

// 0x8017B434
void CharaTask::fn_8017B434() {
    if (mUnk1400.size() < 2) {
        return;
    }
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene == 0) {
        return;
    }
    const gs::WarpPoint* nearest = 0;
    float nearestDistance = 1.0e16f;
    for (unsigned int i = 0; i < mUnk1400.size(); i++) {
        const gs::WarpPoint* point = scene->FindPoint(mUnk1400[i]);
        if (point != 0) {
            float distance = (point->mPosition - mPosition).GetSquareLength();
            if (distance < nearestDistance) {
                nearestDistance = distance;
                mUnk140C = i;
                nearest = point;
            }
        }
    }
    if (mUnk140C < 0) {
        return;
    }
    float distance = (nearest->mPosition - mPosition).GetSquareLength();
    float range = GetUnk5B0() * 1.2f;
    if (distance < range * range) {
        mUnk140C = (mUnk140C + 1) % mUnk1400.size();
    }
    fn_8017039C(mUnk1400[mUnk140C], 8);
}

// 0x8017BC4C
void CharaTask::fn_8017BC4C() {
    mUnk140C = -1;
}

// 0x8017BC58
bool CharaTask::IsEnableKyoro() const {
    if (!IsUnkD()) {
        return false;
    }
    if ((mStatus.mUnkE8.mUnk9C & 2) == 2) {
        return false;
    }
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 0x17:
            case 0x1B:
            case 0x1C:
            case 0x1F:
            case 0x23:
            case 0x24:
            case 0x30:
            case 0x31:
            case 0x32:
            case 0x33:
            case 0x36:
            case 0x37:
            case 0x3B:
            case 0x3F:
            case 0x5A:
            case 0x6A:
            case 0x71:
            case 0x7B:
            case 0x7C:
            case 0x7D:
            case 0x7E:
            case 0x7F:
            case 0x8E:
                return false;
        }
    }
    return true;
}

// 0x8017BDDC
void CharaTask::GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const {
    atn::Vector3 direction(a.x, 0.0f, a.z);
    SafeNormalize(direction);
    float angle = atn::NormalizeAngle((float)M_PI + atn::fn_80011034(direction).y);
    positions[3] = mPosition - direction;
    atn::Matrix3x4 matrix0 = atn::RotMatrixY(angle + atn::math::DegreeToRadian(150.0f) -
                                              atn::math::DegreeToRadian(80.0f) * RANDOM_RATE());
    positions[0] = positions[3] - direction * 30.0f +
                   matrix0 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
    atn::Matrix3x4 matrix1 = atn::RotMatrixY(angle + atn::math::DegreeToRadian(40.0f) -
                                              atn::math::DegreeToRadian(80.0f) * RANDOM_RATE());
    positions[1] = positions[3] - direction * 30.0f +
                   matrix1 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
    atn::Matrix3x4 matrix2 = atn::RotMatrixY(angle - atn::math::DegreeToRadian(70.0f) -
                                              atn::math::DegreeToRadian(80.0f) * RANDOM_RATE());
    positions[2] = positions[3] - direction * 30.0f +
                   matrix2 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
}

// 0x8017C4C4
atn::Vector3 CharaTask::GetMeteorCameraTargetOffset(float a) const {
    atn::Vector3 target = mPosition + atn::Vector3(0.0f, 0.6f * mUnk5B4, 0.0f);
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, 'y', a);
    return target;
}

// 0x8017C52C
atn::Vector3 CharaTask::GetKagenuiTargetPosition(const CharaTask* a) const {
    atn::Vector3 target = GetTargetPosition(1);
    atn::Vector3 direction = mPosition - a->mPosition;
    if (direction.GetSquareLength() > 0.001f) {
        direction.fn_800F7FF0();
    } else {
        direction.Set(0.0f, 0.0f, 1.0f);
    }
    atn::Vector3 result = target - direction * 15.0f;
    atn::ColliEntry entry;
    for (unsigned int i = 0; i < 8; i++) {
        atn::Matrix3x4 matrix = atn::RotMatrixY((float)M_PI * i / 4.0f);
        atn::Vector3 side = direction;
        side.fn_80011410(matrix);
        atn::Vector3 start = target;
        start.y += 5.0f;
        atn::Vector3 end = start - side * 20.0f;
        if (!lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
            result = target - side * 15.0f;
            break;
        }
    }
    return result;
}

// 0x8017C7F8
void CharaTask::fn_8017C7F8(int a) {
    if (mUnk12AB_02 == a) {
        return;
    }
    mUnk12AB_02 = a;
    int kind = mUnk12AB_02 ? 4 : 1;
    mModel.fn_80094BD8(kind);
    for (unsigned int i = 0; i < mArms.size(); i++) {
        if (mArms[i] != 0) {
            mArms[i]->mModel.fn_80094BD8(kind);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (mUnk680[i] != 0) {
            mUnk680[i]->mModel.fn_80094BD8(kind);
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        mProtectors[i]->mModel.fn_80094BD8(kind);
    }
}

// 0x8017C904
const char* CharaTask::GetCharaIdName() const {
    static char sName[16];
    sprintf(sName, "ch%04d_%02d", mCharaId / 100, mCharaId % 100);
    return sName;
}

// 0x8017C974
bool CharaTask::fn_8017C974() const {
    if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->mUnk5760 > 0) {
        return true;
    }
    return (mUnk54C >> 4) & 1;
}

// 0x8017C9A0
bool CharaTask::fn_8017C9A0() const {
    return (mUnk54C >> 4) & 1;
}

// 0x8017C9AC
atn::Vector3 CharaTask::fn_8017C9AC() const {
    const atn::Camera& camera = GameTask::instance_ != 0 ? GameTask::instance_->GetCamera().mUnk1F4
                                                         : atn::RenderManager::instance_->mCamera;
    atn::Vector3 direction = (camera.mTarget - camera.mPosition).GetNormalize();
    atn::Vector3 start = camera.mPosition;
    atn::Vector3 end = start + direction * 800.0f;
    atn::ColliSegment segment;
    segment.mStart = start;
    segment.mEnd = end;
    atn::Vector3 result;
    atn::fn_80050A1C(mPosition, segment, &result);
    result += direction * 5.0f;
    return result;
}

// 0x8017CB2C
bool CharaTask::fn_8017CB2C() const {
    return (mUnk137C & 0x400) == 0x400 || mCharaId == 201612 || mCharaId == 203932 || mCharaId == 203900;
}
