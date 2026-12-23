// Actions about the cameras of an event. The name of the original file is not known.
#pragma once
#ifndef EVENT_ACTIONCAMERA_H
#define EVENT_ACTIONCAMERA_H

#include "Event/ActionProcessor.h"
#include "MapPartsArea.h"

namespace Event {

class ActionCameraMode : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraMode> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

class ActionCameraEffect : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraEffect> {
public:
    // Set the fog and the reflection of an area of the map.
    void fn_8055BB0C(MapPartsArea::Area* area, const void* action);
    void fn_8055BC60(MapPartsArea::Area* area, void* param);
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

class ActionCameraShake : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraShake> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
};

class ActionCameraSetting : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraSetting> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

class ActionCameraFocus : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraFocus> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
};

class ActionCameraMotion : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraMotion> {
public:
    virtual int vfunc0(Action* action) { return 0; }
    virtual int vfunc1(Action* action, int mode);
};

class ActionCameraInertia : public ActionProcessor, public atn::SingletonNoStatic<ActionCameraInertia> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

}  // namespace Event

#endif  // EVENT_ACTIONCAMERA_H
