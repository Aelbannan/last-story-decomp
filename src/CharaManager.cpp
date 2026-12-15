#include "CharaManager.h"

extern "C" {
bool CheckCommonTask__13GimmickCommonFv(atn::Task* task);
int CheckEffectActive__3gmkFPQ23atn4Task(CharaEffectSlot* slot);
void fn_80089AD4(CharaSub1B4* sub);
void fn_800D2338(atn::Task* task);
void fn_8016E970(atn::Task* task, int mode);
int fn_80219544(int key);
int fn_8054A644(atn::Task* head, atn::Task* task);
int fn_8054A660(atn::Task* head, atn::Task* task);
int fn_8035B808(atn::Task* head, atn::Task* task);
int fn_8035B824(atn::Task* head, atn::Task* task);
int fn_80547DFC(atn::Task* head, atn::Task* task);
int fn_80547E18(atn::Task* head, atn::Task* task);
}

template <>
CharaManager<PlayerTask>::CharaManager(atn::Task* parent) : atn::Task(parent) {
    mHead = 0;
    mCount = 0;
    mField50 = 0;
}

template <>
void CharaManager<PlayerTask>::LoopExecute() {
    Node* task = mHead;
    while (task != 0) {
        if (task->mField2BC.mBits.mActive) {
            CheckEffectActive__3gmkFPQ23atn4Task(&task->mEffectB0);
        }
        if (task->HasFlag4()) {
            task->mField1418++;
        } else {
            task->mField1418 = 0;
        }
        task = task->mNext;
    }
}

template <>
void CharaManager<PlayerTask>::Draw() {
    Node* task = mHead;
    while (task != 0) {
        if (task->mField12A8.mBits.mActive) {
            fn_80089AD4(&task->mField1B4);
            task->mField12A8.mBits.mActive = 0;
        }
        task = task->mNext;
    }
}

template <>
void CharaManager<PlayerTask>::AddChara(Node* task) {
    mCount++;
    if (mHead != 0) {
        fn_8054A644(mHead, task);
    } else {
        mHead = task;
    }
}

template <>
void CharaManager<PlayerTask>::RemoveChara(Node* task) {
    mCount--;
    if (task == mHead) {
        mHead = mHead->mNext;
    } else {
        fn_8054A660(mHead, task);
    }
}

template <>
void CharaManager<PlayerTask>::Destroy() {
    Node* task = mHead;
    while (task != 0) {
        fn_8016E970(task, 2);
        task->SetTaskPause(0);
        task = task->mNext;
    }
}

template <>
void CharaManager<PlayerTask>::DeleteAll() {
    Node* task = mHead;
    while (task != 0) {
        fn_800D2338(task);
        task = task->mNext;
    }
}

template <>
CharaManager<PlayerTask>::Node* CharaManager<PlayerTask>::GetLastChara() {
    Node* last = 0;
    Node* task = mHead;
    if (task != 0 && task->mNext != 0) {
        last = task;
        while (last->mNext != 0) {
            last = last->mNext;
        }
    }
    return last;
}

template <>
CharaManager<PlayerTask>::Node* CharaManager<PlayerTask>::FindByField50(int value) {
    Node* task = mHead;
    while (task != 0) {
        if (value == task->mField50) {
            return task;
        }
        task = task->mNext;
    }
    return 0;
}

template <>
CharaManager<PlayerTask>::Node* CharaManager<PlayerTask>::FindByField58(int value) {
    Node* task = mHead;
    while (task != 0) {
        if (value == task->mField58) {
            return task;
        }
        task = task->mNext;
    }
    return 0;
}

template <>
CharaManager<PlayerTask>::Node* CharaManager<PlayerTask>::GetIndexChara(int index) {
    Node* task = mHead;
    int i = 0;
    while (task != 0) {
        if (index == i) {
            return task;
        }
        task = task->mNext;
        i++;
    }
    return 0;
}

