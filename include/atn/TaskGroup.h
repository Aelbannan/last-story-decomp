#pragma once
#ifndef ATN_TASKGROUP_H
#define ATN_TASKGROUP_H

#include "atn/Task.h"
#include "atn/static_vector.h"

namespace atn {

// Class names from LastWorld_tools.rso: atn::TaskGroup<T, N> and atn::D2A_TaskGroup<T, N>.
// Every method is inlined in the game; their names are descriptive.
template <typename T, int N>
class TaskGroup : public static_vector<T, N> {
public:
    void SetTaskPause(int pause) {
        for (T* it = this->begin(); it != this->end(); ++it) {
            if (*it != 0) {
                (*it)->SetTaskPause(pause);
            }
        }
    }
};

template <typename T, int N>
class D2A_TaskGroup : public TaskGroup<T, N> {
public:
    void SetTimerStep(float step) {
        for (unsigned int i = 0; i < this->size(); i++) {
            (*this)[i]->SetTimerStep(step);
        }
    }
    void SetFlag4() {
        for (unsigned int i = 0; i < this->size(); i++) {
            (*this)[i]->SetFlag4();
        }
    }
    void ClearFlag4() {
        for (unsigned int i = 0; i < this->size(); i++) {
            (*this)[i]->ClearFlag4();
        }
    }
};

}  // namespace atn

#endif  // ATN_TASKGROUP_H
