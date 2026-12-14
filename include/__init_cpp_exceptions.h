#ifndef INIT_CPP_EXCEPTIONS_H
#define INIT_CPP_EXCEPTIONS_H

extern "C" {
extern int fragmentID;

void __unregister_fragment(unsigned int fragmentID);

void __init_cpp_exceptions();
void __fini_cpp_exceptions();
}

#endif
