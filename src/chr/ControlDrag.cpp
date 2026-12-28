#include "chr/ControlDrag.h"

#include <boost/bind.hpp>

#include "MemoryTag.h"

namespace chr {

ControlDraggingStart::ControlDraggingStart(CharaTask* owner, CharaTask* target) : ControlBase(owner) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_DRAGGING_START;
    atn::Model& model = *mOwner->GetModel();
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x218, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mOwner->StopMove();
    mOwner->mDragTarget = target;
}

int ControlDraggingStart::Execute() {
    atn::Model& model = *mOwner->GetModel();
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

ControlDraggedStart::ControlDraggedStart(CharaTask* owner, CharaTask* target) : ControlBase(owner) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_DRAGGED_START;
    atn::Model& model = *mOwner->GetModel();
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x21A, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mOwner->StopMove();
    mOwner->mDragger = target;
}

int ControlDraggedStart::Execute() {
    atn::Model& model = *mOwner->GetModel();
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

boost::function<void()> ControlDraggedStart::GetNextFunc() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_1, "", "", 0) ControlDragged(mOwner));
}

ControlDragged::ControlDragged(CharaTask* owner) : ControlBase(owner) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_DRAGGED;
    atn::Model& model = *mOwner->GetModel();
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x21B, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlDragged::Execute() { return 0; }

}  // namespace chr
