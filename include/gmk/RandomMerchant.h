#ifndef GMK_RANDOMMERCHANT_H
#define GMK_RANDOMMERCHANT_H

#include "GameMessage.h"
#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "atn/SoundHandle.h"
#include "atn/static_string.h"

class RandomMerchantChara;

namespace gmk {

class RandomMerchant : public GimmickCommon {
public:
    // A merchant, a line CHARA_SET of the file. sizeof 0x29C. The name is descriptive.
    struct CharaSet {
        CharaSet()
            : mUnk280(-1), mUnk284(0), mUnk288(0), mUnk28C(0), mUnk290(0), mUnk294(-1), mUnk298(-1) {}

        atn::static_string<128, char> mUnk00;      // +0x000
        atn::static_string<128, char> mUnk80;      // +0x080
        atn::static_string<128, char> mUnk100[3];  // +0x100
        int mUnk280;                               // +0x280
        int mUnk284;                               // +0x284
        RandomMerchantChara* mUnk288;              // +0x288
        GimmickCommon* mUnk28C;                    // +0x28C
        int mUnk290;                               // +0x290
        int mUnk294;                               // +0x294
        int mUnk298;                               // +0x298
    };

    // A line APPEAR_POS of the file. sizeof 0x18. The name is descriptive.
    struct AppearPos {
        atn::Vector3 mPos;  // +0x00
        atn::Vector3 mRot;  // +0x0C
    };

    void SetItem(int itemId, int num, int price);  // inlined in LoopExecute, name is descriptive

    static RandomMerchant* SetTask(atn::Task* parent, int id, int no);  // 0x804310B0

    RandomMerchant(atn::Task* parent, int id, int no);  // 0x8043119C
    virtual ~RandomMerchant();                          // 0x80431388
    virtual bool Query();                               // 0x80431458
    virtual void LoopExecute();                         // 0x80431774
    virtual void Draw();                                // 0x80432390
    virtual bool Slot5();                               // 0x80432394
    virtual void Slot6();                               // 0x8043239C
    virtual void Slot8();                               // 0x80431760
    virtual atn::Model* GetCurrentModel() { return &mModel; }  // 0x80432CE8
    virtual int ScriptTrigger(ScriptParam* param);      // 0x80432728
    virtual bool Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg);  // 0x804328B8
    virtual void Slot17(CharaTask* chara);              // 0x804329BC
    virtual bool Slot22();                              // 0x80432898
    virtual int Slot23(int kind);                       // 0x80432C38
    virtual void Slot26(int state);                     // 0x80432840

protected:
    atn::Model mModel;         // +0x00F4
    atn::EfpFile mEfp;         // +0x04C4
    atn::Vector3 mUnk4D0;      // +0x04D0
    int mUnk4DC;               // +0x04DC
    atn::Vector3 mUnk4E0;      // +0x04E0
    int mUnk4EC;               // +0x04EC
    int mUnk4F0;               // +0x04F0
    int mUnk4F4;               // +0x04F4
    CharaSet mCharaSet[16];    // +0x04F8
    int mItem;                 // +0x2EB8
    int mUnk2EBC;              // +0x2EBC
    int mUnk2EC0;              // +0x2EC0
    AppearPos mAppearPos[16];  // +0x2EC4
    int mUnk3044;              // +0x3044
    int mUnk3048;              // +0x3048
    int mAppearBrank;          // +0x304C
    int mFirstAppearTime;      // +0x3050
    int mUnk3054;              // +0x3054
    int mTimeLimit;            // +0x3058
    float mUnk305C;            // +0x305C
    float mUnk3060;            // +0x3060
    int mUnk3064;              // +0x3064
    GameMessage mMessage;      // +0x3068
    atn::SoundHandle mSound;   // +0x30A0
};

}  // namespace gmk

#endif  // GMK_RANDOMMERCHANT_H
