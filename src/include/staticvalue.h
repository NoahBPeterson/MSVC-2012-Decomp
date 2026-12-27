#pragma once
// A `static` variable of a function that starts at zero. Its class has a constructor, so the compiler sets it up at the first
// call of the function, and keeps a word in which each such variable of the function has a bit. (The original's class is
// AccessControlled, as a public name of PtInlEstInstrCount shows; access.h has that one without its constructor.)
template <class T> class StaticValue {
public:
    T value;
    __forceinline StaticValue() { value = 0; }
};
