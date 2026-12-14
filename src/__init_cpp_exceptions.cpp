#include "__init_cpp_exceptions.h"

int fragmentID = -2;

void __init_cpp_exceptions() { /* TODO */ }

void __fini_cpp_exceptions() {
    if (fragmentID != -2) {
        __unregister_fragment(fragmentID);
        fragmentID = -2;
    }
}
