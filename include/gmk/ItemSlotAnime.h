#ifndef GMK_ITEMSLOTANIME_H
#define GMK_ITEMSLOTANIME_H

#include "atn/D2A_TaskInstance.h"
#include "atn/static_vector.h"

namespace gmk {

// Layouts of an item slot, sizeof 0x84. The class name is in the type information of RecycleBuffer, the names of the
// members follow from the files that 0x8044D9BC loads.
struct ItemSlotAnime {
    // Up to N layouts. The loops are inlined in 0x8044E1BC, 0x8044EA34 and others; the names are descriptive.
    template <int N>
    class List : public atn::static_vector<atn::D2A_TaskInstance*, N> {
    public:
        void Add(atn::D2A_TaskInstance* task) {
            if (!this->full()) {
                this->push_back(task);
            }
        }
        void SetTaskPause(int pause) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetTaskPause(pause);
                }
            }
        }
        void FreezeTask() {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->FreezeTask();
                }
            }
        }
        void SetLoop(int loop) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetLoop(loop);
                }
            }
        }
        void SetPlaying(int playing) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetPlaying(playing);
                }
            }
        }
        void SetTimer(float timer) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetTimer(timer);
                }
            }
        }
        void SetStep(float step) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetStep(step);
                }
            }
        }
        // The next two are inlined in 0x8040A32C.
        void SetVariableString(const char* name, const wchar_t* text) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetVariableString(name, text);
                }
            }
        }
        void SetVariableColor(const char* name, float value, int index) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetVariableColor(name, value, index);
                }
            }
        }
        void SetVariablePos(const char* name, float value, int index) {
            for (atn::D2A_TaskInstance** it = this->begin(); it != this->end(); ++it) {
                if (*it != 0) {
                    (*it)->SetVariablePos(name, value, index);
                }
            }
        }
    };

    ItemSlotAnime() : mBase(0), mSlotRare(0) {}  // 0x8044E198
    ~ItemSlotAnime() {}                          // 0x8044E158

    void Clear() {
        mBase = 0;
        mSlotH.clear();
        mSlotL.clear();
        mSlotOk.clear();
        mItemPop.clear();
        mSlotRare = 0;
        mAll.clear();
    }

    // Inlined in 0x8044E1BC, the name is descriptive.
    int IsQueried() {
        for (atn::D2A_TaskInstance** it = mAll.begin(); it != mAll.end(); ++it) {
            if (*it != 0 && !(*it)->IsQueriedTask()) {
                return 0;
            }
        }
        return 1;
    }

    atn::D2A_TaskInstance* mBase;      // +0x00, ui_slot_base.d2b
    List<3> mSlotH;                    // +0x04, ui_slot_h.d2b
    List<3> mSlotL;                    // +0x14, ui_slot_l.d2b
    List<2> mSlotOk;                   // +0x24, ui_slot_ok.d2b and ui_slot_ok_rare.d2b
    List<2> mItemPop;                  // +0x30, ui_item_pop.d2b and ui_item_pop_rare.d2b
    atn::D2A_TaskInstance* mSlotRare;  // +0x3C, ui_slot_rare.d2b
    List<16> mAll;                     // +0x40, all of the above
};

} // namespace gmk

#endif // GMK_ITEMSLOTANIME_H
