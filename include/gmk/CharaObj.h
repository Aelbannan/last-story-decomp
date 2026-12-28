#ifndef GMK_CHARAOBJ_H
#define GMK_CHARAOBJ_H

#include "GimmickCommon.h"

namespace gmk {

class GmkChara;

// Names of members and nested types: a word of the csv file or of the debug menu is real, every other one is descriptive.
// The same is true for the functions, apart from those that the RSO names.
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
    GmkChara* mChara;    // +0xF4
    int mHasFaceMotion;  // +0xF8
    float mUnkFC;        // +0xFC
};

}  // namespace gmk

#endif  // GMK_CHARAOBJ_H
