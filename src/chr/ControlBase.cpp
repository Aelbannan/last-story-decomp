#include "chr/ControlBase.h"

#include <boost/bind.hpp>

namespace chr {

atn::Vector3 ControlBase::VFunc03() const { return mOwner->mPosition; }

boost::function<void()> ControlBase::VFunc02() const {
    return boost::bind(&CharaTask::SetControlMode, mOwner, mOwner->mPrevCtrlMode);
}

}  // namespace chr
