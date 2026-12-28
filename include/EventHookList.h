#pragma once
#ifndef EVENTHOOKLIST_H
#define EVENTHOOKLIST_H

#include "atn/Singleton.h"
#include "std/vector.h"

class GimmickCommon;
namespace gmk {
struct ScriptParam;
}

// Functions called when a game event happens. sizeof 0x10, object 0x807C6BB8 (guard 0x8087EE74),
// destructor 0x8003EFB0. No symbol names this class: every name here is descriptive. The base is inferred: the object lies
// behind the globals of ApplySkill.cpp, so its function was made at the first use, like that of a template.
class EventHookList : public atn::Singleton<EventHookList> {
public:
    // Typed for event 11, a gimmick state change. Other events pass other objects (type 8 a character and its
    // AttackInfo at 0x805A4F84, type 9 at 0x8014F960, type 15 at 0x800FB1BC), so the real parameter types are more
    // general.
    typedef void (*Func)(int type, GimmickCommon* gimmick, gmk::ScriptParam* param);

    struct Hook {
        int mType;   // +0x00, -1 for every event
        Func mFunc;  // +0x04
    };

    // The destructor (0x8003EFB0) tests its pointer once more than a plain std::vector member gives, so the vector is
    // inside another class. The name is descriptive.
    struct HookVector : public std::vector<Hook> {};

    EventHookList() : mEnabled(1) {}

    // The game has one copy of this function, for the events 9 and 14 alike (0x8014F860), so it is no template.
    void Call(int type, void* target, void* param) const {
        if (mEnabled != 0) {
            for (int i = 0; i < (int)mHooks.size(); i++) {
                const Hook& hook = mHooks[i];
                if (hook.mType == -1 || type == hook.mType) {
                    hook.mFunc(type, (GimmickCommon*)target, (gmk::ScriptParam*)param);
                }
            }
        }
    }

    // Inlined in 0x804E4EB4.
    void SetEnabled(int enabled) { mEnabled = enabled; }
    int GetEnabled() const { return mEnabled; }  // inlined in 0x804E9364, name descriptive
    // Inlined in the constructor of MP::Manager2 (0x804D0328).
    void Clear() { mHooks.clear(); }
    void Add(int type, Func func) {
        Hook hook;
        hook.mType = type;
        hook.mFunc = func;
        mHooks.push_back(hook);
    }

private:
    HookVector mHooks;  // +0x00
    int mEnabled;       // +0x0C
};

#endif  // EVENTHOOKLIST_H
