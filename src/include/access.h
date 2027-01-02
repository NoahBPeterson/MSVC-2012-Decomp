#pragma once
// The wrappers of global variables, for the files that use such variables. A file that defines one includes startup.h
// instead, whose classes have the constructors.
#include "accesscontrolled.h"
#ifndef GLOBAL_WRAPPERS
#define GLOBAL_WRAPPERS

class ValidateNoWorkerAccess;
class NoValidation;

// A value that is changed under a lock.
class rwlock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};

#endif
