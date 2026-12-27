#pragma once
// The classes of the variables that c2 sets when it is loaded. Each such variable has a start-up function of its own, so
// it is written as a definition with a constructor, and the marker above it is the start-up function's.
// c2 can put such constants into the data when it compiles a file (MscGlobalCtorOpt) and then drops the start-up function.
// The original's link did not do that, for a reason we do not know. The constructors store through a volatile reference
// to keep it from happening here.

#define GLOBAL_WRAPPERS         // access.h has the same classes without constructors

// c2 runs the start-up functions itself, more than once when a program calls it again (DoStartupInits): so their addresses
// stand in a section of their own, and what has to run at the end is registered with c2's own function in place of atexit.
extern "C" int __cdecl OurAtExit(void (__cdecl *function)());
#pragma warning(disable: 4075)          // about the section
#pragma init_seg(".rdata$init", OurAtExit)

enum TyBaseType {
    TY_NONE, TY_SIGNED, TY_UNSIGNED, TY_POINTER, TY_4, TY_FLOAT, TY_BLOCK, TY_7, TY_VOID, TY_9, TY_A, TY_B,
    TY_VECTOR_FLOAT, TY_VECTOR_DOUBLE, TY_VECTOR_INT, TY_F,
};

// The type of an operand: the size in bytes in the low 12 bits, the base type above.
class TupleType {
public:
    unsigned bits;
    TupleType(TyBaseType base, unsigned short size) { (volatile unsigned &)bits = base << 12 | size; }
};

// A global variable that only some threads may write or read; the class says which. The checks are not in this build.
class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
class NoValidation;
template <class T, class Validation> class AccessControlled {
public:
    T value;
    AccessControlled() { (T volatile &)value = 0; }
    AccessControlled(T initial) { (T volatile &)value = initial; }
};

// The other wrappers of global variables. A value that is changed under a lock:
class rwlock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    volatile T value;
    LockedAccess() { value = 0; }
};

// An object that is made when it is first asked for, by Init::create_new_value:
template <class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    volatile T value;
    SingletonPtr() { value = 0; }
};

// A number that several threads count up, and one that they may all set, to the same value.
template <class T> class InterlockedCounter {
public:
    volatile T value;
    InterlockedCounter() { value = 0; }
    InterlockedCounter(T initial) { value = initial; }
};
template <class T, class Validation> class RaceToWrite {
public:
    volatile T value;
    RaceToWrite() { value = 0; }
};
