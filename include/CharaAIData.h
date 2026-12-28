#pragma once
#ifndef CHARAAIDATA_H
#define CHARAAIDATA_H

#include "TeamAIManager.h"
#include "CharaPointMove.h"
#include "gs/ScenePoint.h"

class BattleCharaTask;
class CharaTask;
class GimmickCommon;
struct SkillEffect;
struct SkillPack;

// What a character does around an item that is lying on the ground, sizeof 0x24. The name follows the option "pick="
// that sets it (0x800EBF1C); the area and radius names are the debug labels the menu code gives these fields.
struct CharaPickData {
    CharaPickData()
        : mState(0),
          mFirstState(0),
          mUnk02(0),
          mUnk04(0),
          mUnk06(0),
          mWarpPointId(0),
          mSafeAreaId(0),
          mUnsafeAreaId(0),
          mDetectRadius(0.0f),
          mWarnRadius(0.0f),
          mSightRadius(0.0f),
          mFlags(0) {}

    void SetState(BattleCharaTask* chara, int state);  // 0x8011CD84, name descriptive: starts a state
    unsigned int GetFlags() const { return mFlags; }  // inlined in 0x8011CD84; the name is descriptive
    int fn_8013A144() const { return mFlags & 1; }  // weak function in the game, name unknown
    bool IsUnkFlag2() const { return (mFlags & 2) == 2; }  // inline in 0x80548E74, name descriptive
    bool HasState() const;     // 0x8011D1FC, name descriptive
    bool fn_8011D21C() const;  // is it in state 1, or in none

    signed char mState;       // +0x00, 0 to 6
    signed char mFirstState;  // +0x01, the state that was set by state 0
    short mUnk02;             // +0x02
    short mUnk04;             // +0x04
    short mUnk06;             // +0x06, counts the times that state 4 has started
    int mWarpPointId;         // +0x08
    int mSafeAreaId;          // +0x0C
    int mUnsafeAreaId;        // +0x10
    float mDetectRadius;      // +0x14
    float mWarnRadius;        // +0x18
    float mSightRadius;       // +0x1C
    unsigned int mFlags;      // +0x20
};

// sizeof 0x2BC (CharaTask +0xC58 up to +0xF14), constructor 0x8011BD14.
// The class name is in LastWorld_tools.rso with CharaTask::GetAIData().
class CharaAIData {
public:
    CharaAIData();

    // 0x802E974C, 0x802EE07C; the name is descriptive.
    bool HasTarget() const {
        bool result = true;
        if (mUnkC0 == 0 || mTarget == 0) {
            result = false;
        }
        return result;
    }
    void fn_8011BE54();        // clears the tables from +0x140
    void ClearAction(int clearGimmick);  // 0x8011BEB8, name descriptive: no action and no destination; clearGimmick also drops the gimmick
    atn::Vector3 GetTargetPosition(int kind) const;  // 0x8011BF3C, name descriptive: position of the gimmick or the target, (0, 0, 0) without one
    void Clear();  // 0x8011BF94, name descriptive: drops everything
    void SetAction(int action);  // 0x8011C044, name descriptive

    // Starts an action: the first one is common to all, the others are the commands of the AI script (0x8001AEDC).
    void StartAction(CharaTask* chara, int action);  // 0x8011C074, name descriptive
    void fn_8011C2D4(CharaTask* chara, int time);                  // action 0
    void StartMoveToMovePoint(CharaTask* chara, int no);           // 0x8011C314, name descriptive: action 1, goes to a point of GameScene::mMovePointList
    void fn_8011C378(CharaTask* chara, int no);                    // action 2, goes to a point of GameScene::mHidePointList
    void StartMoveToChara(CharaTask* chara, CharaTask* target, float distance);  // 0x8011C3F4, name descriptive: action 3, goes to a character
    void fn_8011C46C(CharaTask* chara, int time);                  // action 4
    void fn_8011C4AC(CharaTask* chara);                            // action 5, or 7 with skill pack 3
    void fn_8011C610(CharaTask* chara, int count);                 // action 6
    void StartUseSkillPack(CharaTask* chara, unsigned int no, CharaTask* target);  // 0x8011C650, name descriptive: action 7, uses a skill pack
    void fn_8011C6C4(CharaTask* chara, int pointId, float distance);  // action 8, a point of GameScene::mWarpPointList
    void fn_8011C7C0(CharaTask* chara, CharaTask* target, float distance);  // action 9
    void fn_8011C850(CharaTask* chara);                            // action 15, about the nearest SkillEffect
    void fn_8011C8E4(CharaTask* chara);                            // action 10
    void fn_8011C8EC(CharaTask* chara, int warpPointId);           // action 11
    void fn_8011C92C(CharaTask* chara, int warpPointId, float distance);  // action 12
    void fn_8011C97C(CharaTask* chara, CharaTask* target, float distance);  // action 13, goes to a character
    void fn_8011C9F8(CharaTask* chara);                            // action 14
    void fn_8011CA00(CharaTask* chara);                            // action 16
    void fn_8011CA08(CharaTask* chara, CharaTask* target, float distance);  // action 17
    void fn_8011CA5C(CharaTask* chara, CharaTask* target, float distance, float rotationY);  // action 18
    void StartReturnToSetPoint(CharaTask* chara, float distance);  // 0x8011CAE4, name descriptive: action 19, back to the start point
    void StartMotion(CharaTask* chara, int motion, int loop);      // 0x8011CC30, name descriptive: action 20, one motion
    void StartMotion(CharaTask* chara, int motion0, int motion1, int loop);            // 0x8011CCA0, name descriptive: action 21, two motions
    void StartMotion(CharaTask* chara, int motion0, int motion1, int motion2, int loop);  // 0x8011CD1C, name descriptive: action 22, three motions

