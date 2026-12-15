#include "chr/ControlBase.h"

namespace chr {

class ControlCliffhangZanGurg : public ControlBase {
public:
    ~ControlCliffhangZanGurg();
};

class ControlEndCliffhangZanGurg : public ControlBase {
public:
    ~ControlEndCliffhangZanGurg();
};

class ControlStickZanGurgStand : public ControlBase {
public:
    ~ControlStickZanGurgStand();
};

class ControlStickZanGurgCliff : public ControlBase {
public:
    ~ControlStickZanGurgCliff();
};

ControlCliffhangZanGurg::~ControlCliffhangZanGurg() {}
ControlEndCliffhangZanGurg::~ControlEndCliffhangZanGurg() {}
ControlStickZanGurgStand::~ControlStickZanGurgStand() {}
ControlStickZanGurgCliff::~ControlStickZanGurgCliff() {}

}  // namespace chr
