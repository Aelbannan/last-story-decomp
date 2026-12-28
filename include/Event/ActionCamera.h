// Actions about the cameras of an event. The name of the original file is not known.
#pragma once
#ifndef EVENT_ACTIONCAMERA_H
#define EVENT_ACTIONCAMERA_H

#include "Event/ActionProcessor.h"
#include "MapPartsArea.h"

namespace Event {

class ActionCameraMode : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraMode> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionCameraMode* instance_;
};

class ActionCameraEffect : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraEffect> {
public:
    // Set the fog and the haze of an area of the map. The names are descriptive.
    void SetAreaFog(MapArea* area, const void* action);
    void SetAreaHaze(MapArea* area, void* param);
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionCameraEffect* instance_;
};

class ActionCameraShake : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraShake> {
public:
    virtual int Update(Action* action) { return 0; }
    virtual int Notify(Action* action, int mode);
    static ActionCameraShake* instance_;
};

class ActionCameraSetting : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraSetting> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionCameraSetting* instance_;
};

class ActionCameraFocus : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraFocus> {
public:
    virtual int Update(Action* action) { return 0; }
    virtual int Notify(Action* action, int mode);
    static ActionCameraFocus* instance_;
};

class ActionCameraMotion : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraMotion> {
public:
    virtual int Update(Action* action) { return 0; }
    virtual int Notify(Action* action, int mode);
    static ActionCameraMotion* instance_;
};

class ActionCameraInertia : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraInertia> {
public:
    virtual int Update(Action* action);
    virtual int Notify(Action* action, int mode);
    static ActionCameraInertia* instance_;
};

}  // namespace Event

#endif  // EVENT_ACTIONCAMERA_H
