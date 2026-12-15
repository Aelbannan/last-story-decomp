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

// Common layout of the character tasks managed by CharaManager<T>.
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

struct CharaPlayerNode : public CharaTaskCommon {
    unsigned char mPad141C[0x90]; // +0x141C
    CharaPlayerNode* mNext;       // +0x14AC
};

struct CharaEnemyNode : public CharaTaskCommon {
    unsigned char mPad141C[0x90]; // +0x141C
    CharaEnemyNode* mNext;        // +0x14AC
};

struct CharaNpcNode : public CharaTaskCommon {
    unsigned char mPad141C[0x8];  // +0x141C
    CharaNpcNode* mNext;          // +0x1424
};

template <typename T>
struct CharaManagerNode;

template <>
struct CharaManagerNode<PlayerTask> {
    typedef CharaPlayerNode Type;
};

template <>
struct CharaManagerNode<EnemyTask> {
    typedef CharaEnemyNode Type;
};

template <>
struct CharaManagerNode<NpcTask> {
    typedef CharaNpcNode Type;
};

template <typename T>
class CharaManager : public atn::Task {
public:
    typedef typename CharaManagerNode<T>::Type Node;

    explicit CharaManager(atn::Task* parent);
    virtual ~CharaManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Destroy();

    void AddChara(Node* task);
    void RemoveChara(Node* task);
    void DeleteAll();
    Node* GetLastChara();
    Node* FindByField50(int value);
    Node* FindByField58(int value);
    Node* GetIndexChara(int index);
    Node* FindByKey(int key);

protected:
    Node* mHead;             // +0x48
    unsigned int mCount;     // +0x4C
    int mField50;            // +0x50
};

#endif  // CHARAMANAGER_H
