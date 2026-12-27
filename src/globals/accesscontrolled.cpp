// build: ltcg
// globals.obj: the AccessControlled<T> runtime-check holder.

#include "startup_table.h"
class NoValidation {};

template <class T, class V> class AccessControlled {
public:
    T field_0;
    AccessControlled(long v);
};

extern AccessControlled<volatile long, NoValidation> RtcInitEmitted;

// @ 0x101c2c00 exact
AccessControlled<volatile long, NoValidation>::AccessControlled(long v)
{
    volatile int x;
    *(int *)&x = 0;
    x = x;
    RtcInitEmitted.field_0 = x;
    (void)RtcInitEmitted.field_0;
    (void)&RtcInitEmitted.field_0;
    (void)v;
}

// @ 0x10256c40 exact
AccessControlled<volatile long, NoValidation> RtcInitEmitted(0);
