#pragma once
#ifndef CHARATASK_H
#define CHARATASK_H

#include "AttackInfo.h"
#include "CharaAIData.h"
#include "CharaFaceControl.h"
#include "CharaMotionCommand.h"
#include "CharaPointMove.h"
#include "CharaSightControl.h"
#include "CharaStatus.h"
#include "GameScene.h"
#include "atn/MathConstant.h"
#include "atn/ColliCapsule.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/LH_MotionSet.h"
#include "atn/LipSyncControl.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/MatrixUtil.h"
#include "atn/Model.h"
#include "atn/SimpleVector.h"
#include "atn/SoundHandle.h"
#include "atn/Sphere.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "boost/array.h"
#include "boost/function.h"
#include "db/Item.h"
#include <boost/scoped_ptr.hpp>

class Em302Kraken;
class EnemyQuarkStand;
class ChaserGuard;
struct AiParam;
struct Arms;
struct EquipParam;
struct CharaParam;
struct EquipParam;
class EquipItemData;
class GameUI;
class GimmickCommon;
class Np131LivingArmor;
class Protector;
struct SkillEffect;

namespace atn {
class ColliBase;
class CsvTab;
class MindowsFolder;
class ModelMaterialSet;
class Motion;
class Texture;
struct ModelNodeCallbackContext;
class NodeChunk;
}  // namespace atn

namespace chr {
class ControlBase;
}

namespace db {
struct CharaIdTable;
struct VoiceTable;
struct MotionSpeed;
struct Item;
struct Skill;
}

namespace gmk {
class Cannonball;
}

// sizeof 0x1428 (operator new(0x1428) at 0x8042D140, 0x80431458 and 0x8043E134); the last
// member ends at 0x1424. Constructor 0x801354B4, destructor 0x80136138, vtable 0x8077C468.
// Base: atn::Task. No secondary vtable.
//
// Virtual names come from LastWorld_tools.rso. Its 28 undefined CharaTask symbols between
// __dt and UpdateCollision are the 28 out-of-line slots in exact reverse vtable order.
// Inline slots keep neutral names; a name in brackets is the RSO method that fits the signature and the callers.
// The slots with a body here are weak in the game and sit in the first file that needs them (most of them in
// BattleCharaTask.cpp).
class CharaTask : public atn::Task {
public:
    // One sphere of mDamageSpheres. sizeof 0x14, constructor 0x80148990.
    // Place of the current skill, sizeof 0x1C. 0x803D2A6C reads it through a getter that returns the whole. Name unknown.
    struct UnkF60 {
        UnkF60() : mUnk00(0.0f, 0.0f, 0.0f), mUnk0C(0.0f, 0.0f, 0.0f), mUnk18(0.0f) {}

        atn::Vector3 mUnk00;  // +0x00, own position when it starts
        atn::Vector3 mUnk0C;  // +0x0C, target
        float mUnk18;         // +0x18, radius (mEffect.mUnk44 of the skill)
    };

    struct DamageSphere {
        DamageSphere() : mUnk00(0), mPosition(atn::Vector3(0.0f, 0.0f, 0.0f)), mRadius(5.0f) {}

        atn::Sphere GetSphere() const {
            atn::Sphere sphere;
            sphere.mCenter = mPosition;
            sphere.mRadius = mRadius;
            return sphere;
        }
        int mUnk00;              // +0x00
        atn::Vector3 mPosition;  // +0x04
        float mRadius;           // +0x10
    };

    // sizeof 0x08, filled from AttackInfo +0x34 and +0x38 when damage is taken.
    struct DamageInfo {
        DamageInfo() {}
        DamageInfo(int a, int b) : mUnk00(a), mUnk04(b) {}  // 0x8015115C

        int mUnk00;  // +0x00
        int mUnk04;  // +0x04, timer
    };

    // sizeof 0x14.
    struct BufferedSkill {
        BufferedSkill() : mSkill(0), mUnk04(0), mCount(0), mUnk0C(0), mUnk0E(0), mChara(0) {}
        BufferedSkill(const db::Skill* skill, const db::SkillBase* a, int b, unsigned short c, bool d, CharaTask* chara)
            : mSkill(skill), mUnk04(a), mCount(b), mUnk0C(c), mUnk0E(d), mChara(chara) {}

        const db::Skill* mSkill;  // +0x00
        const db::SkillBase* mUnk04;  // +0x04, an item or a skill, used instead of mSkill if set (0x80045648)
        int mCount;               // +0x08
        unsigned short mUnk0C;    // +0x0C
        bool mUnk0E;              // +0x0E
        CharaTask* mChara;        // +0x10, who used it
    };

    // sizeof 0x08.
    struct SurroundChara {
        SurroundChara() : mUnk00(0.0f), mChara(0) {}
        SurroundChara(float angle, CharaTask* chara) : mUnk00(angle), mChara(chara) {}

        float mUnk00;       // +0x00
        CharaTask* mChara;  // +0x04
    };

    // sizeof 0x14, argument of 0x80164B00. The type name is in the RSO; that it is
    // this argument is inferred.
    struct AttractHateParam {
        AttractHateParam() : mUnk00(0.0f), mUnk04(0.0f), mUnk08(0.0f), mUnk0C(0.0f), mUnk10(0) {}

        float mUnk00;  // +0x00
        float mUnk04;  // +0x04
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
        int mUnk10;    // +0x10, overwritten from the game scene after the copy
    };

    // Types of objects reached only through a pointer; their real names are not known.
    struct Unk1394;  // sizeof 0x90

    CharaTask(atn::Task* parent, int type, int charaId);

