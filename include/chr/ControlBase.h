#ifndef CHR_CONTROL_BASE_H
#define CHR_CONTROL_BASE_H

class CharaTask;

namespace chr {

struct Vec3 {
    float x;
    float y;
    float z;
};

struct CondTarget;

struct CondItem {
    unsigned char pad000[8];
    int mFlag;  // +0x08 of each 12-byte item (checked by fn_80097C08)
};

struct CondEntry {
    int mId;                 // +0x00
    CondTarget* mTarget;     // +0x04
    float mValue;            // +0x08 (owner+0x2E4 when entry 0 of the +0xB0 state)
    float mField0C;          // +0x0C
    float mLimit;            // +0x10
    float mField14;          // +0x14
    unsigned char mFlag18;   // +0x18
    unsigned char mFlag19;   // +0x19
    unsigned char pad01A[6]; // +0x1A
    float mField20;          // +0x20
    CondTarget* mSavedTarget; // +0x24
    float mSavedValue;       // +0x28
    float mSavedLimit;       // +0x2C
};

// Condition-effect state embedded at CharaTask +0xB0 (array stride 0x30).
struct CondState {
    unsigned char pad000[0x224];
    int mCount;              // +0x224
    CondItem* mItems;        // +0x228
    union {
        CondEntry mEntry0;       // +0x22C, size 0x30
        CondEntry mEntries[8];   // +0x22C, stride 0x30 (fn_80097D7C)
    };
    unsigned char pad3AC[0xCC]; // extends to owner+0x528
};

// Request struct built on the stack and passed to the owner's virtual
// action slot (call offset +0x40) by several controls.
struct ControlActionParam {
    int mId;         // +0x00
    int mField04;    // +0x04
    int mField08;    // +0x08
    int mField0C;    // +0x0C
    int mField10;    // +0x10
    float mField14;  // +0x14
    union {
        float mField18;  // +0x18
        int mInt18;      // +0x18
    };
    float mField1C;  // +0x1C
};

// Minimal owner interface for the virtual slots derived controls call on
// their CharaTask (slot 13 at +0x34, slot 17 at +0x44, slot 28 at +0x70).
// Signatures are inferred from those call sites.
class CharaTaskView {
public:
    virtual ~CharaTaskView();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot13(float a, float b, Vec3* vec, int flag);  // MW index 10, call offset +0x34
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot14(ControlActionParam* param);  // MW index 14, call offset +0x40
    virtual void Slot17();  // MW index 14, call offset +0x44
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot28(int arg);  // MW index 24, call offset +0x70

