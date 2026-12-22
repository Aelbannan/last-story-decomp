#include "CharaManager.h"

extern "C" {
int CheckEffectActive__3gmkFPQ23atn4Task(CharaEffectSlot* slot);
void fn_80089AD4(CharaSub1B4* sub);
void fn_800D2338(atn::Task* task);
void fn_8016E970(atn::Task* task, int mode);
int fn_80219544(int key);
}

template <>
CharaManager<PlayerTask>::CharaManager(atn::Task* parent) : atn::Task(parent) {
    mHead = 0;
    mCount = 0;
    mField50 = 0;
}

template <>
void CharaManager<PlayerTask>::LoopExecute() {
    PlayerTask* task = mHead;
    while (task != 0) {
        if (task->mField2BC.mBits.mActive) {
            CheckEffectActive__3gmkFPQ23atn4Task(&task->mEffectB0);
        }
        if (task->HasFlag4()) {
            task->mField1418++;
        } else {
            task->mField1418 = 0;
        }
        task = task->GetNext();
    }
}

template <>
void CharaManager<PlayerTask>::Draw() {
    PlayerTask* task = mHead;
    while (task != 0) {
        if (task->mField12A8.mBits.mActive) {
            fn_80089AD4(&task->mField1B4);
            task->mField12A8.mBits.mActive = 0;
        }
        task = task->GetNext();
    }
}

template <>
void CharaManager<PlayerTask>::AddChara(PlayerTask* task) {
    mCount++;
    if (mHead != 0) {
        mHead->LinkTail(task);
    } else {
        mHead = task;
    }
}

template <>
void CharaManager<PlayerTask>::RemoveChara(PlayerTask* task) {
    mCount--;
    if (task == mHead) {
        mHead = mHead->GetNext();
    } else {
        mHead->Unlink(task);
    }
}

template <>
void CharaManager<PlayerTask>::VFunc05() {
    PlayerTask* task = mHead;
    while (task != 0) {
        fn_8016E970(task, 2);
        task->SetTaskPause(0);
        task = task->GetNext();
    }
}

template <>
void CharaManager<PlayerTask>::DeleteAll() {
    PlayerTask* task = mHead;
    while (task != 0) {
        fn_800D2338(task);
        task = task->GetNext();
    }
}

template <>
PlayerTask* CharaManager<PlayerTask>::GetLastChara() {
    PlayerTask* last = 0;
    PlayerTask* task = mHead;
    if (task != 0 && task->GetNext() != 0) {
        last = task;
        while (last->GetNext() != 0) {
            last = last->GetNext();
        }
    }
    return last;
}

template <>
PlayerTask* CharaManager<PlayerTask>::FindByField50(int value) {
    PlayerTask* task = mHead;
    while (task != 0) {
        if (value == task->mField50) {
            return task;
        }
        task = task->GetNext();
    }
    return 0;
}

template <>
PlayerTask* CharaManager<PlayerTask>::FindByField58(int value) {
    PlayerTask* task = mHead;
    while (task != 0) {
        if (value == task->mField58) {
            return task;
        }
        task = task->GetNext();
    }
    return 0;
}

template <>
PlayerTask* CharaManager<PlayerTask>::GetIndexChara(int index) {
    PlayerTask* task = mHead;
    int i = 0;
    while (task != 0) {
        if (index == i) {
            return task;
        }
        task = task->GetNext();
        i++;
    }
    return 0;
}

template <>
PlayerTask* CharaManager<PlayerTask>::FindByKey(int key) {
    int value = fn_80219544(key);
    PlayerTask* task = mHead;
    while (task != 0) {
        if (value == task->mField50) {
            return task;
        }
        task = task->GetNext();
    }
    return 0;
}

template <>
CharaManager<EnemyTask>::CharaManager(atn::Task* parent) : atn::Task(parent) {
    mHead = 0;
    mCount = 0;
    mField50 = 0;
}

template <>
void CharaManager<EnemyTask>::LoopExecute() {
    EnemyTask* task = mHead;
    while (task != 0) {
        if (task->mField2BC.mBits.mActive) {
            CheckEffectActive__3gmkFPQ23atn4Task(&task->mEffectB0);
        }
        if (task->HasFlag4()) {
            task->mField1418++;
        } else {
            task->mField1418 = 0;
        }
        task = task->GetNext();
    }
}

