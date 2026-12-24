// build: /Oi
// Creates the native entry symbol of a managed function: a copy of it named by
// its undecorated name, linked into the entry list. s itself is renamed
// "__t2m@<name>" when it has a segment.
#include <string.h>

struct tagCILMETASCOPE {
    int field_0;
};
struct tagCALLGRAPHNODE {
    int field_0;
    struct tagSYMBOL *sym;          // 0x04
    char field_8[0xc];
    int *rawCalls;                 // 0x14
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
    char field_2f8[0xa0];
    unsigned char field_398;        // 0x398
};
struct initil;
struct EntrySymbols {
    struct tagSYMBOL *nativeEntry;  // 0x00
    struct tagSYMBOL *addressData;  // 0x04
    struct tagSYMBOL *field_8;      // 0x08
    struct tagSYMBOL *field_c;      // 0x0c
    int field_10;                  // 0x10
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    const char *name;               // 0x04
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;              // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24;
    unsigned hash;                  // 0x28
    int field_2c;
    int field_30;
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    char field_40[0xd];
    unsigned field_4d;               // 0x4d
    char field_51[3];
    EntrySymbols *entries;          // 0x54
    tagCALLGRAPHNODE *node;         // 0x58
    union {
        unsigned field_5c;
        struct {
            unsigned char field_5c_0;
            unsigned char field_5d;
            int field_5e;
        };
    };
    unsigned char field_62;
    char field_63[0x1d];
    tagSYMBOL *nextEntry;            // 0x80
    tagSYMBOL **prevEntry;          // 0x84
    unsigned field_88;              // 0x88
    unsigned char field_8c;         // 0x8c
    char field_8d[5];
    tagSYMBOL *partner;             // 0x92
    tagSYMBOL *field_96;            // 0x96
    int field_9a;
    unsigned long token;            // 0x9e
    int field_a2;
    int field_a6;                   // 0xa6
    tagSYMBOL *field_aa;
    unsigned flags_ae;
    int field_b2;                   // 0xb2
};
#pragma pack(pop)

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

struct TLSSTATE {
    char field_0[0x848];
    tagMOD *module;
};
extern __declspec(thread) TLSSTATE tls_8;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern InterlockedCounter<long> ExtNumber;
extern tagSYMTAB Symtab0;
extern char g_10016380[];          // "__t2m@"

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

    TLSSTATE *state = &tls_8;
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
                n->nextEntry->prevEntry = &n->nextEntry;
            s->nextEntry = n;
            n->prevEntry = &s->nextEntry;
        } else {
            n->nextEntry = Eentry_list.value;
            Eentry_list.value = n;
            n->prevEntry = &n->nextEntry;
        }
    }
    s->bits &= ~0x200u;
    SSSetKey(n, newkey());
    n->field_36 &= 0xf8;
    n->name = name;
    unsigned flags = n->flags | 0x420;
    __assume(flags != 0);
    n->flags = flags & 0xffdfefff;
    n->entries->field_10 = 0;
    n->bits |= 0x20000;
    n->entries->nativeEntry = s;
    if (Bit(s->bits, 10)) {
        n->bits &= 0xffff7bff;
        hasBody = 0;
    }
    n->field_24 = 0;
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
        n->token = 0;
        n->field_a6 = 0;
        SsrSegmap(n, 0);
        if ((s->flags & 0x20) && s->field_b2 == 0 && n->segment->field_62 != 1) {
            n->name = pstrconcatdup(g_10016380, name, (int)n->segment);
            n->field_8c |= 0x10;
        }
    }
    s->entries->nativeEntry = n;
    if (hasBody && !(s->field_5c & 0x10000))
        CiChangeManagedEntryToUnmanaged(s, n, 0);
    return putsym(&Symtab0, n, (PutSymFlags)0);
}
