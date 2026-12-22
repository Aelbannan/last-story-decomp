#include "chr/ControlBase.h"

#include <boost/bind.hpp>

namespace chr {

atn::Vector3 ControlBase::VFunc03() { return mOwner->mPosition; }

boost::function<void()> ControlBase::VFunc02() {
    return boost::bind(&CharaTask::SetControlMode, mOwner, mOwner->mPrevCtrlMode);
}

}  // namespace chr