    unsigned char pad004[0x48 - 4];
    CharaTask* mLink48;              // +0x48
    unsigned char pad04C[4];
    int mField50;                    // +0x50
    unsigned char pad054[0xB0 - 0x54];
    CondState mCond;                 // +0xB0, size 0x478
    Vec3 mPos528;                    // +0x528
    Vec3 mVec534;                    // +0x534
    int mMode540;                    // +0x540
    unsigned char pad544[8];         // +0x544
    unsigned int mFlags54C;          // +0x54C
    unsigned char pad550[0xC];       // +0x550
    int mField55C;                   // +0x55C
    int mField560;                   // +0x560
    int mField564;                   // +0x564
    float mField568;                 // +0x568
    unsigned char pad56C[0xC];       // +0x56C
    float mField578;                 // +0x578
    unsigned char pad57C[0x10];      // +0x57C
    int mField58C;                   // +0x58C
    unsigned char pad590[0x30];      // +0x590
    unsigned int mFlags5C0;          // +0x5C0
    unsigned char pad5C4[0x6B8 - 0x5C4];
    Vec3 mVec6B8;                    // +0x6B8
    unsigned char pad6C4[0x7D8 - 0x6C4];
    float mField7D8;                 // +0x7D8
    unsigned char pad7DC[4];         // +0x7DC
    int mField7E0;                   // +0x7E0
    unsigned char pad7E4[0x948 - 0x7E4];
    float mField948;                 // +0x948
    unsigned char pad94C[0xC64 - 0x94C];
    int mFieldC64;                   // +0xC64
    unsigned char padC68[0xD04 - 0xC68];
    int mFieldD04;                   // +0xD04
    unsigned char padD08[4];         // +0xD08
    int mFieldD0C;                   // +0xD0C
    unsigned char padD10[0xD18 - 0xD10];
    int mFieldD18;                   // +0xD18
    unsigned char padD1C[0xF1C - 0xD1C];
    int mFieldF1C;                   // +0xF1C
    unsigned char padF20[0x10D8 - 0xF20];
    struct ControlSubState {
        unsigned char pad000[4];
        int mField04;
        int mField08;
        float mField0C;
        float mField10;
        float mField14;
        unsigned char pad018[0x20];
        float mField38;
    } mSub10D8;  // +0x10D8 (reset by fn_80129A48)
    unsigned char pad1114[0x12A4 - 0x1114];
    unsigned int mFlags12A4;         // +0x12A4
};

// Global game object reached through the sdata pointers below
// (frame delta at +0x3A4, mode at +0x540).
struct GameStateView {
    unsigned char pad000[0x3A4];
    float mDeltaTime;                // +0x3A4
    unsigned char pad3A8[0x540 - 0x3A8];
    int mMode540;                    // +0x540
};

// Abstract base of 158 chr::Control* classes (auto_03_80125320_text and
// auto_03_801A2290_text). The slot table has 22 entries (build/SLSEXJ/rtti.json).
// +0x04 is the owning CharaTask. Storage from +0x08 on is reused by derived
// controls as a frame counter / float timer / linked task, hence the unions.
class ControlBase {
public:
    virtual ~ControlBase() {}
    virtual int OnUpdate();                            // slot 1
    virtual void VFunc02(ControlBase* other);          // slot 2
    virtual void VFunc03(ControlBase* other);          // slot 3
    virtual void VFunc04(ControlBase* other);          // slot 4
    virtual void VFunc05();                            // slot 5
    virtual bool VFunc06();                            // slot 6
    virtual bool VFunc07();                            // slot 7
    virtual bool VFunc08();                            // slot 8
    virtual bool VFunc09();                            // slot 9
    virtual int VFunc10();                             // slot 10
    virtual bool VFunc11();                            // slot 11
    virtual bool VFunc12();                            // slot 12
    virtual bool VFunc13();                            // slot 13
    virtual void VFunc14();                            // slot 14
    virtual bool VFunc15();                            // slot 15
    virtual bool VFunc16();                            // slot 16
    virtual Vec3 VFunc17();                            // slot 17
    virtual bool VFunc18();                            // slot 18
    virtual int VFunc19();                             // slot 19
    virtual void VFunc20();                            // slot 20
    virtual void VFunc21();                            // slot 21
public:
    CharaTask* mOwner;  // +0x04
    union {
        int mCounter;          // +0x08 frame counter (decremented to zero)
        float mTimer;          // +0x08 float timer (AttackSetup)
        CharaTask* mTarget;    // +0x08 linked task (StickSword, Ride)
    };
    union {
        float mField0C;        // +0x0C
        int mInt0C;            // +0x0C counter/state (OneMotion, Ride)
        CharaTask* mPtr0C;     // +0x0C linked object (GmkBreakArmor)
    };
    union {
        float mField10;        // +0x10
        int mInt10;            // +0x10 (OneMotion)
    };
    union {
        float mField14;  // +0x14
        int mInt14;      // +0x14 counter (OneMotion)
    };
    union {
        float mField18;  // +0x18
        int mInt18;      // +0x18
    };
    float mField1C;  // +0x1C
    union {
        float mField20;        // +0x20
        int mInt20;            // +0x20 counter (ThrownSimple)
    };
    union {
        float mField24;    // +0x24
        int mInt24;        // +0x24
        struct {
            unsigned char mUnk24;   // +0x24
            unsigned char mUnk25;   // +0x25
            unsigned char pad26[2]; // +0x26
        };
    };
    union {
        float mField28;  // +0x28
        int mInt28;      // +0x28
    };
    float mField2C;  // +0x2C
    unsigned char pad030[8]; // +0x30
    union {
        unsigned char mField38;  // +0x38
        unsigned int mFlags38;   // +0x38
    };
    float mField3C;  // +0x3C (scale read by the base OnUpdate)
};

}  // namespace chr

extern "C" {
float fn_80097D7C(chr::CondState* state, int index);
void fn_80097C08(chr::CondState* state, float a, float b, int index, int id, int flagA, int flagB, int flagC);
int fn_80129A48(chr::CharaTaskView::ControlSubState* state, chr::Vec3* vec, float a, float b);
void fn_8016E4C4(CharaTask* owner, int arg);
void fn_8017AC3C(CharaTask* owner, int arg);
void fn_8013CB68(CharaTask* owner, chr::Vec3* vec, float a, int flag, float b);
void fn_804DA694(chr::GameStateView* state);
}

extern "C" chr::GameStateView* lbl_8087EFA8;
extern "C" chr::GameStateView* lbl_8087F610;

#endif  // CHR_CONTROL_BASE_H
