// build: /Zc:wchar_t- /Oi
#include "symtab.h"
#include "context.h"
extern "C" void *__cdecl memset(void *, int, unsigned);

enum INIT_TYPE { INIT_NONE = 0 };
char *getmem(unsigned, unsigned);
int MdmDataAlignment(tagSYMBOL *);
tagSYMBOL *symlook(unsigned long, tagMOD *);

// @ 0x101159e0 forced 0,2,3,1
initil *new_init(INIT_TYPE kind)
{
    initil *item = tlsContext.freeInits;
    if (item) {
        tlsContext.freeInits = item->next;
        memset(item, 0, sizeof(*item));
    } else {
        item = (initil *)getmem(31, sizeof(*item));
    }
    item->kind = kind;
    return item;
}

// @ 0x101b0820 forced 0,1,4,5,2,6,9,8,3/7
tagSYMBOL *symlooklocal(tagSYMTAB *table, unsigned long key, tagMOD *module)
{
    if (table) {
        for (tagSYMBOL *sym = table->buckets[key & 0x3ff]; sym; sym = sym->next) {
            if (sym->hash == key) {
                if (sym->field_34 == 0x21)
                    return symlook(sym->aliasKey, module);
                return sym;
            }
        }
    }
    return 0;
}

static __forceinline unsigned FieldC(tagSYMBOL *sym)
{
    unsigned value = (unsigned)sym->segment_int;
    __assume(sym != 0);             // keeps the compare apart from the zero of the logarithm
    return value;
}

// @ 0x101ab7b0 forced 0,1,4,5,6,7,8/2,3
void SsrSetAlignment(tagSYMBOL *sym)
{
    if (sym->field_34 != 1)
        return;
    if (FieldC(sym) || ((sym->flags_3b >> 5) & 15) == 3 || ((sym->flags_3b >> 5) & 15) == 2) {
        unsigned long size = MdmDataAlignment(sym);
        __assume(size != 0);        // keeps `log = 0` behind the call
        unsigned log = 0;
        while (size >>= 1)
            ++log;
        sym->alignmentLog2 = (unsigned char)log;
    }
}

// @ 0x1007adc0 forced 0,1,12,13,2,3,4,6,11,7,8,9,10,5~
int SsrIsAllocateGlobal(tagSYMBOL *sym)
{
    if (sym->field_34 != 1)
        return 0;
    switch ((sym->storageFlags >> 1) & 7) {
    case 1: case 3:
        return 0;
    case 2: case 4: case 6:
        switch ((sym->flags_3b >> 5) & 15) {
        case 1: case 3: case 4:
            return 1;
        case 2:
            return 0;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 3833);
            __assume(0); // assert calls fatal and cannot return.
        }
    default:
        return 0;
    }
}
