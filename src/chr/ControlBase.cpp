#include "chr/ControlBase.h"

#include <boost/bind.hpp>

#include "atn/MatrixUtil.h"

namespace chr {

atn::Vector3 ControlBase::VFunc03() const { return mOwner->mPosition; }

atn::Vector3 ControlBase::VFunc04() const {
    return atn::Vector3(0.0f, 0.0f, 1.0f) * atn::EulerMatrix(mOwner->GetDirection());
}

boost::function<void()> ControlBase::VFunc02() const {
    return boost::bind(&CharaTask::SetControlMode, mOwner, mOwner->mPrevCtrlMode);
}

}  // namespace chr
