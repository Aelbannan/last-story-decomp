#pragma once
#ifndef EVENT_DIALOGHEAD_H
#define EVENT_DIALOGHEAD_H

#include "CharaTask.h"
#include "atn/IRender.h"
#include "atn/SimpleArray.h"

namespace Event {

// Head of a character inside of the dialog window: a second CharaTask that is drawn with its own camera. sizeof
// 0x1A18 (allocation in 0x802251F8), constructor 0x8022526C, primary vtable 0x807838A0, IRender part at +0x1424
// with the vtable 0x80783984.
class DialogHead : public CharaTask, public atn::IRender {
public:
    // 0x802251F8, the name is in LastWorld_tools.rso, which also has SetSettings(const Config::DialogHeadConfig&).
    static DialogHead* SetTask(atn::Task* parent, const CharaTask* chara);

    DialogHead(atn::Task* parent, const CharaTask* chara);
    virtual ~DialogHead();       // slot 0, 0x80227FC0
    virtual bool Query();        // slot 1, 0x8022589C
    virtual void LoopExecute();  // slot 2, 0x80225DDC
    virtual void Draw();         // slot 3, 0x802262B8

    virtual int VFunc01();                            // IRender slot 1, 0x80227F98, that of the model
    virtual void Render(atn::RenderManager* pParam);  // IRender slot 2, 0x80226B48
    virtual void VFunc04(atn::RenderManager* pParam); // IRender slot 4, 0x80226320
    virtual void VFunc05();                           // IRender slot 5, 0x80227FA8, that of the model

private:
    const CharaTask* mChara;         // +0x1428: the character that speaks
    // +0x142C and +0x162C: two cameras of the unnamed class with constructor 0x8004B290 and sizeof 0x1F4.
    unsigned char mUnk142C[0x1F4];
    int mUnk1620;                    // +0x1620: 0
    int mUnk1624;                    // +0x1624: 1
    float* mUnk1628;                 // +0x1628: DrawHelper +0x70
    unsigned char mUnk162C[0x1F4];
    float mUnk1820;                  // +0x1820: 0
    int mUnk1824;                    // +0x1824: -1
    atn::Vector3 mUnk1828;           // +0x1828: set by Query
    float mUnk1834;                  // +0x1834: 0
    float mUnk1838;                  // +0x1838: 0
    float mUnk183C;                  // +0x183C: 0
    // Four elements of 0x70 bytes, constructor 0x802253D8, destructor 0x802253E4; each owns a loaded file.
    unsigned char mUnk1840[4][0x70];
    atn::SimpleArray<int> mUnk1A00;  // +0x1A00: the element type is unknown
    int mUnk1A08;                    // +0x1A08: 30
    int mUnk1A0C;                    // +0x1A0C
    int mUnk1A10;                    // +0x1A10: 0
    int mUnk1A14;                    // +0x1A14: 0
};

}  // namespace Event

#endif  // EVENT_DIALOGHEAD_H
