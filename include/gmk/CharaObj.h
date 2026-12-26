#ifndef GMK_CHARAOBJ_H
#define GMK_CHARAOBJ_H

#include "GimmickCommon.h"

namespace gmk {

class GmkChara;

class CharaObj : public GimmickCommon {
public:
    static CharaObj* SetTask(atn::Task* parent, int id, int no);

    CharaObj(atn::Task* parent, int id, int no);
    virtual ~CharaObj();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

private:
    GmkChara* mChara;  // +0xF4
    int mUnkF8;        // +0xF8
    float mUnkFC;      // +0xFC
};

}  // namespace gmk

#endif  // GMK_CHARAOBJ_H
