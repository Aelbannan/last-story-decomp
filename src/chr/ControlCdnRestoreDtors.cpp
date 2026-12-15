#include "chr/ControlBase.h"

namespace chr {

class ControlCdnBetray : public ControlBase {
public:
    ~ControlCdnBetray();
};

class ControlCdnRestoreSleep : public ControlBase {
public:
    ~ControlCdnRestoreSleep();
};

class ControlCdnRestorePiyo : public ControlBase {
public:
    ~ControlCdnRestorePiyo();
};

class ControlCdnRestorePsycho : public ControlBase {
public:
    ~ControlCdnRestorePsycho();
};

ControlCdnBetray::~ControlCdnBetray() {}
ControlCdnRestoreSleep::~ControlCdnRestoreSleep() {}
ControlCdnRestorePiyo::~ControlCdnRestorePiyo() {}
ControlCdnRestorePsycho::~ControlCdnRestorePsycho() {}

}  // namespace chr
