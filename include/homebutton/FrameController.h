#pragma once
#ifndef HOMEBUTTON_FRAMECONTROLLER_H
#define HOMEBUTTON_FRAMECONTROLLER_H

namespace homebutton {
class FrameController {
public:
    virtual ~FrameController() {}
    virtual void calc();

protected:
    float mMax;
    float mMin;
    float mValue;
    float mStep;
    int mEnabled;
    int mMode;
    bool mReturned;
};
}  // namespace homebutton

#endif  // HOMEBUTTON_FRAMECONTROLLER_H