    virtual ~CharaTask();                                                   // slot 0  0x80136138
    virtual bool Query() { return IsLoading() == 0; }  // slot 1 0x8017CB74
    // Slots 2 to 4 (LoopExecute, Draw and DeleteCallBack) are the empty functions of atn::Task.
    virtual int CalcMatrixStackCallbackSub(atn::Matrix3x4* matrix, const atn::NodeChunk& node,
                                           const atn::ModelNodeCallbackContext& context) {  // slot 5 0x800EF3E0
        return 0;
    }
    virtual void UpdateCollision();                                         // slot 6  0x80147B04
    virtual void ControlMotion();                                           // slot 7  0x801437D0
    virtual void vfunc8() {}  // slot 8 0x800EF3DC (UpdateMotionCallback)
    virtual void AnalyzePointUserData(const char* data, const GameScene* scene);  // slot 9  0x801388B8
    virtual void SetMindows(atn::MindowsFolder* folder);                    // slot 10 0x8014BDB0
    virtual void ControlActionSub(float a, const atn::Vector3& b, float c, int d);  // slot 11 0x8013C564
    virtual void SetEnableExtraColli(int enable) {}  // slot 12 0x800EF3D8
    virtual void Damaged(AttackInfo& info, int a);                          // slot 13 0x801513D0
    virtual void DamagedSub(AttackInfo& info);                              // slot 14 0x80152A20
    virtual void SetDead();                                                 // slot 15 0x80152D10
    virtual void ClearConditionEffect();                                    // slot 16 0x80153004
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                  const atn::Vector3& b) const;             // slot 17 0x80152A24
    virtual void InitDamageSphere();                                        // slot 18 0x80148340
    virtual void UpdateDamageSphere();                                      // slot 19 0x801489CC
    virtual atn::Vector3 vfunc20() { return mPosition + atn::Vector3(0.0f, 20.0f, 0.0f); }  // slot 20 0x800EF394 (GetPopupDefaultPos)
    virtual void SetComboParam(CharaTask* attacker);                        // slot 21 0x801501F0
    virtual float vfunc22() { return 1.0f; }  // slot 22 0x800EF38C (GetBetobetoScale)
    virtual atn::Vector3 GetTargetPosition(int a) const;                    // slot 23 0x80138D70
    virtual int GetAttackedSpecialType(CharaTask* attacker) { return 0; }  // slot 24 0x800E8FAC
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker) {}  // slot 25 0x800E8FB4
    virtual float GetSpecialAttackLimit() { return 25.0f; }  // slot 26 0x800E8FA4
    virtual void StartMountle(const atn::Vector3& a);                       // slot 27 0x80155494
    virtual int IsAttackingFrame() const;                                   // slot 28 0x80158D60
    virtual void StartGuarded(int a);                                       // slot 29 0x8015DBC8
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x801606DC
    virtual void StartAppearEnd(int a, float b);                            // slot 31 0x80160F54
    virtual void StartBombDead();                                           // slot 32 0x80168FCC
    virtual void StartDropDown(const atn::Vector3& a);                      // slot 33 0x80169C0C
    virtual float GetConditionEffScale() const { return 1.0f; }  // slot 34 0x800EF2AC
    virtual atn::Vector3 GetConditionEffOffset() const { return atn::constant::VEC3_ZERO; }  // slot 35 0x800EF370
    virtual void PlayModelEfp();                                            // slot 36 0x80176B68
    virtual void StopModelEfp(unsigned int a);                              // slot 37 0x80176D2C
    virtual float vfunc38() { return 2.443461f; }  // slot 38 0x800EF368, 140 degrees (GetSurroundZocAngle)
    virtual bool GetMagicApplyPosRot(atn::Vector3& position, atn::Vector3& rotation) {  // slot 39 0x8017CB6C
        return false;
    }
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const { return -1; }  // slot 40 0x80041A20
    virtual atn::Vector3 GetChantCountPos() const { return mPosition + atn::Vector3(0.0f, 15.0f, 0.0f); }  // slot 41 0x800EF324
    virtual bool GetWallSlashTarget(atn::Vector3& target) const { return false; }  // slot 42 0x800EF31C
    virtual boost::function<void()> GetSpecialWallSlashFunc(CharaTask* chara) {  // slot 43 0x800EF310
        return 0;
    }
    virtual bool HasWeakPoint(wchar_t* name) const;                         // slot 44 0x8017B0F8
    virtual bool EnableCharaInfo(atn::ColliBase* colli) const { return true; }  // slot 45 0x800EF308
    virtual void DrawCountDownUI(GameUI* ui) {}  // slot 46 0x800EF304
    virtual bool IsEnableKyoro() const;                                     // slot 47 0x8017BC58
    virtual atn::Vector3 vfunc48() { return mPosition; }  // slot 48 0x800EF2F0 (GetTacViewPosition)
    virtual void GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const;  // slot 49 0x8017BDDC
    virtual atn::Vector3 GetMeteorCameraTargetOffset(float a) const;        // slot 50 0x8017C4C4
    virtual float GetMeteorCameraAddScale() const { return (GetConditionEffScale() - 1.0f) * 0.7f; }  // slot 51 0x800EF2B4
    virtual atn::Vector3 GetKagenuiTargetPosition(const CharaTask* a) const;  // slot 52 0x8017C52C
    virtual float GetKagenuiCameraAddScale() const { return (GetConditionEffScale() - 1.0f) * 0.5f; }  // slot 53 0x800EF270
    virtual float GetKagenuiTargetRotate(const atn::Vector3& a) const { return atn::GetRotationFromDirection(a).y; }  // slot 54 0x800EF080

    // Name and scope from the RTTI at 0x80190728 (boost::_bi::value<CharaTask::CONTROL_MODE>);
    // the enumerator names are unknown.
    enum CONTROL_MODE { CONTROL_MODE_2 = 2 };
    // Motions along the edge of a wall (0x80141674): plain numbers would give other code. The names are unknown.
    enum { MOTION_439 = 439, MOTION_440 = 440 };

    // Methods of CharaTask.cpp, by address; const only where the body shows it is possible. A real name is given where the RSO has one; the names of EquipArms,
    // ChangeArms and StartCharge are inferred from their signatures and bodies. Counts are callers in the game.
    void ControlAction();                                // 0x80139560, moves the character
    int fn_80138E1C(int a);                              // starts one of the motions 113 to 116 at random
    // The movement that the AI wants: how far the stick would be moved, the rotation and a factor for the speed.
    int fn_8013A4E8(float* length, atn::Vector3* rotation, float* speed);
    void fn_8013A258();
    void LoadRequest(const char* name);                  // reads the character file with this name
    // The steps of IsLoading: each reads some lines of the character file.
    void fn_801371AC();
    void fn_80137B78();                                  // only the MODEL_LOD lines
    void fn_80137E68(atn::Model* model, atn::CsvTab* csv);  // the rest of a MODEL line
    void fn_80137FC0();
    void fn_80138528();
    void fn_80148CC4(atn::Matrix3x4* matrix, const atn::NodeChunk& node, const atn::ModelNodeCallbackContext& context);
    int IsLoading();                                     // 0x8013655C, not 0 while loading; Query is its negation
    void fn_8013CB68(float a, const atn::Vector3& direction, float moveSpeed, int b);  // called by ControlActionSub
    // The same movement while mUnkFC0 is set: the direction of the steps and the rotation are separate.
    void fn_80140588(float a, const atn::Vector3& direction, float moveSpeed);
    void fn_801446F0();
    void fn_80141674(float a, const atn::Vector3& direction, float moveSpeed);
    void fn_801426A4(float a, const atn::Vector3& direction, float moveSpeed);
    void CalcBaseMatrix();  // 0x80144710, name in LastWorld_tools.rso, likely this one: position and rotation to the matrix of mModel
    void fn_80144F4C(float top, float bottom, int a, const atn::Texture* b);
    void fn_80147A18(int a);  // stores mUnk13F4 and gives it to the models
    void Update();                                       // 0x80145334, per-frame part of every LoopExecute, 118 calls
    void fn_80148B38(float a);  // a is not used
    DamageSphere* GetDamageSphere(int index);            // 0x80148B0C, name descriptive: one of mDamageSpheres, 0 out of range
    bool IsShieldShown();                                // inlined in DrawRegister, the name is descriptive
    void UpdateDamageInfos();                            // this and the next three are inlined in Update, names descriptive
    void UpdateDissolve();
    void EndDissolve();
    float GetDissolveHeight();
    void DrawRegister();                                 // 0x80149A30, the common part of every Draw, 59 calls
    void SetBaseMotion(int index, int motionNo);         // 0x8014C0B4, name descriptive: sets an entry of mUnk484 and its speed
    void fn_8014FD30();                                  // called after the common motions are set
    void fn_8014C228();                                  // sets the common motions with SetBaseMotion
    void fn_8014C540();
    void ChangeArms(int index, int a, int b);            // 0x8014DEE4, index in mArms
    void RemoveArms(int a);  // 0x8014EEC4, name descriptive
    void EquipArms(int kind, int id, int a);             // 0x8014F2B4
    // Starts the reaction to a hit; info may be 0.
    void fn_8015076C(int a, const atn::Vector3& direction, const atn::Vector3& b, int c, unsigned int flags, AttackInfo* info);
    void fn_80151448(AttackInfo& info);                  // the damage that every Damaged starts with
    bool IsUnkK() const;                                 // inlined in 0x801539E0: no weapon while it hides
    // Is the hit with this id and skill to be ignored: already counted, invincible, or in a mode that takes no damage.
    bool IsIgnoreHit(int id, const db::Skill* skill) const;  // 0x801533C8, name descriptive
    void fn_801539E0();
    void CheckFloor();  // inlined in 0x8013C564
    void fn_80150460(CharaTask* attacker, int count);  // stores the attacker of a combo
    void fn_80153698(const GameScene::HideWall& edge, int a);  // hides at an edge
    bool HasAiTarget() const;  // inlined in 0x80154C08, name descriptive
    bool fn_80153FD8(int side);  // stores mUnkC48 and starts its motion
    void fn_80154488();
    void fn_801546F4(int a, atn::Vector3 position, float b);  // the arguments are not used
    void fn_801561E4(const db::Skill* skill);
    // Shoots at a point.
    void fn_801562A0(const db::Skill* skill, const atn::Vector3& target, int a, float b, int c, int d,
                     const CharaTask* chara);
    int fn_80153B44();                                   // 0 to 3, which side of the hide point it is at
    void fn_80153FA0();
    void StartGuardMountle(const atn::Vector3& direction);
    void StartDive(const atn::Vector3& direction);  // 0x80155790, name descriptive: starts a ControlBase made by 0x801B0D88
    void fn_80154344();
    // Each attacks in the direction of a point; without a skill it takes the skill 200.
    void fn_80157444(const db::Skill* skill, const atn::Vector3& target, float distance);  // ControlAttackNext; the distance is not used
    void fn_8015783C(const db::Skill* skill, const atn::Vector3& target, float distance);  // ControlMultiAttack; the distance is not used
    void fn_80157C34(const db::Skill* skill, const atn::Vector3& target, float distance);  // ControlSideWallAttack; the distance is not used
    void fn_80154654(int a, int b);                      // stores mUnkC50 and mUnkC54 and looks up mUnk68
    void fn_8015495C(int a, int b, int c, int d);        // all four go to 0x8011BEB8 of mAIData
    void SetCrouch(int enable);                          // stores mUnk12A7_40
    bool fn_80158BB4();                                  // has the current motion reached its end
    float GetControlVFunc06();
    int fn_80158CA4();                                   // slot 7 of mControl, 0 without one
    void StartDamageReaction(const atn::Vector3& a, int b);  // 0x8015E4B0, name descriptive
    // Bound with boost::bind by the chr controls, whose RTTI gives the signatures; names unknown or descriptive.
    void StartKnockdown(const atn::Vector3& a, int b, int c);  // 0x8015E7A0, name descriptive
    int fn_8015EB2C() const;
    void StartGetUp();  // 0x8015ECC4, name descriptive
    void StartGuardCounter(const atn::Vector3& direction);  // 0x8015DEC0, name descriptive: starts a ControlBase made by 0x8018CEF8
    void StartRevival(int a);  // 0x8015EFAC, name descriptive
    void StartOneMotion(int motion, int a, int b, float c, float d);  // 0x80161570, name descriptive: chr::ControlOneMotion (0x801C3DCC); order inferred
    // Explosion of a skill (none for an id up to 0) at the position of target, attacked by attacker.
    void fn_80164454(int skillId, CharaTask* attacker, CharaTask* target, unsigned int flags);
    void fn_80164DCC(int a);
    void fn_801684A0();
    void fn_80168B1C();
    void StartCharge(const db::Skill* skill, int a, const atn::Vector3* b);  // 0x8016D74C
    void fn_8016DA4C();
    bool IsMainChara() const;                            // 0x8016E484, name in LastWorld_tools.rso, likely this one: is the kind of mCharaId (0x80219558) 0 to 6
    void SetVisible(int visible);                        // 0x8016E4C4, name descriptive: clears or sets bit 8 of mUnk54C
    const db::MotionSpeed* GetMotionSpeed(int motionNo) const;  // inlined in 0x8014C0B4, name descriptive
    void SetControlMode(int mode);                       // 0x8016E970
    void fn_8016EB48(int a, int b, int c);
    int IsSameSide(const CharaTask* other, int a) const;  // 0x8016F3D0, name descriptive: are both on the same side
    void MoveToWarpPoint(int a, int b);  // 0x8017039C, name descriptive
    void MoveToChara(CharaTask* target, float distance, int a);  // 0x80170A20, name descriptive: moves to the target; a distance below 0 keeps the default
    void fn_80167C34();                                  // starts ControlCdnRestoreSleep
    void MoveToPosition(const atn::Vector3& position, int flags, float rotationY, float distance);  // 0x80170F20, name descriptive: walks to a position
    void fn_80171DB0();
    void fn_801656A4(int time);                          // starts ControlLookAround, or its variant for the eggs
    bool fn_8017B3C0() const;
    void fn_8017B434();                                  // takes the nearest point of mUnk1400
    void fn_801750FC();
    atn::Sphere fn_80176548(const atn::Vector3& position) const;  // collision sphere of the character at a position
    void StartDragged(CharaTask* chara);
    void Deactivate();   // 0x801765D8, name descriptive
    void Activate();     // 0x80176ACC, name descriptive
    void fn_80176DFC(int a, int b, int c);               // stores bits 1, 2 and 4 of mMotionCommand's first word
    // Each starts a chr control, given in the comment.
    void fn_80162A08(const atn::Vector3& a, const atn::Vector3& b);               // ControlLadder
    void fn_80165F54(const atn::Vector3& a);                                      // ControlClimbDeck
    void StartSwapped();
    void fn_8016B8D4(const atn::Vector3& direction, int a, int b, int c);         // ControlPushedDown
    void fn_80154EC4(const atn::Vector3& a, int b);                               // ControlSwatTurn
    void fn_801551AC();                                                           // ControlCoverSlip
    void StartBackStep(const atn::Vector3& a, int b);                             // 0x80155A88, name descriptive: ControlBackStep
    void fn_80158EF0(int time);                                                   // ControlAttackSetup
    void fn_80159E9C();                                                           // ControlChaseAssist
    void fn_8015A184();                                                           // ControlChaseFollow
    void fn_80161B70(int motion, const atn::Vector3& a);                          // ControlOneMotionTransition
    void fn_80162720(const atn::Vector3& a, const atn::Vector3& b);               // ControlAlleyWay
    void fn_801638A0(const atn::Vector3& a, const atn::Vector3& b);               // ControlCrawling
    void fn_801681B0(const atn::Vector3& direction, int a, int b);                // ControlCdnPiyo
    void fn_8016D454(float a);                                                    // ControlTurnQuadruped
    void fn_8017518C();                                                           // ControlCannonThrow
    void StartRelease(int motionNo);                                              // 0x8015AC48, name descriptive: ControlRelease
    void fn_8015BAF0(atn::Matrix3x4* a, int b);                                   // ControlThrownAway
    void fn_8015C6A0();                                                           // ControlThreadRelease
    void fn_8015D5B0(const atn::Vector3 a, const atn::Vector3 b);               // ControlStickZanGurgCliff
    void fn_8016624C(int a);                                                      // ControlCdnStone
    void fn_80166A54();                                                           // ControlCdnRestoreParalyzed
    void fn_8016794C();                                                           // ControlCdnSleep
    void fn_80168824(int a);                                                      // ControlCdnPsycho
    void fn_80169F04(const atn::Vector3& position, float angle);                  // ControlGmkCoffinOpening
    void fn_8016A20C(const atn::Vector3& position, float angle, int a);           // ControlGmkCoffinOpen
    void fn_8016A814(float damage);                                               // ControlGmkTrapBat
    void fn_8016CAD0();                                                           // ControlAbsorbed
    void fn_8015802C(const db::Skill* skill, CharaTask* target);                  // ControlSwapAttack
    void fn_801591E8(const atn::Vector3& direction);                              // ControlWallUp at a wall
    void fn_8015A46C(const atn::Vector3& direction);                              // ControlKnockdown
    void fn_8015F568(const atn::Vector3& position, CharaTask* target, const db::Skill* skill);  // ControlChant
    void fn_80160170(const db::Skill* skill, CharaTask* target);                  // changes the skill of ControlChant
    void fn_80164B00(const AttractHateParam& param);                // starts to draw the hate
    void fn_80165284(CharaTask* chara);                             // reacts to a character that draws the hate
    void fn_80166544();                                             // ends condition 6
    // Inlined; without it 0x80167038 and 0x80167640 are too long to be inlined in 0x8014C540. The name is descriptive.
    void fn_80167038();                                             // ends condition 0x100
    void fn_80167640();                                             // ends condition 0x10000
    void fn_80167F1C();                                             // colors the screen
    void fn_80168048();                                             // undoes 0x80167F1C
    void fn_801696E0();                                             // ends mode 6, 0x3A
    bool fn_8016ADF4(const CharaTask* other) const;                 // can other change places with it
    bool fn_8016AFE8(const atn::Vector3& direction);                // changes places with the character in front of it
    int fn_8016DAB0() const;                                        // frames that the chant still takes
    void fn_8016DC14(CharaTask* chara, int silent);                 // sets the target of the player
    void SetType(int type);                                         // 0x8016DF3C, name descriptive: sets the type
    void fn_8016E5F0(int visible);                                  // shows or hides it, the weapons stay hidden
    float fn_8016E864() const;                                      // speed of the motions
    bool fn_8016F67C();                                             // is there a low wall in front of it
    void fn_8016F824(int id, int flags);                            // goes to a point of GameScene::mMovePointList
    void fn_8016FDCC(int id, int flags);                            // goes to a point of GameScene::mHidePointList
    void fn_80171420(CharaTask* target, int flags, float distance);  // goes to a character
    void fn_801718F8();                                             // starts to move with mPointMove
    int fn_80171F3C(const atn::Vector3& position, const atn::Vector3& direction);  // uses what is in front of it
    bool fn_801720AC(const atn::Vector3& position, const atn::Vector3& direction);  // climbs over a low wall or over a guard
    bool fn_801725EC(const atn::Vector3& position, const atn::Vector3& direction, CharaTask** result);  // climbs over a guard
    bool fn_80172EFC(const atn::Vector3& position, const atn::Vector3& direction);  // runs up a wall after it pushed against it for some frames
    bool fn_8017380C(const atn::Vector3& position, const atn::Vector3& direction);  // climbs a wall with the flag for it
    bool fn_80174104(const atn::Vector3& position, const atn::Vector3& direction);  // sits down at an edge
    bool fn_801749EC(const atn::Vector3& position, const atn::Vector3& direction);  // jumps where the ground ends
    void fn_8017547C(CharaTask* chara);                             // drags a character without HP
    void fn_80175A38();                                             // lets go of the character that it drags
    bool fn_80176428(int index) const;                              // does the skill with this number act on it, or any skill
    void fn_80175B18(float distance);                               // chooses what the head looks at; distance is squared
    void fn_80176E30();                                             // is the character surrounded
    int fn_801784BC(const SkillEffect* effect, int a);              // buffers the skill of the effect and the one that follows it
    void fn_80178BFC();                                             // updates mBufferedSkills and their effects
    void fn_80179AD0(unsigned int attributes, int visible);         // sets or clears attributes of the model, the weapons and the equipment
    bool fn_80179FA8() const;                                       // can it guard
    void fn_8017A33C(CharaTask* chara, int a);                      // carries the character on its back, or puts it down
    void fn_8017A504();                                             // starts to swim
    void fn_8017A5D8(int enable);                                   // starts or ends condition 0x800
    bool fn_8017A9A8() const;                                       // does the enemy use the AI for the attract state
    void fn_8017AD44(atn::SimpleVector<unsigned int>& files,
                     atn::SimpleVector<atn::CompositeIntensityTintMulti::Result*>& textures);  // adds the files (CRC of the name) and the textures of the character
    void fn_8017B1C4(const atn::SimpleVector<int>& points);         // sets mUnk1400
    void fn_8017C7F8(int a);                                        // changes the materials of the character and stores mUnk12AB_02
    atn::Vector3 fn_8017C9AC() const;                               // point on the view ray of the camera nearest to the character
    void fn_801588A0(const db::Skill* skill, const atn::Vector3& position);       // ControlHighJumpAttack
    void StartWallUp(const atn::Vector3& position, const atn::Vector3& direction);
    void fn_801595BC(atn::Matrix3x4* node, int a, int motionNo, int b);           // ControlCaught
    void fn_801598B4(CharaTask* chaser, int a, int b);                           // ControlChaseCaught
    void fn_80159BA4(CharaTask* a);                                               // ControlChaseCatch
    void fn_8015AF40(atn::Matrix3x4* node);                                       // ControlMatHold
    void fn_8015B238();                                                           // ControlMatHoldRelease
    void fn_8015B520();                                                           // ControlMatHoldDamage
    void fn_8015B808(const atn::Vector3& target, int a);                          // ControlThrown
    void fn_8015BDD8(atn::Matrix3x4* node, const atn::Vector3& a);                // ControlThrownAvoid
    void fn_8015C0C0(CharaTask* enemy, int a);                                    // ControlThreadCatch
    void fn_8015C3A8(CharaTask* enemy);                                                      // ControlThreadDead
    void fn_8015C988(CharaTask* enemy, const db::Skill* skill);                                    // ControlAbsorbedHP
    void fn_8015CC70(const atn::Vector3 a, const atn::Vector3 b, const atn::Vector3 c);  // ControlCliffhangZanGurg
    void fn_8015CF98(const atn::Vector3 a);                                      // ControlEndCliffhangZanGurg
    void fn_8015D2A0(const atn::Vector3 a, const atn::Vector3 b);               // ControlStickZanGurgStand
    void fn_8015D8C0(const atn::Vector3& direction, CharaTask* attacker, float b);              // ControlGuard
    void StartAvoid(const atn::Vector3& direction);                               // 0x8015E1B8, name descriptive: ControlAvoid
    void StartMagic(int a, float b);                                              // ControlMagic with mSkill
    void fn_8016125C(const SkillPack* pack, CharaTask* target, int motionNo, const char* node,
                     float frame);  // ControlUseSkill
    void StartOneMotionTarget(int motionNo, const atn::Matrix3x4* target, int a);  // 0x80161880, name descriptive: ControlOneMotionTarget
    void fn_80161E58();                                                           // ControlDuckUnderA
    void fn_80162140(const atn::Vector3& a, const atn::Vector3& b);               // ControlDuckUnderB
    void fn_80162428(const atn::Vector3& a);                                      // ControlDuckJoist
    void fn_80162CF0(const atn::Vector3& a, const atn::Vector3& b, float c);      // ControlConstrict
    void fn_80162FE8(const atn::Vector3& a, const atn::Vector3& b);               // ControlBumpHead
    void fn_801632D0(const atn::Vector3& a, const atn::Vector3& b);               // ControlStepOn
    void fn_801635B8(const atn::Vector3& a, const atn::Vector3& b);               // ControlThroughRope
    void fn_80163B88(const atn::Vector3& a, const atn::Vector3& b);               // ControlDiveIntoWater
    void fn_80163E70(CharaTask* beast);                                           // ControlRideBeast
    void fn_80164168(int time, int skillId);                                    // ControlBoundShade
    void fn_801644D4(const atn::Vector3 position, CharaTask* target);            // ControlJumpAt
    void fn_801647BC();                                                           // ControlAttractHateCharge
    void fn_80164F54(int time);                                                   // ControlDetect
    void fn_80165C5C(int skillId, const atn::Vector3& a, const atn::Vector3& b);  // ControlShoot
    void fn_8016676C();                                                           // ControlCdnParalyzed
    void fn_80166D3C(int a);                                                      // ControlCdnBetray
    void fn_80167344(int a);                                                      // the same, for condition 0x10000
    void fn_8016939C(int a, float b, int flags);                                  // ControlCliffhang
    void fn_801698E4(const atn::Vector3& a);                                      // ControlFallDead
    void fn_8016A504(const atn::Vector3& position, const atn::Vector3& rotation);  // ControlGmkCoffinGetUp
    void fn_8016AB0C(GimmickCommon* gimmick, Np131LivingArmor* armor);            // ControlGmkBreakArmor
    // Starts ControlPushedAvoid after several pushes. Inlined in 0x8013CB68, where the direction is a temporary that is
    // calculated before the tests; the name is descriptive.
    void AddPush(const atn::Vector3& direction, CharaTask* other);
    void fn_8016BBCC(const atn::Vector3& direction, int time, int motionNo);      // ControlOttotto
    void StartStool();
    void fn_8016BEDC(CharaTask* enemy, atn::Vector3 offset);               // ControlThrust
    void StartSingleThrust(CharaTask* enemy, atn::Vector3 offset);         // ControlThrust without repeats, removed by the linker
    void fn_8016C1E0(CharaTask* enemy);                                           // ControlThrustForCrab
    void fn_8016C4D8(Em302Kraken* kraken, const atn::Vector3 position);               // ControlThrustForKraken
    void fn_8016C7D8(CharaTask* enemy);                                           // ControlStickByQuark
    void fn_8016CDB8(int time, int a);                                            // ControlStagger
    void fn_8016D0A0(int a);                                                      // ControlSlip
    void fn_80174E04(gmk::Cannonball* ball);                                      // ControlCannonLift
    void SetProgramControl(chr::ControlBase* control);   // 0x80178208
    const db::Skill* FindBufferedSkill(int id) const;  // inlined in 0x80152A24
    const db::Skill* FindBufferedSkill(int id, unsigned int a) const;  // inlined in 0x801789D8, name descriptive
    bool HasBufferedSkill(int id, unsigned int a) const;  // 0x801789D8, name descriptive: is there an entry of mBufferedSkills
    // Adds an entry to mBufferedSkills, or changes the one with the same skill whose user is on the side of chara.
    bool AddBufferedSkill(const db::Skill* skill, const db::SkillBase* a, int b, CharaTask* chara, int c);  // 0x80178668, name descriptive
    bool RemoveBufferedSkill(const db::Skill* skill, const CharaTask* chara);  // 0x80178864, name descriptive: removes an entry of mBufferedSkills
    void fn_80178A6C();
    int fn_80179A34() const;                             // number read from the id name of mUnk60
    int fn_80179AB4() const;                             // kind of the id name of mUnk60 (0x80208748)
    unsigned int GetColliMask() const;                   // 0x80179D44, name descriptive: collision mask for mType
    void fn_80288E30(float a) { mUnk56C = a; }  // 0x80288E30, its callers do not inline it
    void fn_8017A300(CharaParam* param);                 // stores mParam and initialises mStatus again
    void fn_8017AC2C();                                  // plays the effect 0x80106680 of BattleTask
    void fn_8017AC3C(CharaTask* chara);                  // stores mUnk13FC
    bool fn_8017C974() const;

    void fn_8014C468();                                  // sets the motion 0 for the weapon
    void fn_8014EE48();                                  // takes the second weapon of a character with two
    void fn_8014EF48();                                  // puts the weapons at the nodes of the hands
    void fn_8014F4FC(int kind, int id);                  // removes a weapon from mArms
    void fn_8014F5D4(int index, int kind, int id);       // replaces the weapon at index
    void fn_8014F698(int kind, int id, int notify);      // creates mUnk678, and mUnk67C for the other hand
    void fn_8014F960(int notify);                        // drops mUnk678 and mUnk67C
    bool fn_8014FB60();
    void EquipProtector(int kind, int number, int a);    // creates an element of mUnk680
    void SetProtector(int kind, Protector* protector);   // replaces an element of mUnk680
    int IsLoadingArms();                                 // 0x8014FAD0
    int IsLoadingParts();                                // inlined in 0x8013655C, name descriptive
    void CreatePartsMatrixMap();                         // inlined in 0x8013655C, name descriptive
    void DisablePartsShadow();                           // inlined in 0x8013655C, name descriptive
    void EnablePartsShadow();                            // inlined in 0x80145334, name descriptive
    const char* GetCharaIdName() const;                  // 0x8017C904, "ch%04d_%02d" in a static buffer
    // Is mUnk648 a weapon of category 0, 1 or 2 (Arms +0x04).
    bool fn_8014FCC4() const;
    bool fn_8014FCE8() const;
    bool fn_8014FD0C() const;
    int fn_8015487C() const;                             // kind of the character for its AI, 0 to 5
    void fn_80154C08();
    int fn_8015061C(const CharaTask* chara) const;
    bool fn_80154E38(const CharaTask* other) const;
    bool fn_80155D70() const;                            // is it in the first 30 frames of mode 6, 2
    bool fn_80156120(const CharaTask* other) const;      // is other within 45 degrees of the direction it looks in
    atn::Vector3 fn_80158E1C();                          // slot 4 of mControl, (0, 0, 1) without one
    void fn_8016034C();                                  // as fn_8016DA4C, then StartDropDown
    void fn_80164D24();                                  // counts the timers of mAttractHateParam down
    int fn_80164EF4() const;                             // rest of the time of the attracted hate
    void fn_80166760();                                  // starts the timer mUnkF94
    // Each forwards to the effect function of BattleTask, mostly with mModel as key and as model.
    void fn_80168170();
    void fn_80168190();
    void fn_80168788();
    void fn_801687D8();
    void fn_80168E04();
    void fn_80168E60();
    void fn_80168E80();
    void fn_80168EA0();
    void fn_80168EC0();
    void fn_80168F3C();
    // Both calculate the parameters of mStatus again.
    void fn_80168F5C();
    void fn_80168F94();
    bool fn_8016A7EC() const;                            // not in mode 6, 0x5D
    bool fn_8016D3F8() const;                            // mode 6, 0x63, or 0x27 with motion 0x8E
    bool fn_8016DCD4() const;                            // can it act
    bool fn_8016DDB0(int a) const;                       // is it in its normal mode; a leaves out fn_8016DCD4
    void fn_8016E71C(int a, int b);
    void fn_8016E800(int a);
    bool IsSameSideType(int type) const;  // 0x8016F368, name descriptive: is that type on the same side
    // mUnkFE8: the characters that attack this one.
    bool HasAttacker(const CharaTask* chara) const;  // 0x8016F4D8, name descriptive: is it in the list
    int GetAttackedMax() const {  // inlined, name descriptive
        int max = mAttackedMax;
        if (mUnk12A9_01) {
            max *= 2;
        }
        return max;
    }
    bool AddAttacker(CharaTask* chara);                  // 0x8016F530, name descriptive: puts it in the list, false if there is no room
    bool RemoveAttacker(const CharaTask* chara);         // 0x8016F5EC, name descriptive: takes it out of the list
    void ClearAttackers();                               // 0x8016F634, name descriptive: clears the list
    bool fn_80175AEC() const;                            // mode 6, 0x74 to 0x77
    bool fn_8017639C(SkillEffect* effect);               // puts it in mUnk120C, false if there is no room
    bool fn_801763E0(const SkillEffect* effect);         // takes it out of mUnk120C
    atn::Vector3 GetStickRotation();                     // 0x80178018, name descriptive: rotation of the stick, mRotation if it is hardly moved
    float GetStickLength();                              // 0x80178078, name descriptive: how far the stick is moved
    atn::Vector3 fn_80178088() const;                    // slot 3 of mControl, mPosition without one
    atn::Vector3 fn_80178164() const;
    atn::Vector3 GetCapsuleCenter() const;  // 0x801781B0, name descriptive: centre of mColliCapsule
    int fn_80179730(const db::Skill* skill, int a);
    int fn_801799BC();                                   // fn_80179730 for every entry of mBufferedSkills
    bool fn_80179EBC(int voice) const;                   // may it say that now
    void fn_80179F98(int a);                             // stores mUnk1384 and starts the timer mUnk1380
    int fn_8017A160();                                   // slot 11 of mControl in mode 6, 0 without one
    int fn_8017A228(int a);                              // slot 12 of mControl in mode 6, -1 without one
    int fn_8017A450();                                   // slot 10 of mControl, 0 without one
    void fn_8017ABD4(int number);                        // looks up mUnk68[1]
    int fn_8017AC08() const;                             // number of mUnk68[1]
    float fn_8017AC24() const;
    void fn_8017AC44(int clear);                         // stops moving; clear also clears mUnk13FC
    bool fn_8017B16C() const;
    void fn_8017BC4C();                                  // no entry of mUnk1400
    bool fn_8017C9A0() const;                            // bit 0x10 of mUnk54C
    bool fn_8017CB2C() const;

    // Weak functions in the game: small functions inline them, large ones call them. The names are in the RSO;
    // the member behind each is inferred.
    atn::Model* GetModel() { return &mModel; }                      // 0x8000DD0C
    const atn::Model* GetModel() const { return &mModel; }          // 0x800F84C8
    CharaStatus* GetStatus() { return &mStatus; }                   // 0x800F52F0
    CharaAIData* GetAIData() { return &mAIData; }                   // 0x800F530C
    const atn::Vector3& GetUnkF6C() const { return mUnkF60.mUnk0C; }  // inlined in 0x80387548 and 0x8038BD78
    const UnkF60& GetUnkF60() const { return mUnkF60; }  // 0x803D6FDC, weak; also inlined in 0x80387548
    float GetUnk570() const { return mUnk570; }  // inlined in 0x803CB044; the name is descriptive
    void SetUnk6B8(const atn::Vector3& a) { mUnk6B8 = a; }  // inlined in the constructor of ControlJump; the name is descriptive
    void SetUnk570(float a) { mUnk570 = a; }     // inlined in 0x801A90E4; the name is descriptive
    float GetMoveSpeed() const { return mMoveSpeed; }  // inlined in 0x8039F9A4; the name is descriptive
    int GetUnk58() const { return mScriptID; }                        // inlined in 0x8054A0A0 and 0x803EE45C; the name is descriptive
    void fn_8000DCFC(int no) { mScriptID = no; }                      // 0x8000DCFC
    int GetCharaId() const { return mCharaId; }                     // 0x8000D9F8
    const atn::Vector3& GetUnk5A4() const { return mUnk5A4; }
    const atn::Vector3& GetPosition() const { return mPosition; }   // 0x8013C38C
    const atn::Vector3& fn_803727D4() const { return mScale; }      // 0x803727D4
    const atn::Vector3& GetDirection() const { return mRotation; }  // 0x8012A1B8
    CharaSightControl& fn_80373094() { return mSightControl; }      // 0x80373094
    chr::ControlBase* fn_80318F90() const { return mControl.get(); }  // 0x80318F90
    bool IsPlayer() const { return mType == 0; }                    // 0x800F7F80

    // Weak functions in the game, names unknown or descriptive.
    atn::Vector3 GetFront() const {  // 0x8014052C, name descriptive: direction that the character looks in
        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
        direction.Transform(atn::RotMatrixY(mRotation.y));
        return direction;
    }
    int GetType() const { return mType; }
    bool HasPoint() const { return mUnk140C >= 0 && mUnk12AA_40; }  // descriptive name, inlined in 0x8011CD84
    bool IsUnkF() const { return mType == 1 || mType == 4; }    // 0x800F7F60
    int GetUnk12A4_10() const { return mUnk12A4_10; }           // 0x800F5300
    unsigned int GetUnk12A5_40() const { return mUnk12A5_40; }           // 0x803D70A8
    int GetUnk12A4_02() const { return mUnk12A4_02; }           // inlined at 0x80246DA4 and 0x802474D8
    int GetActionMode() const { return mActionMode; }           // 0x80382A00
    int GetUnkC48() const { return mUnkC48; }                   // 0x8038B648
    chr::ControlBase* GetControl() const { return mControl.get(); }  // 0x80387540
    int GetCtrlMode() const { return mCtrlMode; }               // 0x80267B20
    int GetUnk560() const { return mUnk560; }                   // 0x80267B28
    int GetUnkF94() const { return mUnkF94; }                   // 0x805ABD70
    // The part of the timer mUnkF94 that is over. Inlined in 0x80189B28 (order of the constants), descriptive name.
    float GetUnkF94Rate() const { return 1.0f - (float)mUnkF94 / (float)mUnkF98; }
    bool IsUnkG() const { return mType == 2; }                  // 0x8013A158
    CharaTask* GetUnkFC0() const { return mUnkFC0; }            // 0x8013C478
    int GetUnk12A4_80() const { return mUnk12A4_80; }           // 0x8013C3A8
    // Inlined in BattleTask::Throw (0x800F8574), descriptive name.
    void AddUnk12CC(float value) {
        float next = mUnk12CC + value;
        if (next > 1.0f) {
            next = 1.0f;
        }
        mUnk12CC = next;
    }
    unsigned int GetUnkFD8() const { return mAttractHateParam.mUnk10; }  // inlined in 0x80103FD4, descriptive
    unsigned int GetUnk138C() const { return mUnk138C; }        // inlined in 0x80103FD4
    int GetUnk12A5_01() const { return mUnk12A5_01; }           // descriptive
    int GetUnk12A7_40() const { return mUnk12A7_40; }           // 0x801479D8
    bool IsUnkE() const;                                        // 0x80160324

    int GetUnk484(int index) const { return mUnk484[index]; }          // 0x801370B8
    int GetUnk12A4_08() const { return mUnk12A4_08; }                  // 0x80139E90
    bool HasUnk1208() const { return mUnk1208 != 0; }                  // 0x80139E9C
    gmk::Cannonball* GetUnk1208() const { return mUnk1208; }           // inlined in 0x801A10CC
    int GetUnk12A6_08() const { return mUnk12A6_08; }
    int GetUnk12A7_08() const { return mUnk12A7_08; }                  // 0x80139EB0
    int GetUnk12A5_04() const { return mUnk12A5_04; }                  // inlined in 0x8000F1EC
    bool HasUnk13FC() const { return mUnk13FC != 0; }                  // inlined in 0x8000FAE8
    bool HasUnkF50() const { return mUnkF50 != 0; }                    // inlined in 0x80145334
    int GetArms() const { return mUnk674; }                            // inlined in 0x801CF3C0, name descriptive
    bool HasArms() const { return mUnk674 >= 0; }                      // inlined in 0x80149A30, name descriptive
    bool HasUnkF54() const { return mUnkF54 != 0; }                    // 0x80139EBC
    int GetUnk12A7_20() const { return mUnk12A7_20; }                  // 0x80139ED0
    int GetUnk12A7_10() const { return mUnk12A7_10; }                  // 0x80139EDC
    int GetUnk54C_40() const { return (mUnk54C >> 6) & 1; }            // 0x80139EE8
    bool fn_80139F04() const { return mUnk1400.size() >= 2; }          // 0x80139F04
    int GetUnkC54() const { return mUnkC54; }                          // 0x80139EFC
    int GetPrevCtrlMode() const { return mPrevCtrlMode; }              // 0x8013A150
    bool CheckFlag(unsigned int mask) const { return (mUnk54C & mask) == mask; }  // 0x8013C404, name descriptive
    void ClearUnk54C(unsigned int mask) { mUnk54C &= ~mask; }          // inlined in 0x803F9624, name descriptive
    float GetUnk5B0() const { return mUnk5B0; }                        // 0x8013C42C
    float GetUnk5B4() const { return mUnk5B4; }                        // inlined in 0x8017C4C4, name descriptive
    bool fn_8013C444() const { return mUnk640 <= 0; }                  // 0x8013C444
    Arms* GetUnk648() const { return mUnk648; }                        // 0x8013C458
    Arms* fn_803D71D4() const { return mUnk648; }                      // 0x803D71D4, weak, the same code
    void SetUnk12A7_20(int a) { mUnk12A7_20 = a; }                     // 0x8013C460
    void SetUnk12A7_10(int a) { mUnk12A7_10 = a; }                     // 0x801C1050
    void SetUnkFC0(CharaTask* a) { mUnkFC0 = a; }                      // 0x8013C470
    bool IsUnkM() const { return GetUnk12A4_80() && mUnkC48 != 0; }    // inlined in 0x80151448 and 0x801829B4
    bool IsUnkL() const { return mType == 3; }                         // 0x80140518
    bool IsUnkN() const {
        bool result = true;
        if (mType != 0 && mUnk12A5_40 != 1) {
            result = false;
        }
        return result;
    }      // inlined in 0x80149A30
    // Inlined in 0x80145334, which compares the two ids one by one; the names are unknown.
    bool IsUnkO() const { return mCharaId == 700022; }
    bool IsUnkP() const { return mCharaId == 700023; }
    // Inlined in 0x80149A30, the name is descriptive.
    bool IsPartVisible(int kind) const {
        return (mUnk6A0 & (1u << kind)) == (1u << kind);
    }
    int GetUnk12A7_04() const { return mUnk12A7_04; }                  // 0x80148334
    int GetUnk12A4_40() const { return mUnk12A4_40; }                  // 0x8014969C
    int GetUnk12AA_02() const { return mUnk12AA_02; }                  // inlined in 0x801004FC
    const atn::Vector3& GetUnk574() const { return mUnk574; }
    void SetUnk574(const atn::Vector3& a) { mUnk574 = a; }  // inlined in chr/ControlDamage.cpp
    void fn_80198514(const atn::Vector3& a) { mUnk6B8 = a; }    // 0x80198514
    atn::static_vector<Arms*, 8>& fn_80266FA4() { return mArms; }  // 0x80266FA4

    // Inlined in 0x8013CB68 (0x80140588 has it written out), the name is descriptive: how much of the angle it turns by in one frame.
    float GetTurn(float angle) const {
        float rate = mUnk56C;
        if (mUnk12A7_08 && CheckFlag(0x200000)) {
            rate *= 0.1f;
        }
        float scale = atn::Abs(angle / (float)M_PI);
        scale *= 0.75f;
        rate *= 1.0f + scale;
        angle *= rate;
        return angle;
    }

    // Inlined in 0x80157444 and its two neighbours, the name is descriptive.
    void SetSkill(const db::Skill* skill) {
        mPrevSkill = mSkill;
        mSkill = skill;
    }

    // Inlined setters, names unknown. The constructors at 0x801B409C and 0x801B4238 and
    // 0x8019A524 load the owner after the argument, as a call to an inline function does.
    void SetPosition(const atn::Vector3& position) { mPosition = position; }
    void SetRotation(const atn::Vector3& rotation) { mRotation = rotation; }
    void SetUnk560(int a) { mUnk560 = a; }
    void ClearUnk580() {  // inlined in chr/ControlPushed.cpp, name descriptive
        mUnk580 = 0.0f;
        mUnk584 = 0.0f;
    }
    void ClearUnk12BC() {  // inlined in chr/ControlPushed.cpp, name descriptive
        mModel.ClearMotion(3, 0.0f);
        mUnk12BC = -1;
    }
    void fn_802657FC(int mode) { mActionMode = mode; }  // 0x802657FC
    int fn_804E6510() const { return mUnk12A6_80; }                              // 0x804E6510
    void SetUnk12A6_80(int a) { mUnk12A6_80 = a; }                               // 0x804D5F5C
    void fn_804D63AC(int a) {                                                    // 0x804D63AC
        if (a) {
            mUnk54C |= 0x10;
        } else {
            mUnk54C &= ~0x10;
        }
    }
    const CharaParam* GetParam() const { return mParam; }                        // 0x804D63DC
    const AiParam* GetUnk64() const { return mUnk64; }                 // inlined in 0x8001794C and 0x80014A5C
    // Counter for work that is not done in every frame, inlined in 0x8013CB68 and 0x80145334. The name is descriptive.
    int GetUpdateCount() const { return mUnk1390 + mUnique; }
    int GetUnk80() const { return mUnique; }                            // inlined in 0x8001794C
    Protector* GetUnk680(int index) const { return mUnk680[index]; }                // 0x804D63EC
    void SetIdTable(const db::CharaIdTable* table) { mUnk60 = table; }           // 0x804D6488
    const db::CharaIdTable* GetIdTable() const { return mUnk60; }                // 0x803D7100
    void SetUnkF14(int a) {                                                      // 0x804D6490
        mUnkF18 = mUnkF14;
        mUnkF14 = a;
    }
    atn::ColliCapsule* GetColliCapsule() { return &mColliCapsule; }              // 0x80198C00
    const atn::Vector3& GetUnk13B8(int index) const { return mUnk13B8[index]; }  // 0x804E8094
    int GetUnkC4C() const { return mUnkC4C; }                                    // 0x804E80A4
    float GetUnk13D0(int index) const { return mUnk13D0[index]; }                // 0x804E80AC
    int GetUnk524() const { return mUnk524; }                                    // 0x804E80BC
    float GetUnk588() const { return mUnk588; }                                  // 0x804E80C4
    // Inlined in 0x804EE4F4 and 0x804F2454, the names are descriptive.
    void SetUnk13D8(const atn::Vector3& a) { mUnk13D8 = a; }
    void SetUnk13E8(const atn::Vector3& a) { mUnk13E8 = a; }
    void SetUnkFA4(const atn::Vector3& a) { mUnkFA4 = a; }
    const atn::Vector3& GetUnkFA4() const { return mUnkFA4; }                    // 0x804E81C8
    void AddUnk54C(int flags) { mUnk54C |= flags; }  // 0x803396EC
    void SetUnkJ(int a) {                            // 0x80339F34, see IsUnkJ
        if (a) {
            mUnk54C |= 0x2000;
        } else {
            mUnk54C &= ~0x2000;
        }
    }
    void SetUnk580(float a, float b) {  // 0x8018B87C loads the owner once
        mUnk580 = a;
        mUnk584 = b;
    }
    void SetUnkF1C(atn::Matrix3x4* a) { mUnkF1C = a; }  // the destructor at 0x801993EC
    atn::Matrix3x4* GetUnkF1C() const { return mUnkF1C; }

    // Weak, called by 0x803D2A6C.
    // Inlined in 0x80109950 (register use) and used in Em315Coffin, the name is descriptive.
    atn::static_vector<SurroundChara, 8>& GetSurroundCharas() { return mSurroundCharas; }
    const atn::SimpleVector<DamageSphere>& GetDamageSpheres() const { return mDamageSpheres; }  // 0x803D6EB8
    bool HasUnk648() const { return mUnk648 != 0; }                                          // 0x803D7028
    float GetUnkFB8() const { return mUnkFB8; }                                              // 0x803D707C
    void SetUnkFB8(float a) { mUnkFB8 = a; }                                                 // inlined in 0x804CF640
    void SetUnkFBC(float a) { mUnkFBC = a; }                                                 // inlined in 0x804CF640
    float GetUnkFBC() const { return mUnkFBC; }                                              // 0x803D7074
    int GetUnk12A4_04() const { return mUnk12A4_04; }                                        // 0x803D6EAC
    int GetUnk1374_80() const { return (mUnk1374 >> 7) & 1; }                                // 0x803D719C

    // Inlined checks, names unknown. The same code is at 0x801AE6D4 and 0x80441F50.
    int IsVisible() const { return !((mUnk54C & 8) == 8); }  // inlined at 0x80251A30, see SetVisible
    bool HasUnkC48() const { return mUnk12A4_80 && mUnkC48 != 0; }  // descriptive
    // The change of mUnk6B8 in one frame. Inlined in the functions that move a character, the name is descriptive.
    static atn::Vector3 GetBrake(const atn::Vector3& push, float step) {
        return atn::Vector3(push.x * MIN(1.0f, (1.0f - 0.8f) * step), push.y * MIN(1.0f, (1.0f - 0.8f) * step),
                            push.z * MIN(1.0f, (1.0f - 0.8f) * step));
    }
    bool IsUnkA() const { return !IsFreezeTask() && !IsDeletedTask(); }
    bool IsUnkI() const { return (mStatus.mCondition & 0x20) == 0x20; }  // condition 5
    bool IsUnkB() const { return IsUnkA() && !IsUnkI(); }
    int IsUnkQ() const { return IsFreezeTask() || IsDeletedTask(); }  // inlined in 0x8056B3D8
    bool IsUnkJ() const { return (mUnk54C & 0x2000) == 0x2000; }  // set when the HP is used up (0x803112F8)
    int IsUnkC() const { return mCtrlMode == 6 && mUnk560 == 0x1C; }
    // Inlined in 0x803A4568, the name is descriptive. The version that is not const uses the operator[] at 0x80339F24:
    // it stands in front of SetUnkJ behind EnemyQuarkSecond::LoopExecute, so a header mentions it before.
    const EquipItemData* GetProtector(int index) const { return index < (int)mProtectors.size() ? mProtectors[index] : 0; }
    EquipItemData* GetProtector(int index) { return index < (int)mProtectors.size() ? mProtectors[index] : 0; }

    // Inlined in at least 7 places, always these two steps (0x8030C1F8, 0x80246D90, 0x802474C8, 0x802C68DC,
    // 0x802D6EFC, 0x802DD938, 0x802DDAF8). The name is descriptive.
    void ResumeTask() {
        SetTaskPause(0);
        if (GetUnk12A4_02()) {
            mUnk12A4_02 = 0;
        }
    }

    // Inlined getters: 0x801953B8 and 0x801C7918 only match when the value comes from a call.
    const db::Skill* GetSkill() const { return mSkill; }
    int GetUnkFB4() const { return mUnkFB4; }
    bool IsUnkH() const { return mUnk140C >= 0 && mUnk12AA_40; }  // 0x8011CE40 and 0x805A4534
    bool IsUnkD() const { return IsUnkB() && !IsUnkC(); }  // 0x8013C480 where it is not inlined
    // The same check through IsUnkQ, inlined in 0x8041BAC0, 0x80417F40, 0x805AE5EC and 0x80258CE4: the code differs from IsUnkD.
    // The name is descriptive.
    bool IsAlive() const { return !IsUnkQ() && (mStatus.mCondition & 0x20) != 0x20 && !IsUnkC(); }

    // The same check as IsUnkD, but both task flags are tested directly. Inlined twice in 0x80548E74; the names are
    // descriptive.
    bool IsTaskActive() const { return (mFlags & 4) != 4 && (mFlags & 1) != 1; }
    bool IsActiveChara() const { return IsTaskActive() && !IsUnkI() && !IsUnkC(); }

    // The members are public because code outside the class hierarchy (the chr controls,
    // the managers, Event::Actor, the camera) loads and stores them directly.
    int mType;                              // +0x48, constructor argument 2
    int mUnk4C;                             // +0x4C, constructor argument 2 again
    int mCharaId;                           // +0x50, constructor argument 3; files are "ch%04d_%02d" of id / 100, id % 100
    atn::MindowsScopePtr mMindowsFolder;    // +0x54, debug folder, removed by the destructor (0x80136508)
    int mScriptID;                             // +0x58, number shown after the name ("%s [%d]")
    CharaParam* mParam;                     // +0x5C, looked up by name (0x8020A81C)
    const db::CharaIdTable* mUnk60;         // +0x60, record for mCharaId (0x8020924C)
    const AiParam* mUnk64;                  // +0x64, one of mUnk68 (0x80154C08)
    const AiParam* mUnk68[5];               // +0x68, results of 0x80204E04
    const db::VoiceTable* mUnk7C;           // +0x7C, result of 0x8021FC00, sizeof 0x17C
    int mUnique;                             // +0x80
    atn::LH_Binary mUnk84;                  // +0x84
    atn::LH_MotionSet mMotionSet;           // +0x8C
    atn::LH_MotionSet mMotionSetEx;         // +0x98
    atn::LH_Binary mUnkA4;                  // +0xA4
    int mUnkAC;                             // +0xAC, load state (0, 1, 3)
    // atn::Model, sizeof 0x3D0, constructor 0x80096E94 and destructor 0x800971D4.
    atn::Model mModel;                      // +0xB0
    atn::ModelMaterialSet* mUnk480;         // +0x480, owned
    int mUnk484[31];                        // +0x484, motion ids
    atn::Vector3 mUnk500;                   // +0x500, scaled as a vector at 0x8026FF60
    float mUnk50C;                          // +0x50C
    int mUnk510;                            // +0x510
    float mPresetMotionSpeedRatio;          // +0x514
    const atn::Motion* mUnk518;             // +0x518, motion of the set 0 at the last update
    float mUnk51C;                          // +0x51C
    int mUnk520;                            // +0x520, node index found by name, initially -1
    int mUnk524;                            // +0x524, node index found by name
    atn::Vector3 mPosition;                 // +0x528, debug label "position"
    atn::Vector3 mRotation;                 // +0x534, debug label "rotation"
    atn::Vector3 mScale;                    // +0x540, debug label "scale"
    unsigned int mUnk54C;                   // +0x54C, bit flags; bit 2 has the debug label "invincible"
    atn::Vector3 mUnk550;                   // +0x550, copy of mPosition
    int mCtrlMode;                          // +0x55C, debug label "ctrlMode"
    int mUnk560;                            // +0x560, second value stored with mCtrlMode
    int mPrevCtrlMode;                      // +0x564, mCtrlMode before the last change
    float mMoveSpeed;                       // +0x568, debug label "moveSpeed"
    float mUnk56C;                          // +0x56C
    float mUnk570;                          // +0x570
    atn::Vector3 mUnk574;                   // +0x574
    float mUnk580;                          // +0x580
    float mUnk584;                          // +0x584
    float mUnk588;                          // +0x588
    int mActionMode;                        // +0x58C, debug label "ActionMode"
    int mUnk590;                            // +0x590, motion handle returned by 0x800F8548
    int mUnk594;                            // +0x594
    int mUnk598;                            // +0x598
    unsigned char mUnk59C;                  // +0x59C
    unsigned char mUnk59D;                  // +0x59D
    unsigned char mUnk59E;                  // +0x59E
    unsigned char mUnk59F;                  // +0x59F
    float mUnk5A0;                          // +0x5A0
    atn::Vector3 mUnk5A4;                   // +0x5A4, collision centre relative to mPosition
    float mUnk5B0;                          // +0x5B0, collision radius
    float mUnk5B4;                          // +0x5B4, collision height
    // atn::ColliCapsule, sizeof 0x58 (vtable 0x80777630).
    // Inside it: +0x5C0 flags, +0x5C4 owner (this), +0x5F4 start, +0x600 end, +0x60C radius.
    atn::ColliCapsule mColliCapsule;        // +0x5B8
    int mUnk610;                            // +0x610, counter
    atn::Sphere mUnk614;                    // +0x614, sphere at the lower end of mColliCapsule (0x8014DC28 passes it as a Sphere)
    atn::SimpleVector<DamageSphere> mDamageSpheres;  // +0x624
    int mUnk630;                            // +0x630, counter
    int mUnk634;                            // +0x634
    const db::Skill* mSkill;                // +0x638, looked up by id (0x80219E6C)
    const db::Skill* mPrevSkill;            // +0x63C, previous mSkill
    int mUnk640;                            // +0x640, timer
    int mUnk644;                            // +0x644
    Arms* mUnk648;                          // +0x648, one of mArms
    Arms* mUnk64C;                          // +0x64C, one of mArms
    atn::static_vector<Arms*, 8> mArms;     // +0x650
    int mUnk674;                            // +0x674, index, initially -1
    Arms* mUnk678;                          // +0x678, owned
    Arms* mUnk67C;                          // +0x67C, owned
    boost::array<Protector*, 8> mUnk680;    // +0x680, owned objects (destructor 0x805638C0)
    int mUnk6A0;                            // +0x6A0
    atn::static_vector<EquipItemData*, 4> mProtectors;  // +0x6A4, the PROTECTOR and EQUIP lines (0x801371AC)
    atn::Vector3 mUnk6B8;                   // +0x6B8
    int mUnk6C4[3];                         // +0x6C4, never written by the constructor and no access seen; type unknown
    atn::static_vector<DamageInfo, 32> mDamageInfos;  // +0x6D0
    CharaStatus mStatus;                    // +0x7D4
    int mUnkC10;                            // +0xC10
    atn::Vector3 mUnkC14;                   // +0xC14
    // +0xC20..+0xC48 is filled from one hide point record by 0x80153698.
    atn::Vector3 mUnkC20;                   // +0xC20
    atn::Vector3 mUnkC2C;                   // +0xC2C
    int mUnkC38;                            // +0xC38, one-based index
    int mUnkC3C;                            // +0xC3C, one-based index
    int mUnkC40;                            // +0xC40
    unsigned int mUnkC44;                            // +0xC44
    int mUnkC48;                            // +0xC48
    int mUnkC4C;                            // +0xC4C, counter
    int mUnkC50;                            // +0xC50, starts as the constructor's argument 2
    int mUnkC54;                            // +0xC54
    CharaAIData mAIData;                    // +0xC58
    int mUnkF14;                            // +0xF14
    int mUnkF18;                            // +0xF18, previous mUnkF14
    atn::Matrix3x4* mUnkF1C;                // +0xF1C, copied by 0x80199AFC, written by 0x801A9B80, not owned
    atn::Matrix3x4 mUnkF20;                 // +0xF20
    CharaTask* mUnkF50;                     // +0xF50
    CharaTask* mUnkF54;                     // +0xF54
    int mUnkF58;                            // +0xF58, counter
    int mUnkF5C;                            // +0xF5C, counter
    UnkF60 mUnkF60;                         // +0xF60
    CharaTask* mUnkF7C;                     // +0xF7C
    boost::scoped_ptr<chr::ControlBase> mControl;  // +0xF80. 0x800EE4D8 and 0x80158CA4 test it through a pointer to
                                            //        member, as the boost class does; get is 0x800E6104
    int mUnkF84;                            // +0xF84, timer
    atn::Vector3 mUnkF88;                   // +0xF88
    int mUnkF94;                            // +0xF94, timer reset from mUnkF98
    int mUnkF98;                            // +0xF98
    int mUnkF9C;                            // +0xF9C, timer
    int mUnkFA0;                            // +0xFA0
    atn::Vector3 mUnkFA4;                   // +0xFA4
    int mUnkFB0;                            // +0xFB0, timer
    int mUnkFB4;                            // +0xFB4
    float mUnkFB8;                          // +0xFB8
    float mUnkFBC;                          // +0xFBC
    CharaTask* mUnkFC0;                     // +0xFC0
    CharaTask* mUnkFC4;                     // +0xFC4
    AttractHateParam mAttractHateParam;     // +0xFC8
    CharaTask* mUnkFDC;                     // +0xFDC, attacker set by SetComboParam
    int mUnkFE0;                            // +0xFE0, timer set by SetComboParam
    int mUnkFE4;                            // +0xFE4, counter set by SetComboParam
    CharaTask* mUnkFE8[16];                 // +0xFE8, the characters that attack this one
    int mAttackedMax;                       // +0x1028, debug label "attackedMax"
    int mUnk102C;                           // +0x102C
    CharaPointMove mPointMove;              // +0x1030
    CharaSightControl mSightControl;        // +0x10D8
    atn::LipSyncControl mLipSyncControl;    // +0x1154, its callback is 0x80218260
    CharaFaceControl mFaceControl;          // +0x1188
    gmk::Cannonball* mUnk1208;              // +0x1208, the ball in its hands (chr::ControlCannonLift), not owned
    SkillEffect* mUnk120C[4];               // +0x120C, effects that apply to this character (0x805989A8)
    boost::scoped_ptr<atn::EfpFile> mEfp;      // +0x121C, 0x80244574 stores an atn::EfpFile
    CharaMotionCommand mMotionCommand;      // +0x1220
    unsigned int mUnk1254;                  // +0x1254, bits: take translation, rotation, scale out of the motion
    float mUnk1258;                         // +0x1258
    atn::static_vector<SurroundChara, 8> mSurroundCharas;  // +0x125C
    int mUnk12A0;                           // +0x12A0, timer
    // Both words are written one bit at a time (0x801354B4 clears or sets each bit with its own instruction).
    unsigned int mUnk12A4_80 : 1;  // +0x12A4, 0x801829B4 also tests mUnkC48 when set
    unsigned int mUnk12A4_40 : 1;  // cleared by 0x8015495C and 0x80170A20
    unsigned int mUnk12A4_20 : 1;
    unsigned int mUnk12A4_10 : 1;  // getter 0x800F5300
    unsigned int mUnk12A4_08 : 1;
    unsigned int mUnk12A4_04 : 1;
    unsigned int mUnk12A4_02 : 1;
    unsigned int mUnk12A4_01 : 1;
    unsigned int mUnk12A5_80 : 1;  // +0x12A5
    unsigned int mUnk12A5_40 : 1;
    unsigned int mUnk12A5_20 : 1;
    unsigned int mUnk12A5_10 : 1;
    unsigned int mUnk12A5_08 : 1;
    unsigned int mUnk12A5_04 : 1;
    unsigned int mUnk12A5_02 : 1;
    unsigned int mUnk12A5_01 : 1;
    unsigned int mUnk12A6_80 : 1;  // +0x12A6
    unsigned int mUnk12A6_40 : 1;
    unsigned int mUnk12A6_20 : 1;
    unsigned int mUnk12A6_10 : 1;
    unsigned int mUnk12A6_08 : 1;
    unsigned int mUnk12A6_04 : 1;
    unsigned int mUnk12A6_02 : 1;
    unsigned int mUnk12A6_01 : 1;
    unsigned int mUnk12A7_80 : 1;  // +0x12A7
    unsigned int mUnk12A7_40 : 1;  // stored by SetCrouch, getter 0x801479D8
    unsigned int mUnk12A7_20 : 1;  // cleared by chr::ControlLookAround
    unsigned int mUnk12A7_10 : 1;
    unsigned int mUnk12A7_08 : 1;  // tested by 0x801829B4
    unsigned int mUnk12A7_04 : 1;
    unsigned int mUnk12A7_02 : 1;
    unsigned int mUnk12A7_01 : 1;
    bool GetUnk12A7_01() const { return mUnk12A7_01; }  // inlined in 0x803A98EC; the name is descriptive
    unsigned int mUnk12A8_80 : 1;  // +0x12A8
    unsigned int mUnk12A8_40 : 1;
    unsigned int mUnk12A8_20 : 1;
    unsigned int mUnk12A8_10 : 1;
    unsigned int mHairBackControl : 1;
    unsigned int mUnk12A8_04 : 1;
    unsigned int mUseMapBrightness : 1;
    unsigned int mUnk12A8_01 : 1;
    unsigned int mUnk12A9_80 : 1;  // +0x12A9
    unsigned int mUnk12A9_40 : 1;  // cleared by CharaManager::Draw
    unsigned int mUnk12A9_20 : 1;
    unsigned int mUnk12A9_10 : 1;
    unsigned int mUnk12A9_08 : 1;
    unsigned int mUnk12A9_04 : 1;
    unsigned int mUnk12A9_02 : 1;  // set by the constructor of BattleCharaTask with a second weapon
    unsigned int mUnk12A9_01 : 1;
    unsigned int mUnk12AA_80 : 1;  // +0x12AA
    unsigned int mUnk12AA_40 : 1;
    unsigned int mUnk12AA_20 : 1;  // no access seen
    unsigned int mUnk12AA_10 : 1;
    unsigned int mUnk12AA_08 : 1;
    unsigned int mUnk12AA_04 : 1;
    unsigned int mUnk12AA_02 : 1;
    unsigned int mUnk12AA_01 : 1;  // bit 0x100 of the word: cleared by fn_8016DA4C and the constructor of chr::ControlShoot
    unsigned int mUnk12AB_80 : 1;  // +0x12AB
    unsigned int mUnk12AB_40 : 1;
    unsigned int mUnk12AB_20 : 1;  // set by the constructor of BattleCharaTask for ids 700017 and 700018
    unsigned int mUnk12AB_10 : 1;
    unsigned int mUnk12AB_08 : 1;
    unsigned int mUnk12AB_04 : 1;
    unsigned int mUnk12AB_02 : 1;
    unsigned int mUnk12AB_01 : 1;
    // +0x12AC, +0x12B4 and +0x12B8 are read from a "RANDOM_MOTION" line, +0x12C0 from "WAIT_OFFSET".
    int mUnk12AC;                           // +0x12AC
    int mUnk12B0;                           // +0x12B0, counter
    int mUnk12B4;                           // +0x12B4
    int mUnk12B8;                           // +0x12B8
    int mUnk12BC;                           // +0x12BC
    int mWaitOffset;                        // +0x12C0
    int mUnk12C4;                           // +0x12C4, timer
    int mUnk12C8;                           // +0x12C8, timer
    float mUnk12CC;                         // +0x12CC
    atn::static_vector<BufferedSkill, 8> mBufferedSkills;  // +0x12D0
    unsigned int mUnk1374;                      // +0x1374
    int mUnk1378;                           // +0x1378, never written by the constructor and no access seen; type unknown
    unsigned int mUnk137C;                         // +0x137C, bit flags
    int mUnk1380;                           // +0x1380, timer
    int mUnk1384;                           // +0x1384
    short mUnk1388;                         // +0x1388, timer
    short mUnk138A;                         // +0x138A, timer
    unsigned int mUnk138C;                           // +0x138C
    int mUnk1390;                           // +0x1390, counter, starts at a random value
    Unk1394* mUnk1394;                        // +0x1394, owned 0x90-byte object (constructor 0x80135284(this))
    int mUnk1398;                           // +0x1398, timer
    CharaTask* mUnk139C;                    // +0x139C
    atn::Vector3 mUnk13A0;                  // +0x13A0
    int mUnk13AC;                           // +0x13AC, counter
    CharaTask* mUnk13B0;                    // +0x13B0
    float mUnk13B4;                         // +0x13B4
    atn::Vector3 mUnk13B8[2];               // +0x13B8, mPosition of this and the previous update
    float mUnk13D0[2];                      // +0x13D0, mRotation.y of this and the previous update
    atn::Vector3 mUnk13D8;                  // +0x13D8, correction added to mPosition in the network game
    float mUnk13E4;                         // +0x13E4
    atn::Vector3 mUnk13E8;                  // +0x13E8
    int mUnk13F4;                           // +0x13F4
    int mUnk13F8;                           // +0x13F8, timer
    CharaTask* mUnk13FC;                    // +0x13FC
    atn::SimpleVector<int> mUnk1400;        // +0x1400, ids of gs::WarpPoint that the character walks along
    int mUnk140C;                           // +0x140C, index into mUnk1400, or -1
    float mUnk1410;                         // +0x1410
    atn::SoundHandle mUnk1414;              // +0x1414
    int mUnk1418;                           // +0x1418
    float mUnk141C;                         // +0x141C
    float mUnk1420;                         // +0x1420
};

#endif  // CHARATASK_H
