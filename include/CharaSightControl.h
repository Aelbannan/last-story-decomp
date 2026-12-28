#pragma once
#ifndef CHARASIGHTCONTROL_H
#define CHARASIGHTCONTROL_H

#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

class CharaTask;

namespace atn {
class MindowsFolder;
class ModelBase;
class NodeChunk;
}

// sizeof 0x7C, constructor 0x8012980C. Member names are the labels of the debug
// folder "Sight" that shows them (type, offset, speed, eyeType, eyeOffset, eyeSpeed).
class CharaSightControl {
public:
    CharaSightControl();
    ~CharaSightControl();

    // The names SetEyeTargetPoint and ClearEyeTarget are in LastWorld_tools.rso; the names of the others are unknown.
    void Init(CharaTask* owner);  // 0x801298EC, name descriptive
    // Each stores what the head looks at: type 2, 3, 1 (a node of a model or, without a name, the model) and 0 (nothing).
    void fn_80129930(const atn::Vector3& offset, float speed);
    void fn_80129954(const atn::Vector3& offset, float speed);
    void SetTargetNode(atn::ModelBase* model, const char* node, const atn::Vector3& offset, float speed);  // 0x80129978, name descriptive
    void ClearTarget(float speed);  // 0x80129A48, name descriptive
    void Update();  // 0x80129A6C, name descriptive: per-frame update
    int TurnNode(atn::Matrix3x4* matrix, const atn::NodeChunk& node);  // 0x8012A288, name descriptive
    // The same for the eyes: type 3, 2, 1 and 0. The first one sets mSpeed and not mEyeSpeed.
    void fn_8012ABD0(const atn::Vector3& offset, float speed);
    void SetEyeTargetPoint(const atn::Vector3& offset, float speed);  // 0x8012ABF4, or 0x8012ABD0 has this name
    void fn_8012AC18(const atn::Matrix3x4* matrix, const atn::Vector3& offset, float speed);
    void ClearEyeTarget(float speed);                                 // 0x8012AC40
    static void OnChangeMindows(void* listener, void* value);  // 0x8012AC64, name descriptive
    void SetMindows(atn::MindowsFolder* folder);  // 0x8012AD20, name descriptive

    CharaTask* mOwner;        // +0x00
    int mType;                // +0x04
    const atn::Matrix3x4* mUnk08;  // +0x08, what type 1 looks at
    atn::Vector3 mOffset;     // +0x0C
    atn::Vector3 mUnk18;      // +0x18
    void SetUnk24(const atn::Vector3& limit) { mUnk24 = limit; }  // inlined in 0x8045FE70, name descriptive
    atn::Vector3 mUnk24;      // +0x24, 36 and 45 degrees
    int mUnk30;               // +0x30, node index found by name
    unsigned char mUnk34;     // +0x34
    unsigned char mUnk35;     // +0x35
    short mUnk36;             // +0x36, initially 1
    float mSpeed;             // +0x38
    float mUnk3C;             // +0x3C
    float mUnk40;             // +0x40
    float mUnk44;             // +0x44
    float mUnk48;             // +0x48
    int mEyeType;             // +0x4C
    const atn::Matrix3x4* mUnk50;  // +0x50, what type 1 looks at
    atn::Vector3 mEyeOffset;  // +0x54
    atn::Vector3 mUnk60[2];   // +0x60, indexed
    float mEyeSpeed;          // +0x78
};

#endif  // CHARASIGHTCONTROL_H