template <>
CharaManager<PlayerTask>::Node* CharaManager<PlayerTask>::FindByKey(int key) {
    int value = fn_80219544(key);
    Node* task = mHead;
    while (task != 0) {
        if (value == task->mField50) {
            return task;
        }
        task = task->mNext;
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
    Node* task = mHead;
    while (task != 0) {
        if (task->mField2BC.mBits.mActive) {
            CheckEffectActive__3gmkFPQ23atn4Task(&task->mEffectB0);
        }
        if (task->HasFlag4()) {
            task->mField1418++;
        } else {
            task->mField1418 = 0;
        }
        task = task->mNext;
    }
}

template <>
void CharaManager<EnemyTask>::Draw() {
    Node* task = mHead;
    while (task != 0) {
        if (task->mField12A8.mBits.mActive) {
            fn_80089AD4(&task->mField1B4);
            task->mField12A8.mBits.mActive = 0;
        }
        task = task->mNext;
    }
}

template <>
void CharaManager<EnemyTask>::AddChara(Node* task) {
    mCount++;
    if (mHead != 0) {
        fn_8035B808(mHead, task);
    } else {
        mHead = task;
    }
}

template <>
void CharaManager<EnemyTask>::RemoveChara(Node* task) {
    mCount--;
    if (task == mHead) {
        mHead = mHead->mNext;
    } else {
        fn_8035B824(mHead, task);
    }
}

template <>
void CharaManager<EnemyTask>::Destroy() {
    Node* task = mHead;
    while (task != 0) {
        fn_8016E970(task, 2);
        task->SetTaskPause(0);
        task = task->mNext;
    }
}

template <>
void CharaManager<EnemyTask>::DeleteAll() {
    Node* task = mHead;
    while (task != 0) {
        fn_800D2338(task);
        task = task->mNext;
    }
}

template <>
CharaManager<EnemyTask>::Node* CharaManager<EnemyTask>::GetLastChara() {
    Node* last = 0;
    Node* task = mHead;
    if (task != 0 && task->mNext != 0) {
        last = task;
        while (last->mNext != 0) {
            last = last->mNext;
        }
    }
    return last;
}

template <>
CharaManager<EnemyTask>::Node* CharaManager<EnemyTask>::FindByField58(int value) {
    Node* task = mHead;
    while (task != 0) {
        if (value == task->mField58) {
            return task;
        }
        task = task->mNext;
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
    Node* task = mHead;
    while (task != 0) {
        if (task->mField2BC.mBits.mActive) {
            CheckEffectActive__3gmkFPQ23atn4Task(&task->mEffectB0);
        }
        if (task->HasFlag4()) {
            task->mField1418++;
        } else {
            task->mField1418 = 0;
        }
        task = task->mNext;
    }
}

template <>
void CharaManager<NpcTask>::Draw() {
    Node* task = mHead;
    while (task != 0) {
        if (task->mField12A8.mBits.mActive) {
            fn_80089AD4(&task->mField1B4);
            task->mField12A8.mBits.mActive = 0;
        }
        task = task->mNext;
    }
}

template <>
void CharaManager<NpcTask>::AddChara(Node* task) {
    mCount++;
    if (mHead != 0) {
        fn_80547DFC(mHead, task);
    } else {
        mHead = task;
    }
}

template <>
void CharaManager<NpcTask>::RemoveChara(Node* task) {
    mCount--;
    if (task == mHead) {
        mHead = mHead->mNext;
    } else {
        fn_80547E18(mHead, task);
    }
}

template <>
void CharaManager<NpcTask>::Destroy() {
    Node* task = mHead;
    while (task != 0) {
        fn_8016E970(task, 2);
        task->SetTaskPause(0);
        task = task->mNext;
    }
}

template <>
CharaManager<NpcTask>::Node* CharaManager<NpcTask>::GetLastChara() {
    Node* last = 0;
    Node* task = mHead;
    if (task != 0 && task->mNext != 0) {
        last = task;
        while (last->mNext != 0) {
            last = last->mNext;
        }
    }
    return last;
}

template <>
CharaManager<NpcTask>::Node* CharaManager<NpcTask>::FindByField58(int value) {
    Node* task = mHead;
    while (task != 0) {
        if (value == task->mField58) {
            return task;
        }
        task = task->mNext;
    }
    return 0;
}

template <>
CharaManager<NpcTask>::~CharaManager() {}

template <>
bool CharaManager<NpcTask>::Query() {
    return CheckCommonTask__13GimmickCommonFv(this);
}

template <>
CharaManager<EnemyTask>::~CharaManager() {}

template <>
bool CharaManager<EnemyTask>::Query() {
    return CheckCommonTask__13GimmickCommonFv(this);
}

template <>
CharaManager<PlayerTask>::~CharaManager() {}

template <>
bool CharaManager<PlayerTask>::Query() {
    return CheckCommonTask__13GimmickCommonFv(this);
}
