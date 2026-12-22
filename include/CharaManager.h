#ifndef CHARAMANAGER_H
#define CHARAMANAGER_H

#include "CharaTask.h"
#include "atn/Task.h"

// Each character task is a CharaTask (sizeof 0x1428, last member ends at 0x1424) with a link
// to the next task of its manager. PlayerTask and EnemyTask derive from it through
// BattleCharaTask (their destructors call 0x800E2D4C), whose members are not known yet.
class PlayerTask : public CharaTask {
public:
    void LinkTail(PlayerTask* task);  // 0x8054A644
    void Unlink(PlayerTask* task);    // 0x8054A660
    PlayerTask* GetNext() { return mNext; }

private:
    unsigned char mUnk1424[0x88];   // +0x1424, unknown
    PlayerTask* mNext;             // +0x14AC
};

class EnemyTask : public CharaTask {
public:
    void LinkTail(EnemyTask* task);   // 0x8035B808
    void Unlink(EnemyTask* task);     // 0x8035B824
    EnemyTask* GetNext() { return mNext; }

private:
    unsigned char mUnk1424[0x88];   // +0x1424, unknown
    EnemyTask* mNext;              // +0x14AC
};

class NpcTask : public CharaTask {
public:
    void LinkTail(NpcTask* task);     // 0x80547DFC
    void Unlink(NpcTask* task);       // 0x80547E18
    NpcTask* GetNext() { return mNext; }

private:
    NpcTask* mNext;  // +0x1424
};

// atn::Task::IsChildTaskAllQueried in the RSO.
extern "C" bool CheckCommonTask__13GimmickCommonFv(atn::Task* task);

template <typename T>
class CharaManager : public atn::Task {
public:
    explicit CharaManager(atn::Task* parent);
    virtual ~CharaManager() {}
    virtual bool Query() { return CheckCommonTask__13GimmickCommonFv(this); }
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
