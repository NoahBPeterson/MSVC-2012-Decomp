#pragma once
// A number that several threads count up. A file that defines one includes startup.h, whose class has the constructors.
#ifndef GLOBAL_WRAPPERS
template <class T> class InterlockedCounter {
public:
    volatile T value;
};
#endif
