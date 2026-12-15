#ifndef EVENT_PUPPETEER_H
#define EVENT_PUPPETEER_H

#include "atn/Task.h"

namespace Event {

template <typename T>
class Puppeteer : public atn::Task {
public:
    virtual ~Puppeteer();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
};

}  // namespace Event

#endif  // EVENT_PUPPETEER_H
