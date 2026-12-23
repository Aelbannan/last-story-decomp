#ifndef AIMANAGER_H
#define AIMANAGER_H

#include "GameScene.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "std/vector.h"

class CharaTask;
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
    CharaTask* mOwner;           // +0x04, the character that has the target (0x800185CC)
    int mType;                   // +0x08, 4 at first, 0 while mChara is the target
    union {
        CharaTask* mChara;     // +0x0C, type 0
        SkillEffect* mEffect;  // +0x0C, type 2 (0x8003E9D8)
    };
    atn::Vector3 mUnk10;         // +0x10
    atn::Vector3 mUnk1C;         // +0x1C
    const db::Skill* mUnk28;     // +0x28, 0x80018428 and 0x805A9B18
    int mUnk2C;                  // +0x2C, a number (0x80103FD4)
    int mUnk30;                  // +0x30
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
    virtual void Draw();

    // Returns the instance; a call to it is visible in the load order of 0x80254F6C.
    static AIManager* Instance();

    // Position in front of the point no of GameScene::mUnkAC (0x80128744); b is the edge of the point,
    // or 0 to look for the first one. position and a may be 0.
    int fn_80019E88(atn::Vector3* position, int* a, int no, const gs::HidePointConnectCenter* b);
    // Looks for a point of the scene around a position; returns its number, 0 or less without one. Name unknown.
    int fn_80018D5C(const atn::Vector3& position, int a, float rotationY, float angle, float minLength, float maxLength,
                    int b, int c, int d, unsigned int colliMask, int e);

    void fn_80017064(CharaTask* chara);  // 0x80017064
    int GetUnk90() const { return mUnk90; }  // inlined in 0x80171F3C, descriptive name
    // Target of a character for a skill, 0 without one (0x800185B4).
    AiTarget* fn_800185B4(const CharaTask* chara, const db::Skill* skill);
    int fn_80017F18(const CharaTask* chara, atn::Vector3* position);  // looks for a position, 0 without one
    int fn_80018078(const CharaTask* chara);

    // Is there no SkillEffect that acts on the character (0x80018BAC)?
    int fn_80018BAC(const CharaTask* chara);
    // Adds a target; without a time it gets mUnk7D0.
    void fn_800183E0(CharaTask* chara, CharaTask* target, const db::Skill* skill, int time);  // 0x800183E0
    void fn_800184F4(const AiTarget& target);                                                 // 0x800184F4
    void fn_80018608(CharaTask* chara, const db::Skill* skill);                            // 0x80018608
    // Nearest SkillEffect that acts on the character: its position and its radius. 0 without one.
    int fn_80018240(const CharaTask* chara, atn::Vector3* position, float* radius);

    // Inlined in 0x800F3EF4; the names are descriptive.
    int GetUnk7D8() const { return mUnk7D8; }
    int GetTargetNum() const { return mUnkE0.size(); }

    int mUnk48;                             // +0x48
    int mUnk4C;                             // +0x4C
    int mUnk50;                             // +0x50, on/off value of the debug menu
    int mUnk54;                             // +0x54, on/off value of the debug menu
    int mUnk58;                             // +0x58
    atn::LH_Binary mUnk5C;                  // +0x5C
    atn::LH_Binary mUnk64;                  // +0x64
    std::vector<Unk6C> mUnk6C;              // +0x6C, a struct: numbers and pointers have one more base (std/vector.h)
    int mUnk78;                             // +0x78
    int mUnk7C;                             // +0x7C
    int mUnk80;                             // +0x80
    int mUnk84;                             // +0x84
    int mUnk88;                             // +0x88
    int mUnk8C;                             // +0x8C
    int mUnk90;                             // +0x90
    float mUnk94;                           // +0x94
    int mUnk98;                             // +0x98
    unsigned char mUnk9C[0x40];             // +0x9C, cleared with memset
    int mUnkDC;                             // +0xDC
    atn::static_vector<AiTarget, 16> mUnkE0;   // +0xE0
    AiTarget mUnk424;                       // +0x424
    AiTarget mUnk458;                       // +0x458
    atn::static_vector<AiTarget, 16> mUnk48C;  // +0x48C
    int mUnk7D0;                            // +0x7D0, debug menu number from -1 to 9999
    int mUnk7D4;                            // +0x7D4, debug menu number from -1 to 9999
    int mUnk7D8;                            // +0x7D8, on/off value of the debug menu
    atn::MindowsScopePtr mFolder;           // +0x7DC
};

extern AIManager* lbl_8087EE68;  // the original name is unknown

inline AIManager* AIManager::Instance() { return lbl_8087EE68; }

#endif  // AIMANAGER_H