template <>
void CharaManager<EnemyTask>::Draw() {
    EnemyTask* task = mHead;
    while (task != 0) {
        if (task->mField12A8.mBits.mActive) {
            fn_80089AD4(&task->mField1B4);
            task->mField12A8.mBits.mActive = 0;
        }
        task = task->GetNext();
    }
}

template <>
void CharaManager<EnemyTask>::AddChara(EnemyTask* task) {
    mCount++;
    if (mHead != 0) {
        mHead->LinkTail(task);
    } else {
        mHead = task;
    }
}

template <>
void CharaManager<EnemyTask>::RemoveChara(EnemyTask* task) {
    mCount--;
    if (task == mHead) {
        mHead = mHead->GetNext();
    } else {
        mHead->Unlink(task);
    }
}

template <>
void CharaManager<EnemyTask>::VFunc05() {
    EnemyTask* task = mHead;
    while (task != 0) {
        fn_8016E970(task, 2);
        task->SetTaskPause(0);
        task = task->GetNext();
    }
}

template <>
void CharaManager<EnemyTask>::DeleteAll() {
    EnemyTask* task = mHead;
    while (task != 0) {
        fn_800D2338(task);
        task = task->GetNext();
    }
}

template <>
EnemyTask* CharaManager<EnemyTask>::GetLastChara() {
    EnemyTask* last = 0;
    EnemyTask* task = mHead;
    if (task != 0 && task->GetNext() != 0) {
        last = task;
        while (last->GetNext() != 0) {
            last = last->GetNext();
        }
    }
    return last;
}

template <>
EnemyTask* CharaManager<EnemyTask>::FindByField58(int value) {
    EnemyTask* task = mHead;
    while (task != 0) {
        if (value == task->mField58) {
            return task;
        }
        task = task->GetNext();
    }
    return 0;
}

template <>
CharaManager<NpcTask>::CharaManager(atn::Task* parent) : atn::Task(parent) {
    mHead = 0;
    mCount = 0;
    mField50 = 0;
}

template <>
void CharaManager<NpcTask>::LoopExecute() {
    NpcTask* task = mHead;
    while (task != 0) {
        if (task->mField2BC.mBits.mActive) {
            CheckEffectActive__3gmkFPQ23atn4Task(&task->mEffectB0);
        }
        if (task->HasFlag4()) {
            task->mField1418++;
        } else {
            task->mField1418 = 0;
        }
        task = task->GetNext();
    }
}

template <>
void CharaManager<NpcTask>::Draw() {
    NpcTask* task = mHead;
    while (task != 0) {
        if (task->mField12A8.mBits.mActive) {
            fn_80089AD4(&task->mField1B4);
            task->mField12A8.mBits.mActive = 0;
        }
        task = task->GetNext();
    }
}

template <>
void CharaManager<NpcTask>::AddChara(NpcTask* task) {
    mCount++;
    if (mHead != 0) {
        mHead->LinkTail(task);
    } else {
        mHead = task;
    }
}

template <>
void CharaManager<NpcTask>::RemoveChara(NpcTask* task) {
    mCount--;
    if (task == mHead) {
        mHead = mHead->GetNext();
    } else {
        mHead->Unlink(task);
    }
}

template <>
void CharaManager<NpcTask>::VFunc05() {
    NpcTask* task = mHead;
    while (task != 0) {
        fn_8016E970(task, 2);
        task->SetTaskPause(0);
        task = task->GetNext();
    }
}

template <>
NpcTask* CharaManager<NpcTask>::GetLastChara() {
    NpcTask* last = 0;
    NpcTask* task = mHead;
    if (task != 0 && task->GetNext() != 0) {
        last = task;
        while (last->GetNext() != 0) {
            last = last->GetNext();
        }
    }
    return last;
}

template <>
NpcTask* CharaManager<NpcTask>::FindByField58(int value) {
    NpcTask* task = mHead;
    while (task != 0) {
        if (value == task->mField58) {
            return task;
        }
        task = task->GetNext();
    }
    return 0;
}
