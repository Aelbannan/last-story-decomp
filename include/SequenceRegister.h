#pragma once
#ifndef SEQUENCEREGISTER_H
#define SEQUENCEREGISTER_H

#include "atn/SequenceHolder.h"
#include "atn/Task.h"

// Makes the SequenceControl and the lists of sequences for it, sizeof 0x14 (0x805728C0). All names are descriptive.
class SequenceRegister {
public:
    static void Create(atn::Task* parent);  // 0x805728C0

    static SequenceRegister* GetInstance() { return instance_; }  // inlined at 0x803712F0, descriptive name
    void SetNext(const char* name);  // 0x80572B70: the sequence to start when the current one ends

    static SequenceRegister* instance_;  // 0x8087F9AC

private:
    explicit SequenceRegister(atn::Task* parent);
    // Inlined in the constructor. Defined in the class: the functions of boost for this creator, their guard and
    // vtable stand in front of everything else of the file. The const is in the RTTI string at 0x807600C8, the first
    // mention of the type. The name is descriptive.
    void AddSequence(const char* name, atn::Task* (*creator)(atn::Task* const)) {
        mHolder->Add(atn::SequenceHolder::SequenceUnit(name, creator));
    }
    void AddSequences();       // 0x80572BA4
    void AddDebugSequences();  // 0x8057491C

    atn::Task* mParent;                 // +0x00
    atn::SequenceHolder* mHolder;       // +0x04: given to the SequenceControl
    atn::SequenceHolder* mDebugHolder;  // +0x08: every stage
    atn::SequenceHolder* mUnk0C;        // +0x0C: stays empty here
    atn::SequenceHolder* mUnk10;        // +0x10: stays empty here
};

#endif  // SEQUENCEREGISTER_H
