// Stack slot coloring.
#include "module.h"
#include "stacklocals.h"
#include "context.h"
struct tagFUNC;
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));

// A local that the stack allocates itself: kind 1, and the storage bits 1 to 3 say 2.
static __forceinline bool IsAutomatic(const tagSYMBOL *sym)
{
    return sym->kind == 1 && (sym->storage_3f & 0xe) == 2;
}

class StackPack {
    int field_0;
    static void unallocHelper(void *, tagSYMBOL *);
    static void initSymbolForCleanStackAllocHelper(void *, tagSYMBOL *);
    void initSymbolForCleanStackAlloc(tagSYMBOL *);
    bool IsEquivClassReferenced(tagSYM *);
    void StkInitAllocation(tagFUNC *);
    void FreeLocals(tagFUNC *);
    void AllocateAutomatics(tagFUNC *);
    void StkAllocateLocals(tagFUNC *, int);
    void StkBuildFreshStack(tagFUNC *, int);
public:
    static int NeedFreshStack();
protected:
    void ComputeLocalLiveness(tagFUNC *);
    void ComputeLiveOnDef(tagFUNC *);
    void ColoringStackLocals(tagFUNC *);
    void PartitionSortedColors(tagFUNC *, int);
};

// @ 0x1005efa0 forced 0,3,1,2
void StackPack::unallocHelper(void *, tagSYMBOL *sym)
{
    if (IsAutomatic(sym))
        sym->flags &= ~0x800u;
}

// @ 0x10191ff0 exact
void StackPack::initSymbolForCleanStackAllocHelper(void *context, tagSYMBOL *sym)
{
    ((StackPack *)context)->initSymbolForCleanStackAlloc(sym);
}

// @ 0x1017c6d0 forced conv ?StkInitAllocation@StackPack@@AAEXPAUtagFUNC@@@Z dead=0
void StackPack::FreeLocals(tagFUNC *func)
{
    field_0 = 0;
    walk_syms_with_context(1, this, initSymbolForCleanStackAllocHelper);
    StkInitAllocation(func);
}

// @ 0x1017c6a0 forced conv ?AllocateAutomatics@StackPack@@AAEXPAUtagFUNC@@@Z dead=1; conv ?StkAllocateLocals@StackPack@@AAEXPAUtagFUNC@@H@Z dead=0
void StackPack::StkBuildFreshStack(tagFUNC *func, int)
{
    FreeLocals(func);
    AllocateAutomatics(func);
    StkAllocateLocals(func, 0);
}

// @ 0x101a8c50 exact
void StackPack::ColoringStackLocals(tagFUNC *func)
{
    ComputeLocalLiveness(func);
    ComputeLiveOnDef(func);
}

// @ 0x10091fb0 forced 0,1,4,3,2
int StackPack::NeedFreshStack()
{
    return tlsContext.rtcStackVerify || ((tlsContext.module->flags_398 & 0x78000000) && tlsContext.hasGuards);
}

// @ 0x101aa530 forced 0,3,4,1,5,7,2,6
bool StackPack::IsEquivClassReferenced(tagSYM *sym)
{
    for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
        if (p->flags_a & 2)
            return true;
    return false;
}

#include <string.h>
char *getmem(unsigned, unsigned);
long allotemp(long, long);

// Rotate the colors between the two offset thresholds to the back.
// @ 0x101e62c0 forced counts entry=1000 L18#1=500/9000 L20#1=4000/5000 L20#2=2000/3000 L24#1=4000/5000 L24#2=2000/3000 L24#3=1000/2000 L27#1=400/600 L27#2=100/500 L35#1=5000/500 fill; speed off; reg _last$1 ebx; reg _dst$1 ebx; prio _dst$1 first; reg _tmp$1 ecx; reg t368 eax; order 7 15 < 12
void StackPack::PartitionSortedColors(tagFUNC *func, int)
{
    struct Color {
        void *members, *conflicts;
        int size, uses, offset, alignment;
        unsigned char level;
    };
    struct Pack {
        void *locals;
        Color *colors;
        char field_8[0x20];
        int colorCount, tempCount;
    };
    struct Function { char field_0[0xa4]; int offset; };
    Pack *pack = (Pack *)this;
    int saved = tlsContext.temp_base;
    tlsContext.temp_base = ((Function *)func)->offset;
    int base = -1, first = -1, last = -1;
    for (int i = pack->tempCount; i < pack->colorCount; ++i) {
        int offset = allotemp(pack->colors[i].size, pack->colors[i].alignment);
        if (first == -1 && offset > 128) {
            first = i;
            base = offset;
        }
        if (last == -1 && first != -1 && offset > base + 128)
            last = i;
    }
    if (first != -1 && last != -1) {
        int count = last - first;
        unsigned size = count * sizeof(Color);
        Color *tmp = (Color *)getmem(8, size);
        Color *dst = tmp;
        int i = first;
        do
            *dst++ = pack->colors[i++];
        while (--count);
        memmove(pack->colors + first, pack->colors + last, (pack->colorCount - last) * sizeof(Color));
        memcpy(pack->colors + (pack->colorCount - last + first), tmp, size);
    }
    tlsContext.temp_base = saved;
}
