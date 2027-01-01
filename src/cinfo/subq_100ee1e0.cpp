// build: /Oi
// Creates the native entry symbol of a managed function: a copy of it named by
// its undecorated name, linked into the entry list. s itself is renamed
// "__t2m@<name>" when it has a segment.
#include "module.h"
#include "fesymbol.h"
#include <string.h>
#include "context.h"

struct tagCALLGRAPHNODE {
    int field_0;
    struct tagSYMBOL *sym;          // 0x04
    char field_8[0xc];
    int *rawCalls;                 // 0x14
};
struct initil;
struct EntrySymbols {
    struct tagSYMBOL *nativeEntry;  // 0x00
    struct tagSYMBOL *addressData;  // 0x04
    struct tagSYMBOL *field_8;      // 0x08
    struct tagSYMBOL *field_c;      // 0x0c
    int field_10;                  // 0x10
};
enum tagMEMPOOL { POOL_0 };
enum PutSymFlags { PUTSYM_0 };
struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};
template <class T> class InterlockedCounter {
public:
    volatile T value;
};

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern InterlockedCounter<long> ExtNumber;
extern tagSYMTAB Symtab0;

extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

char *getmem(unsigned, unsigned);
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
bool __stdcall ConvertDName(const char *, char *, unsigned);
tagCALLGRAPHNODE *CgAddNode(tagSYMBOL *, int);
void SsrSegmap(tagSYMBOL *, int);
char *pstrconcatdup(const char *, const char *, int);
tagSYMBOL *CiChangeManagedEntryToUnmanaged(tagSYMBOL *, tagSYMBOL *, int);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

static __forceinline unsigned Bit(unsigned flags, int at)
{
    unsigned bit = flags >> at & 1;
    __assume(bit <= 1);
    return bit;
}

// @ 0x100ee1e0 forced 0,2,3,4,5,6,8,9,10,11,12,14,16,18,19,20,22,23,24,25,26,27,28,29,31,32,30,17,1,21/7,15,13; shrinkwrap off; conv ?pstrconcatdup@@YIPADPBD0H@Z dead=2; conv ?CgAddNode@@YIPAUtagCALLGRAPHNODE@@PAUtagSYMBOL@@H@Z dead=1; prio _len$1 last
tagSYMBOL *__fastcall CiCreateNativeEntrySymbol(tagSYMBOL *s, int flag)
{
    tagSYMBOL *n;
    int hasBody;
    char *name;
    unsigned len;

    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->module->field_398 & 1)
        return 0;
    hasBody = Bit(s->bits, 15);
    if (hasBody && s->partner != 0)
        return s->partner;
    len = (unsigned)strlen(s->name) + 1;
    name = (char *)getmem(4, len);
    if (!ConvertDName(s->name, name, 0x8664))
        strcpy_s(name, len, s->name);
    n = dupsym(s, (tagMEMPOOL)4);
    if (s->storage == 4 && Bit(s->bits, 15) && !Bit(s->bits, 10)) {
        if (!(s->field_5c & 2)) {
            n->nextEntry = s->nextEntry;
            if (n->nextEntry != 0)
                n->nextEntry->prevLink = &n->nextEntry;
            s->nextEntry = n;
            n->prevLink = &s->nextEntry;
        } else {
            n->nextEntry = Eentry_list.value;
            Eentry_list.value = n;
            n->prevLink = &n->nextEntry;
        }
    }
    s->bits &= ~0x200u;
    SSSetKey(n, newkey());
    n->field_36 &= 0xf8;
    n->name = name;
    unsigned flags = n->flags | 0x420;
    __assume(flags != 0);
    n->flags = flags & 0xffdfefff;
    ((EntrySymbols *)n->field_54)->field_10 = 0;
    n->bits |= 0x20000;
    ((EntrySymbols *)n->field_54)->nativeEntry = s;
    if (Bit(s->bits, 10)) {
        n->bits &= 0xffff7bff;
        hasBody = 0;
    }
    n->size_24 = 0;
    if (hasBody) {
        if (s->node != 0) {
            tagCALLGRAPHNODE *cg = CgAddNode(n, 0);
            int *rec = (int *)getmem(4, 0xc);
            cg->rawCalls = rec;
            rec[1] = s->hash;
            *(short *)&rec[2] = 1;
        } else {
            n->node = 0;
        }
        n->field_88 = _InterlockedIncrement(&ExtNumber.value);
        n->field_5c &= 0xffff7cff;
        if (s->flags & 0x20)
            n->segment = (tagSYMBOL *)(long)s->segment->field_5e;
        s->partner = n;
        n->field_5c &= ~2u;
        n->token_9e = 0;
        n->field_a6 = 0;
        SsrSegmap(n, 0);
        if ((s->flags & 0x20) && s->field_b2 == 0 && n->segment->field_62 != 1) {
            n->name = pstrconcatdup("__t2m@", name, (int)n->segment);
            n->field_8c |= 0x10;
        }
    }
    ((EntrySymbols *)s->field_54)->nativeEntry = n;
    if (hasBody && !(s->field_5c & 0x10000))
        CiChangeManagedEntryToUnmanaged(s, n, 0);
    return putsym(&Symtab0, n, (PutSymFlags)0);
}