    // Inlined in 0x80103600 and 0x801083D8, the name is descriptive.
    CharaTask* GetLeader() const {
        if (mUnkD4 != 0) {
            if (mUnkD4->mUnk218 != 0) {
                return mUnkD4->mUnk218->mLeader;
            }
            return 0;
        }
        return 0;
    }

    int mState;                  // +0x00
    int mStateTimer;             // +0x04
    int mUnk08;                  // +0x08
    CharaPointMove mPointMove;   // +0x0C
    int mUnkB4;                  // +0xB4
    int mUnkB8;                  // +0xB8
    int mTime;                   // +0xBC, timer
    int mUnkC0;                  // +0xC0
    CharaTask* GetTarget() const { return mTarget; }  // inlined in 0x8012DB04, name descriptive
    CharaTask* mTarget;          // +0xC4
    CharaTask* mPrevTarget;      // +0xC8, previous mTarget
    CharaTask* mUnkCC;           // +0xCC, its position is read
    GimmickCommon* mUnkD0;       // +0xD0, found by its id in the list of GimmickManager (0x80017EB0)
    TeamAI* mUnkD4;               // +0xD4, team that it belongs to
    unsigned int mActionFlag;    // +0xD8, bit flags
    SkillPack* mUnkDC;           // +0xDC, element of CharaStatus::mSkillPacks
    unsigned short mUnkE0_8000 : 1;  // +0xE0
    unsigned short mActEndFlg : 1;   // the action has failed or is over
    unsigned short mUnkE0_2000 : 1;  // last argument of the actions 20 to 22
    unsigned short mUnkE0_1000 : 1;
    unsigned short mUnkE0_0800 : 1;
    unsigned short mUnkE0_0400 : 1;
    unsigned short mUnkE0_Rest : 10;  // not touched by the constructor
    short mActMode;              // +0xE2, action
    short mOldActMode;           // +0xE4, previous mActMode
    short mActModeSub;           // +0xE6
    int mUnkE8;                  // +0xE8
    int mActCount;               // +0xEC, number of motions in mUnkF0
    short mUnkF0[4];             // +0xF0, ids of motions, -1 for none
    atn::Vector3 mUnkF8;         // +0xF8, position to go to
    int mUnk104;                 // +0x104, id of a gs::WarpPoint; not written by the constructor
    float mUnk108;               // +0x108, distance
    CharaTask* mUnk10C;          // +0x10C
    SkillEffect* mUnk110;        // +0x110, the character goes to its position (0x8013A4E8)
    int mUnk114;                 // +0x114
    int mUnk118;                 // +0x118
    CharaPickData mPick;         // +0x11C
    float mUnk140[24];           // +0x140, zeroed as one 0x60-byte block, indexed floats
    CharaTask* mUnk1A0[4];       // +0x1A0, characters of the scripts (0x800176B4)
    char mComment[0x100];        // +0x1B0, comment of the script for the debug window (0x80016198)
    int mUnk2B0;                 // +0x2B0, counter
    int mUnk2B4;                 // +0x2B4, timer
    int mUnk2B8;                 // +0x2B8, timer
};

#endif  // CHARAAIDATA_H
