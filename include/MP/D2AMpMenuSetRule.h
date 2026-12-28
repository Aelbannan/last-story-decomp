#pragma once
#ifndef MP_D2AMPMENUSETRULE_H
#define MP_D2AMPMENUSETRULE_H

#include "atn/D2A_Task.h"
#include "atn/TaskGroup.h"

namespace MP {
class D2AMpMenuSetRule;
}

extern MP::D2AMpMenuSetRule* gD2AMpMenuSetRule;

namespace MP {

// Online rule settings menu, sizeof 0xA0 (0x804CD97C). The class name is from RTTI.
// Member names are descriptive; method names are descriptive or keep their address.
// The names of the members without another source are descriptive.
class D2AMpMenuSetRule : public atn::Task {
public:
    static D2AMpMenuSetRule* GetInstance() { return gD2AMpMenuSetRule; }  // 0x804D5FDC, weak
    static D2AMpMenuSetRule* CreateInstance(atn::Task* parent);  // 0x804CD97C, name descriptive

    explicit D2AMpMenuSetRule(atn::Task* parent);
    virtual ~D2AMpMenuSetRule();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void OnOpen();  // name descriptive
    virtual void OnClose();  // name descriptive

    void SetState(int state);  // 0x804CDE1C, name descriptive
    int GetInput(int count);  // 0x804CE2EC, name descriptive
    void fn_804CE61C();
    void fn_804CE82C(int item, int before, int after, int direction);
    void fn_804CECEC();
    void fn_804CEF84();
    void fn_804CF078(int arg);
    void End();  // 0x804CF190, name descriptive
    int GetState() const { return mState; }  // 0x804D6368

private:
    enum {
        ITEM_COUNT = 3
    };

    void PlaceRuleLists();
    void UpdateStart();  // inlined in LoopExecute, the name is descriptive
    int GetPlayerCountMax();

    atn::D2A_Task* mRuleBase;                       // +0x48, online_rule_base.d2a
    atn::D2A_Task* mRuleList[ITEM_COUNT];           // +0x4C, option_rule_list.d2a
    atn::D2A_Task* mInfoBack;                       // +0x58, online_info_back.d2a
    int mState;                                     // +0x5C
    int mPrevState;                                 // +0x60
    int mSkipExecute;                               // +0x64, skips one LoopExecute
    int mCursor;                                    // +0x68
    int mValues[ITEM_COUNT];                        // +0x6C
    int mMode;                                      // +0x78, copy of Manager2::mMode540
    atn::D2A_TaskGroup<atn::D2A_Task*, 8> mLayouts;  // +0x7C
};

}  // namespace MP

#endif  // MP_D2AMPMENUSETRULE_H
