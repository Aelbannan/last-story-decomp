#ifndef AIMANAGER_H
#define AIMANAGER_H

#include "GameScene.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "std/vector.h"

#include <boost/function.hpp>

class CharaTask;
class EnemyTask;
class NpcTask;
class PlayerTask;
struct SkillEffect;

namespace db {
struct Skill;
}

// Name from RTTI (vtable 0x80775B18). sizeof 0x34: stride of the arrays in AIManager's constructor (0x80014564).
class AiTarget {
public:
    AiTarget() { fn_8003E918(); }  // 0x800147F0
    virtual ~AiTarget() {}         // 0x8001482C

    void fn_8003E918();
    atn::Vector3 fn_8003E950() const;  // 0x8003E950: position of the target

    // From 0x8003E918, which sets the initial values, and the loop at 0x80257420.
    CharaTask* mOwner;  // +0x04, the character that has the target (0x800185CC)
    int mType;          // +0x08, 4 at first, 0 while mChara is the target
    union {
        CharaTask* mChara;          // +0x0C
        SkillEffect* mSkillEffect;  // the target of mUnk458 (0x80018A30)
    };
    atn::Vector3 mUnk10;       // +0x10, not cleared
    atn::Vector3 mUnk1C;       // +0x1C
    const db::Skill* mSkill;   // +0x28, compared in 0x800185B4
    int mUnk2C;                // +0x2C, a number (0x80103FD4)
    int mTime;                 // +0x30, frames until it is dropped, or -1 (0x80018900)
};

// Layout from the constructor 0x80014564 and the destructor 0x8001486C.
class AIManager : public atn::Task {
public:
    // Element of mUnk6C, a struct without a destructor (0x8001486C). The size and the members are not known.
    struct Unk6C {
        int mUnk00;
    };

    static AIManager* SetTask(atn::Task* parent);  // 0x800144FC; the name follows ChaseManager

    explicit AIManager(atn::Task* parent);
    virtual ~AIManager();
    virtual bool Query();
    virtual void LoopExecute();  // 0x800149E4
    virtual void Draw();         // 0x80014A5C, the debug windows

    // Returns the instance; a call to it is visible in the load order of 0x80254F6C.
    static AIManager* Instance();

    void fn_80016888();  // 0x80016888: starts the characters of a scene
    // 0x80016A94: moves a character to a random MovePoint of its area for which the function is true
    void fn_80016A94(CharaTask* chara, boost::function<bool(const gs::MovePoint&)> function);
    // 0x80016C10: number of a random MovePoint, one of the area if that is not 0; -1 without one
    int fn_80016C10(int area, boost::function<bool(const gs::MovePoint&)> function);
    void fn_80016FB4();  // 0x80016FB4: drops all targets
    void fn_80017060();  // 0x80017060

    int ExecuteScript(CharaTask* chara);  // 0x80017064, name descriptive: runs the script of a character
    int fn_80017128(CharaTask* chara);  // 0x80017128: runs it once
    int fn_8001794C(CharaTask* chara);  // 0x8001794C: the same for the people of a town, every fourth frame
    int GetUnk90() const { return mUnk90; }  // inlined in 0x80171F3C, descriptive name
    void fn_80017E90(const CharaTask* chara, const CharaTask* target);  // 0x80017E90: adds a lot of hate
    void fn_80017EB0(CharaTask* chara, int gimmickId, int no);          // 0x80017EB0: sets the gimmick of a character
    int fn_80017F18(const CharaTask* chara, atn::Vector3* position);  // looks for a position, 0 without one
    int fn_80018078(const CharaTask* chara);                          // is it outside of its AiArea
    // Nearest SkillEffect that acts on the character: its position and its radius. 0 without one.
    int fn_80018240(const CharaTask* chara, atn::Vector3* position, float* radius);

