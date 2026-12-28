#pragma once
#ifndef LOGMESSAGETASK_H
#define LOGMESSAGETASK_H

#include "atn/Task.h"
#include "atn/ptr_string.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"

// sizeof 0x958. Creator 0x80478714 with the constructor inlined in it, destructor 0x8047882C, vtable 0x80790028.
// The name LogMessage is from LastWorld_tools.rso.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class LogMessageTask : public atn::Task {
public:
    // sizeof 0x90, constructor 0x804787CC, destructor 0x804787EC.
    struct LogMessage {
        LogMessage() : mUnk00(0), mUnk84(-1), mUnk88(0), mUnk8C(0) {}  // 0x804787CC

        // Inlined in 0x8047961C; the name is descriptive.
        bool IsSameText(const wchar_t* text) const {
            return atn::ptr_string_base<wchar_t, 0>(atn::static_string<64, wchar_t>(text).c_str()) == mUnk04.c_str();
        }

        int mUnk00;                          // +0x00, 0x804788E8
        atn::static_string<64, wchar_t> mUnk04;  // +0x04, text
        unsigned int mUnk84;                 // +0x84, 0x8047897C
        unsigned int mUnk88;                 // +0x88, 0x80478988
        int mUnk8C;                          // +0x8C, 0x80478990
    };

    explicit LogMessageTask(atn::Task* parent);
    virtual ~LogMessageTask();   // slot 0, 0x8047882C
    virtual bool Query();        // slot 1, 0x804788B4
    virtual void LoopExecute();  // slot 2, 0x804788BC
    virtual void Draw();         // slot 3, 0x80478A70

    static LogMessageTask* SetTask(atn::Task* parent);  // 0x80478714
    void fn_8047961C(const wchar_t* text, int color, int b, int c);

    static LogMessageTask* instance_;  // 0x8087F528

    atn::static_vector<LogMessage, 16> mUnk48;  // +0x48, count and elements of 0x90 bytes
    float mUnk94C;                              // +0x94C, 0x804787A4
    int mUnk950;                                // +0x950, 0x804787A8
    unsigned char mUnk954[0x4];                 // +0x954, unknown
};

#endif  // LOGMESSAGETASK_H
