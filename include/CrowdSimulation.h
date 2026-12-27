#pragma once
#ifndef CROWDSIMULATION_H
#define CROWDSIMULATION_H

#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

class NpcTask;

// One kind of people in the crowd of a scene, sizeof 0x20. The name and the members are descriptive.
struct CrowdType {
    CrowdType() : mId(0), mUnk04(0), mNum(0), mUnk0C(0.0f), mUnk10(0.0f), mCharaId(0), mUnk18(0), mUnk1C(0) {}

    int mId;                  // +0x00
    int mUnk04;               // +0x04, number in the scene file
    unsigned int mNum;        // +0x08, number of people
    float mUnk0C;             // +0x0C
    float mUnk10;             // +0x10
    int mCharaId;             // +0x14, given to 0x80016C10
    int mUnk18;               // +0x18, first value of GameTask +0x10D0 that shows this kind, negative for always
    int mUnk1C;               // +0x1C, last one
};

// The people of the crowd that walk around; the CrowdManager turns the near ones into characters. Child of the
// CrowdManager. sizeof 0x1640 (allocation in 0x801EB93C). Vtable 0x80782A18.
class CrowdSimulation : public atn::Task {
public:
    // sizeof 0x34. The empty constructor is 0x801EBD7C.
    struct Person {
        Person() {}

        int mTypeNo;             // +0x00, index in mTypes
        int mUnk04;              // +0x04, point index (0x801EAEAC, 0x801EB844)
        int mUnk08;              // +0x08, point index (0x801EAEAC, 0x801EB848)
        atn::Vector3 mUnk0C;     // +0x0C, position
        atn::Vector3 mUnk18;     // +0x18
        atn::Vector3 mUnk24;     // +0x24
        NpcTask* mUnk30;         // +0x30, spawned NPC (0x801EB77C, 0x801EB7EC)
    };

    CrowdSimulation(atn::Task* parent, atn::SimpleArray<CrowdType>* types);  // 0x801EB9B0
    virtual ~CrowdSimulation();                                              // slot 0 0x801EBD80
    virtual bool Query();                                                    // slot 1 0x801EBE34
    virtual void LoopExecute();                                              // slot 2 0x801EBE38
    virtual void Draw();                                                     // slot 3 0x801EC154

    static CrowdSimulation* SetTask(atn::Task* parent, atn::SimpleArray<CrowdType>* types);  // 0x801EB93C

    bool LoadFile(const char* name);  // removed by the linker, the name is descriptive

    static CrowdSimulation* sInstance;  // 0x8087F130, name inferred from CrowdManager

    atn::SimpleArray<Person>& GetPersons() { return mPersons; }
    int GetPersonNum() const { return mPersons.size(); }  // inlined in 0x801EAB24, name descriptive

private:
    int mUnk48;                         // +0x48
    unsigned char mUnk4C[0x15E0];       // +0x4C, unknown
    atn::SimpleArray<Person> mPersons;  // +0x162C
    atn::SimpleArray<CrowdType>* mTypes;  // +0x1634, owned by the scene
    atn::MindowsScopePtr mFolder;       // +0x1638
};

#endif  // CROWDSIMULATION_H
