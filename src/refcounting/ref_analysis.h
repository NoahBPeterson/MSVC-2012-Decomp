#pragma once
#include "symbol.h"
#include "flowblocks.h"


struct PushState {
    PushState *next;
    Tuple *instruction;
};
struct RefLifetimeInfo {
    Tuple *operand;
    char field_4[0x10];
    PushState *states;
    bool notMerged, merged;
    int field_1c;
    tagBV *sources;
};

__forceinline int lifetimeOf(Tuple *t)
{
    return ((1u << t->kind) & 0xe) ? t->sym->lifetime : 0;
}

__forceinline bool hasLifetime(Tuple *t)
{
    return ((1u << t->kind) & 0xe) && t->sym->kind != 2 && t->sym->lifetime;
}
