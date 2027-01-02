#pragma once
// A global variable that only some threads may write or read; the second argument says which. The checks are not in this
// build. A file that defines such a variable includes startup.h instead, whose class has the constructors.
#ifndef GLOBAL_WRAPPERS
class ValidateNoWorkerWrite;
template <class T, class Validation> class AccessControlled {
public:
    T value;
};
#endif
