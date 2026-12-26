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
    // The loops of 0x804CEAA0 convert their unsigned index to int, those of a static_vector (0x80445130) do not.
    T& operator[](int index) { return static_vector<T, N>::operator[](index); }

    // Unlike the base, this one ignores tasks that do not fit (0x804CD9E4).
    void push_back(const T& task) {
        T item = task;
        if (!this->full()) {
            static_vector<T, N>::push_back(item);
        }
    }

    void SetTaskPause(int pause) {
        for (T* it = this->begin(); it != this->end(); ++it) {
            if (*it != 0) {
                (*it)->SetTaskPause(pause);
            }
        }
    }

    void FreezeTask() {
        for (T* it = this->begin(); it != this->end(); ++it) {
            if (*it != 0) {
                (*it)->FreezeTask();
            }
        }
    }
};

template <typename T, int N>
class D2A_TaskGroup : public TaskGroup<T, N> {
public:
    void SetLoop(int loop) {
        for (T* it = this->begin(); it != this->end(); ++it) {
            if (*it != 0) {
                (*it)->SetLoop(loop);
            }
        }
    }
    void SetTimerStep(float step) {
        for (int i = 0; i < this->size(); i++) {
            (*this)[i]->SetTimerStep(step);
        }
    }
    void SetFlag4() {
        for (int i = 0; i < this->size(); i++) {
            (*this)[i]->SetFlag4();
        }
    }
    void ClearFlag4() {
        for (int i = 0; i < this->size(); i++) {
            (*this)[i]->ClearFlag4();
        }
    }
};

}  // namespace atn

#endif  // ATN_TASKGROUP_H
