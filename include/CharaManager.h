#ifndef CHARAMANAGER_H
#define CHARAMANAGER_H

#include "atn/Task.h"

class PlayerTask;
class EnemyTask;
class NpcTask;

struct CharaEffectSlot {
    unsigned char mPad[4]; // +0x00
};

union CharaTaskFlags12A8 {
    unsigned int mRaw; // +0x00
    struct {
        unsigned int mPad00 : 9; // bits 0..8
        unsigned int mActive : 1; // bit 9
        unsigned int mRest : 22;  // bits 10..31
    } mBits;
};

union CharaTaskFlags2BC {
    unsigned int mRaw; // +0x00
    struct {
        int mPad00 : 29; // bits 0..28
        int mActive : 1; // bit 29
        int mRest : 2;   // bits 30..31
    } mBits;
};

struct CharaSub1B4 {
    unsigned char mPad[4]; // +0x00
};

// Members of the character tasks that CharaManager<T> reads.
struct CharaTaskCommon : public atn::Task {
    unsigned char mPad48[8];      // +0x48
    int mField50;                 // +0x50
    unsigned char mPad54[4];      // +0x54
    int mField58;                 // +0x58
    unsigned char mPad5C[0x54];   // +0x5C
    CharaEffectSlot mEffectB0;    // +0xB0
    unsigned char mPadB4[0x100];  // +0xB4
    CharaSub1B4 mField1B4;        // +0x1B4
    unsigned char mPad1B8[0x104]; // +0x1B8
    CharaTaskFlags2BC mField2BC;  // +0x2BC
    unsigned char mPad2C0[0xFE8]; // +0x2C0
    CharaTaskFlags12A8 mField12A8;// +0x12A8
    unsigned char mPad12AC[0x16C];// +0x12AC
    int mField1418;               // +0x1418

    bool HasFlag4() const { return (GetFlags() & 4) == 4; }
};

class PlayerTask : public CharaTaskCommon {
public:
    void LinkTail(PlayerTask* task);  // 0x8054A644
    void Unlink(PlayerTask* task);    // 0x8054A660
    PlayerTask* GetNext() { return mNext; }

private:
    unsigned char mPad141C[0x90]; // +0x141C
    PlayerTask* mNext;            // +0x14AC
};

class EnemyTask : public CharaTaskCommon {
public:
    void LinkTail(EnemyTask* task);   // 0x8035B808
    void Unlink(EnemyTask* task);     // 0x8035B824
    EnemyTask* GetNext() { return mNext; }

private:
    unsigned char mPad141C[0x90]; // +0x141C
    EnemyTask* mNext;             // +0x14AC
};

class NpcTask : public CharaTaskCommon {
public:
    void LinkTail(NpcTask* task);     // 0x80547DFC
    void Unlink(NpcTask* task);       // 0x80547E18
    NpcTask* GetNext() { return mNext; }

private:
    unsigned char mPad141C[0x8];  // +0x141C
    NpcTask* mNext;               // +0x1424
};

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

protected:
    T* mHead;                // +0x48
    unsigned int mCount;     // +0x4C
    int mField50;            // +0x50
};

#endif  // CHARAMANAGER_H
