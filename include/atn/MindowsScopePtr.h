#pragma once
#ifndef ATN_MINDOWSSCOPEPTR_H
#define ATN_MINDOWSSCOPEPTR_H

#include "atn/MindowsFolder.h"

namespace atn {
class Mindows;
}

// The atn::Mindows singleton. The RSO name is atn::Mindows::instance_; symbols.txt still has this one.
namespace gmk {
extern atn::Mindows* gShakeCameraScriptObject;
}

// MindowsFolder::AddFolder in the RSO; symbols.txt still has this name.
extern "C" atn::MindowsFolder* GetScriptObject__3gmkFPQ23atn4TaskPc(atn::MindowsFolder* parent, const char* name);

extern "C" void DeleteParam__Q23atn7MindowsFPQ23atn13MindowsCommon(atn::Mindows*, atn::MindowsCommon* param);

namespace atn {

// Owns one debug-menu folder and removes it from the Mindows tree on destruction. sizeof 4.
// Names from LastWorld_tools.rso: __ct__, __dt__, CreateFolder__Q23atn15MindowsScopePtrFPCc.
class MindowsScopePtr {
public:
    MindowsScopePtr() : mFolder(0) {}
    ~MindowsScopePtr() {
        if (mFolder != 0 && gmk::gShakeCameraScriptObject != 0) {
            DeleteParam__Q23atn7MindowsFPQ23atn13MindowsCommon(gmk::gShakeCameraScriptObject, mFolder);
        }
    }

    // Inlined at every use. Returns the stored folder, creating it first if there is none.
    MindowsFolder* CreateFolder(const char* name);

    // The same with a parent folder; inlined in the gimmicks. Returns 0 if nothing was created.
    MindowsFolder* CreateFolder(MindowsFolder* parent, const char* name) {
        if (mFolder == 0 && parent != 0 && gmk::gShakeCameraScriptObject != 0) {
            mFolder = GetScriptObject__3gmkFPQ23atn4TaskPc(parent, name);
            return mFolder;
        }
        return 0;
    }

private:
    MindowsFolder* mFolder;  // +0x00
};

}  // namespace atn

#endif  // ATN_MINDOWSSCOPEPTR_H
