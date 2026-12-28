// Actions about the actors of an event. The name of the original file is not known.
#pragma once
#ifndef EVENT_ACTIONACTOR_H
#define EVENT_ACTIONACTOR_H

#include "Event/ActionProcessor.h"
#include "Event/Actor.h"

namespace Event {

class ActionActorPosition : public ActionProcessor, public atn::SingletonNoStatic<ActionActorPosition> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionActorPosition* instance_;
};

class ActionActorMotion : public ActionProcessor, public atn::SingletonNoStatic<ActionActorMotion> {
public:
    virtual int Update(Action* action) { return 0; }
    virtual int Notify(Action* action, int mode);
    static ActionActorMotion* instance_;
};

class ActionActorFacial : public ActionProcessor, public atn::SingletonNoStatic<ActionActorFacial> {
public:
    virtual int Update(Action* action) { return 0; }
    virtual int Notify(Action* action, int mode);
    static ActionActorFacial* instance_;
};

class ActionActorEyes : public ActionProcessor, public atn::SingletonNoStatic<ActionActorEyes> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionActorEyes* instance_;
};

class ActionActorPose : public ActionProcessor, public atn::SingletonNoStatic<ActionActorPose> {
public:
    virtual int Update(Action* action) { return 0; }
    virtual int Notify(Action* action, int mode);
    static ActionActorPose* instance_;
};

class ActionActorHeading : public ActionProcessor, public atn::SingletonNoStatic<ActionActorHeading> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionActorHeading* instance_;
};

class ActionActorNode : public ActionProcessor, public atn::SingletonNoStatic<ActionActorNode> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionActorNode* instance_;
};

class ActionActorSetting : public ActionProcessor, public atn::SingletonNoStatic<ActionActorSetting> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionActorSetting* instance_;

private:
    int IsHair(int player, const char* name);  // 0x80557E04, name descriptive
    // Inlined in 0x80557F88, the names are descriptive.
    int IsEarring(int player, const char* name);
    int IsWaistcloth(int player, const char* name);
    int IsBust(int player, const char* name);
    // 0x80557F88, name descriptive
    void SetPBonesEnabled(Actor* actor, int hair, int earring, int waistcloth, int bust);
};

class ActionActorWind : public ActionProcessor, public atn::SingletonNoStatic<ActionActorWind> {
public:
    virtual int Update(Action* action) { return 0; }
    virtual int Notify(Action* action, int mode);
    static ActionActorWind* instance_;
};

class ActionActorMaterial : public ActionProcessor, public atn::SingletonNoStatic<ActionActorMaterial> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionActorMaterial* instance_;
};

}  // namespace Event

#endif  // EVENT_ACTIONACTOR_H
