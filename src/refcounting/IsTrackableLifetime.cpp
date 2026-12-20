// refcounting.obj: RefCountingOpt::IsTrackableLifetime
#include "tuple.h"

// What Tuple::sym points at here (only the fields this function reads).
struct SymTypeInfo { char field_0[9]; unsigned char flags_9; unsigned char flags_a; };
struct TrackSym {
    char field_0[8];
    unsigned char kind;          // 0x08
    char field_9[3];
    SymTypeInfo *typeInfo;       // 0x0c
    char field_10[4];
    int field_14;
    int field_18;
    char field_1c[0x15];
    unsigned char flags_31;      // 0x31
};

class RefCountingOpt {
    bool IsTrackableLifetime(Tuple *t);
};

// @ 0x1019d850 open 96% layout: the profile moves the second type-flag test and the kind 5/3/6 compares behind the return; the build keeps them in line
bool RefCountingOpt::IsTrackableLifetime(Tuple *t)
{
    if (Tuple::QuerySideEffectHelper(t, 1) || t->kind == 6)
        return false;
    TrackSym *s = (TrackSym *)t->sym;
    if ((s->typeInfo->flags_9 & 2) && (s->typeInfo->flags_a & 0x80))
        return false;
    unsigned mask = 1 << t->kind;
    if ((mask & 6) && s->field_18)
        return false;
    unsigned char k = s->kind;
    if (k == 4) {
        if (s->flags_31 & 2)
            return false;
    } else if (k != 5 && k != 3 && k != 6) {
        return false;
    }
    return (mask & 0xe) && k != 2 && s->field_14;
}
