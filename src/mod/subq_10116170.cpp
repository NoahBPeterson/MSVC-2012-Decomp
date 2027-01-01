// mod.obj: ModCheckReplacedSymtabReferences. A symbol was referenced n times:
// count it, and mark it (or the symbol that replaces it) as referenced. The
// 2005 source gives the logic; the fields and helpers are the 2012 ones.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
#pragma pack(push, 1)
#pragma pack(pop)

tagSYMBOL *ModGetReplacedSymbol(tagSYMBOL *);
int ModMarkSymAsReferenced(tagSYMBOL *, int);
int SSSetIsVisited(tagSYMBOL *, int);
unsigned short InterlockedSaturatedAdd16(volatile unsigned short *, unsigned short);

// Fields read with an assertion (docs/codegen.md).
static __forceinline unsigned StorageOf(tagSYMBOL *s)
{
    unsigned v = s->storage_3b;
    __assume(s != 0);
    return v;
}
static __forceinline unsigned Bit15(tagSYMBOL *s)
{
    unsigned v = s->field_3b_15;
    __assume(s != 0);
    return v;
}
static __forceinline int KindOf(tagSYMBOL *s)
{
    int kind = s->kind;
    __assume(s != 0);
    return kind;
}
static __forceinline bool Replaceable(tagSYMBOL *s)
{
    int kind = s->kind;
    return (kind == 1 && (s->flags & 0x20)) || kind == 4;
}
static __forceinline tagMOD *CurrentModule()
{
    tagMOD **p = &tlsContext.module;
    __assume(p != 0);
    return *p;
}

// @ 0x10116170 forced 0,2,5,6,7,8,16,17,25,26,18,21,22,4,3,9,10,15,1,11,12,19,20~,23,24,13,14,27; frame align on; conv ?ModMarkSymAsReferenced@@YIHPAUtagSYMBOL@@H@Z dead=1; counts entry=1000 fill L12#3=1/99; speed off; recalc k1#1 off
void __fastcall ModCheckReplacedSymtabReferences(tagSYMBOL *s, unsigned short n)
{
    if (s->kind == 1)
        InterlockedSaturatedAdd16(&s->references_5d, n);
    if (s->module != CurrentModule() && Replaceable(s)) {
        s = ModGetReplacedSymbol(s);
        if (s == 0)
            return;
        if (KindOf(s) == 4 && StorageOf(s) == 5 && Bit15(s) && (s->flags5c & 0x20) == 0) {
            SSSetIsVisited(s, 1);
            ModMarkSymAsReferenced(s, 0);
        } else if ((KindOf(s) == 1 && StorageOf(s) == 1 && (s->flags & 0x40) == 0) ||
                   (s->kind == 4 && s->field_3b_16 && (s->flags36 & 1) == 0)) {
            SSSetIsVisited(s, 1);
            ModMarkSymAsReferenced(s, 0);
        }
    } else {
        if ((s->flags36 & 1) == 0 && s->module == CurrentModule())
            ModMarkSymAsReferenced(s, 0);
    }
}
