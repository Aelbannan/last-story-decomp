// Actions about the actors of an event. The name of the original file is not known.
#pragma once
#ifndef EVENT_ACTIONACTOR_H
#define EVENT_ACTIONACTOR_H

#include "Event/ActionProcessor.h"
#include "Event/Actor.h"

namespace Event {

class ActionActorPosition : public ActionProcessor, public atn::SingletonNoStatic<ActionActorPosition> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorMotion : public ActionProcessor, public atn::SingletonNoStatic<ActionActorMotion> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorFacial : public ActionProcessor, public atn::SingletonNoStatic<ActionActorFacial> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorEyes : public ActionProcessor, public atn::SingletonNoStatic<ActionActorEyes> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorPose : public ActionProcessor, public atn::SingletonNoStatic<ActionActorPose> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorHeading : public ActionProcessor, public atn::SingletonNoStatic<ActionActorHeading> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorNode : public ActionProcessor, public atn::SingletonNoStatic<ActionActorNode> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorSetting : public ActionProcessor, public atn::SingletonNoStatic<ActionActorSetting> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);

private:
    int fn_80557E04(int player, const char* name);
    void fn_80557F88(Actor* actor, int hair, int earring, int waistcloth, int bust);
};

class ActionActorWind : public ActionProcessor, public atn::SingletonNoStatic<ActionActorWind> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
};

class ActionActorMaterial : public ActionProcessor, public atn::SingletonNoStatic<ActionActorMaterial> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

}  // namespace Event

#endif  // EVENT_ACTIONACTOR_H
