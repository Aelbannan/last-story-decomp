#ifndef CHARAMANAGER_H
#define CHARAMANAGER_H

#include "CharaTask.h"
#include "EnemyTask.h"
#include "NpcTask.h"
#include "PlayerTask.h"
#include "atn/Task.h"

// Each character task links to the next task of its manager: NpcTask derives from CharaTask directly,
// PlayerTask and EnemyTask through BattleCharaTask.
template <typename T>
class CharaManager : public atn::Task {
public:
    explicit CharaManager(atn::Task* parent);
    virtual ~CharaManager() {}
    virtual bool Query() { return IsChildTaskAllQueried(); }
    virtual void LoopExecute();
    virtual void Draw();
    virtual void VFunc05();

    void AddChara(T* task);
    void RemoveChara(T* task);
    void DeleteAll();
    T* GetLastChara();
    T* FindByField50(int value);
    T* FindByField58(int value);
    T* GetIndexChara(int index);
    T* FindByKey(int key);

    T* GetHead() { return mHead; }

protected:
    T* mHead;                // +0x48
    unsigned int mCount;     // +0x4C
    int mField50;            // +0x50
};

#endif  // CHARAMANAGER_H
