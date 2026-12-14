#ifndef ATN_SEQUENCEHOLDER_SEQUENCEUNITBASE_H
#define ATN_SEQUENCEHOLDER_SEQUENCEUNITBASE_H

namespace atn {
namespace SequenceHolder {

class SequenceUnitBase {
public:
    virtual ~SequenceUnitBase();
    virtual int GetPriority();
};

}  // namespace SequenceHolder
}  // namespace atn

#endif  // ATN_SEQUENCEHOLDER_SEQUENCEUNITBASE_H
