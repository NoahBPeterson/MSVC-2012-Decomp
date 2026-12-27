#pragma once
// The wrappers of global variables, for the files that use such variables. A file that defines one includes startup.h
// instead, whose classes have the constructors.
#ifndef GLOBAL_WRAPPERS
#define GLOBAL_WRAPPERS

// A variable that only some threads may write or read; the class says which. The checks are not in this build.
class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
class NoValidation;
template <class T, class Validation> class AccessControlled {
public:
    T value;
};

// A value that is changed under a lock.
class rwlock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};

#endif