    AiTarget* fn_80018394(const CharaTask* chara);  // 0x80018394: entry of mUnkE0 that aims at the character
    void fn_800183E0(CharaTask* chara, CharaTask* target, const db::Skill* skill, int time);  // 0x800183E0
    void fn_800184F4(const AiTarget& target);                                                  // 0x800184F4
    // Target of a character for a skill, 0 without one (0x800185B4, name descriptive).
    AiTarget* FindTarget(const CharaTask* chara, const db::Skill* skill);
    void RemoveTarget(CharaTask* chara, const db::Skill* skill);  // 0x80018608, name descriptive: drops it, all of them without a skill
    void fn_80018834();                                          // 0x80018834: each frame
    // Is there no SkillEffect that acts on the character (0x80018BAC)?
    int fn_80018BAC(const CharaTask* chara);

    // Each looks for a MovePoint in a direction and returns its number, 0 or less without one. Names unknown.
    int fn_80018C80(const CharaTask* chara, float angle, float minLength, float maxLength, int c, int d);
    int fn_80018D5C(const atn::Vector3& position, float rotationY, int a, float angle, float minLength, float maxLength,
                    int b, int c, int d, unsigned int colliMask, int e);
    int fn_80019254(int start, const atn::Vector3& position, float rotationY, int a, float angle, float minLength,
                    float maxLength, int b, int c);
    // Looks for a HidePoint for the character; returns its number, 0 without one. position and a as in 0x80019E88.
    int fn_800197A4(atn::Vector3* position, int* a, const CharaTask* chara, const atn::Vector3& direction, float angle,
                    int ignoreTarget);
    // Position in front of the point no of GameScene::mHidePointList (0x80128744); b is the edge of the point,
    // or 0 to look for the first one. position and a may be 0.
    int fn_80019E88(atn::Vector3* position, int* a, int no, const gs::HidePointConnectCenter* connect);

    // Inlined in 0x800F3EF4; the names are descriptive.
    int IsOffensiveWithTarget() const { return mOffensiveWithTarget; }
    int GetTargetNum() const { return mUnkE0.size(); }

    int mUnk48;                             // +0x48
    int mUnk4C;                             // +0x4C
    int mDebugMode;                         // +0x50, on/off value of the debug menu
    int mDrawHate;                          // +0x54, on/off value of the debug menu
    int mUnk58;                             // +0x58, shows mUnk9C
    atn::LH_Binary mUnk5C;                  // +0x5C
    atn::LH_Binary mUnk64;                  // +0x64
    std::vector<Unk6C> mUnk6C;              // +0x6C, a struct: numbers and pointers have one more base (std/vector.h)
    // The character that the debug window shows, for each kind the present one (0x80015000).
    int mUnk78;                             // +0x78, kind: 0 "[TPC]", 1 "[Enemy]", 2 "[Friend]", 3 "[Player]", 4 "[NPC]"
    PlayerTask* mUnk7C;                     // +0x7C, the player
    PlayerTask* mUnk80;                     // +0x80, a friend
    NpcTask* mUnk84;                        // +0x84, with NpcTask::mUnk1428 0
    NpcTask* mUnk88;                        // +0x88, with NpcTask::mUnk1428 1
    EnemyTask* mUnk8C;                      // +0x8C
    int mUnk90;                             // +0x90, 0 to 3, counts the frames
    float mUnk94;                           // +0x94
    int mUnk98;                             // +0x98, number of steps of this frame
    float mUnk9C[16];                       // +0x9C, numbers of the scripts, "G01" to "G16"
    int mUnkDC;                             // +0xDC
    atn::static_vector<AiTarget, 16> mUnkE0;   // +0xE0
    AiTarget mUnk424;                       // +0x424
    AiTarget mUnk458;                       // +0x458
    atn::static_vector<AiTarget, 16> mUnk48C;  // +0x48C
    int mAttackTargetFrame;                 // +0x7D0, debug menu number from -1 to 9999
    int mSupportTargetFrame;                // +0x7D4, debug menu number from -1 to 9999
    int mOffensiveWithTarget;               // +0x7D8, on/off value of the debug menu
    atn::MindowsScopePtr mFolder;           // +0x7DC
};

extern AIManager* lbl_8087EE68;  // the original name is unknown

inline AIManager* AIManager::Instance() { return lbl_8087EE68; }

#endif  // AIMANAGER_H
