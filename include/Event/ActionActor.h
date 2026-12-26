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
    static ActionActorPosition* instance_;
};

class ActionActorMotion : public ActionProcessor, public atn::SingletonNoStatic<ActionActorMotion> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
    static ActionActorMotion* instance_;
};

class ActionActorFacial : public ActionProcessor, public atn::SingletonNoStatic<ActionActorFacial> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
    static ActionActorFacial* instance_;
};

class ActionActorEyes : public ActionProcessor, public atn::SingletonNoStatic<ActionActorEyes> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
    static ActionActorEyes* instance_;
};

class ActionActorPose : public ActionProcessor, public atn::SingletonNoStatic<ActionActorPose> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
    static ActionActorPose* instance_;
};

class ActionActorHeading : public ActionProcessor, public atn::SingletonNoStatic<ActionActorHeading> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
    static ActionActorHeading* instance_;
};

class ActionActorNode : public ActionProcessor, public atn::SingletonNoStatic<ActionActorNode> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
    static ActionActorNode* instance_;
};

class ActionActorSetting : public ActionProcessor, public atn::SingletonNoStatic<ActionActorSetting> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
    static ActionActorSetting* instance_;

private:
    int fn_80557E04(int player, const char* name);
    // Inlined in 0x80557F88, the names are descriptive.
    int IsEarring(int player, const char* name);
    int IsWaistcloth(int player, const char* name);
    int IsBust(int player, const char* name);
    void fn_80557F88(Actor* actor, int hair, int earring, int waistcloth, int bust);
};

class ActionActorWind : public ActionProcessor, public atn::SingletonNoStatic<ActionActorWind> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
    static ActionActorWind* instance_;
};

class ActionActorMaterial : public ActionProcessor, public atn::SingletonNoStatic<ActionActorMaterial> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
    static ActionActorMaterial* instance_;
};

}  // namespace Event

#endif  // EVENT_ACTIONACTOR_H
