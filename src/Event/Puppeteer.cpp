#include "Event/Puppeteer.h"

namespace atn {
class Model;
}
class CharaTask;

namespace Event {

template <>
Puppeteer<atn::Model>::~Puppeteer() {}

template <>
Puppeteer<CharaTask>::~Puppeteer() {}

}  // namespace Event
