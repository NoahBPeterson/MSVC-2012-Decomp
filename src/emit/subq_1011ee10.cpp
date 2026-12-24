// build: ltcg
// Writes one list of initializer records (`initil`) into the segment of the symbol they belong to, through the record
// writer of the object format in use (emit.obj).
#include <intrin.h>

class ValidateNoWorkerWrite {
};
template<class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};

struct tagMOD;
struct tagSYMTAB;

enum { SYMBOL_MANAGED = 0x200000, SYMBOL_NO_TOKEN = 0x400000 };
enum { SEGMENT_ABSOLUTE = 0x14 };

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                 // 04
    tagMOD *module;             // 08
    tagSYMBOL *segment;         // 0c
    char field_10[8];
    int position;               // 18: where the next byte goes
    int field_1c;
    unsigned flags;             // 20
    char field_24[0x34 - 0x24];
    unsigned char storage;      // 34
    char field_35[6];
    unsigned field_3b_0 : 10;   // 3b
    unsigned isImport : 1;
    unsigned field_3b_11 : 6;
    unsigned perAppDomain : 1;
    unsigned field_3b_18 : 14;
    char field_3f[0x4c - 0x3f];
    unsigned char segmentKind;  // 4c
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x2ec];
    tagSYMBOL *codeSegment;     // 2ec
    char field_2f0[0x398 - 0x2f0];
    unsigned char flags;        // 398: 2: managed code
};

enum {
    INIT_SYMBOL = 0,
    INIT_FIRST_DATA = 1,
    INIT_ADDRESS = 2,
    INIT_CODE = 0xa,
    INIT_TOKEN = 0x14,
    INIT_BSS = 0x19,
    INIT_ADDRESS_1A = 0x1a,
};
struct initil {
    int kind;                   // 00
    initil *next;               // 04
    unsigned long target;       // 08: the key of the symbol whose address it is
    int offset;                 // 0c
    unsigned long key;          // 10
    tagSYMBOL *symbol;          // 14
    unsigned written : 1;       // 18
    unsigned field_18_1 : 31;
};

// The thread's state starts at offset 8 of its block. The link of this file alone shows offsets in the block, so the
// block is laid out here.
struct ThreadState {
    char field_8[0x850 - 8];
    tagMOD *compiland;          // 850
    char field_854[0xdd24 - 0x854];
    tagSYMBOL *function;        // dd24
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;
extern AccessControlled<int, ValidateNoWorkerWrite> InitialAppDomain;
extern AccessControlled<long (__fastcall *)(initil *, tagSYMBOL *, tagSYMBOL *, int), ValidateNoWorkerWrite> pob_initrec;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, tagSYMBOL *, int, unsigned), ValidateNoWorkerWrite>
    pob_funcptrreloc;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, tagSYMBOL *, int, unsigned), ValidateNoWorkerWrite>
    pob_tokenfuncptrreloc;
extern const unsigned short g_10016688[];

tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *get_nonimport(tagSYMBOL *);
tagSYMBOL *EmitGetSsrFromKey(unsigned long);
void __declspec(noreturn) assert(const unsigned short *, int);

static __forceinline tagMOD *CurrentCompiland()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state->compiland;
}

static __forceinline unsigned IsImport(const tagSYMBOL *symbol)
{
    unsigned value = symbol->isImport;
    __assume(value < 2);
    return value;
}

static __forceinline int StorageOf(const tagSYMBOL *symbol)
{
    int value = symbol->storage;
    __assume(value < 256);
    return value;
}

static __forceinline unsigned IsPerAppDomain(const tagSYMBOL *symbol)
{
    unsigned value = symbol->perAppDomain;
    __assume(value < 2);
    return value;
}

static __forceinline tagSYMBOL *CurrentFunction()
{
    return *(tagSYMBOL *volatile *)&tls_0.state.function;
}

#pragma optimize("t", on)      // the original is compiled for speed (it was hot in the profile)
// @ 0x1011ee10 open 85% regalloc: one instruction is in another place, all else is forced: the original loads isBss into edi again where the two pob_initrec paths meet, c2 does it at the end of the loop body, after t = t->next. With `reg _t$1 esi; reg _p$1 edi; reg _segment$1 ecx; reg _count$1 ecx; reg _value$1 eax; reg __tls_index$1 ebx; reg _first$1 eax; frame align pad; reg _isBss$1 edi; prio _t$1 first; reg __tls_array$1 esi; reg t606 ebx; prio t606 first; prio _first$1 last; prio _count$1 last` and `layout 0,1,2,4,6,12,13,14,16,17,18,22,23,24,25,26,27,28,56,57,58,61,62,63,64,65,19,20,21,59,60,29,30,31,32,37,39,55,33,34,35,36~,40,41,42,43,45,47,50,51,52,53,54,46,48,49,7,11,38,44/3~,5,8,9,10,15`. Prio and reg of every value, profile counts and barriers do not move that load
void obj_initializer(initil *first)
{
    int isBss = 0;
    tagSYMBOL *symbol = first->symbol;
    if (!symbol)
        symbol = symlook(first->key, CurrentCompiland());
    if (symbol && (StorageOf(symbol) == 1 || StorageOf(symbol) == 4) && IsImport(symbol))
        symbol = get_nonimport(symbol);

    tagSYMBOL *segment;
    switch (first->kind) {
    case INIT_BSS:
        isBss = 1;
    case INIT_SYMBOL:
        segment = symbol->segment;
        break;
    case INIT_CODE:
        segment = CurrentCompiland()->codeSegment;
        break;
    default:
        assert(g_10016688, 0x2ac);
    }

    int position = segment ? segment->position : 0;
    for (initil *t = first; t; t = t->next) {
        int kind = t->kind;
        if ((kind < INIT_CODE && kind >= INIT_FIRST_DATA) ||
            (kind != INIT_SYMBOL && kind != INIT_CODE && kind != INIT_BSS)) {
            tagMOD *compiland = tls_0.state.compiland;
            if (symbol && symbol->module)
                tls_0.state.compiland = symbol->module;
            if (segment) {
                do {
                    initil *p;
                    if (!isBss && (p = t, (tls_0.state.compiland->flags & 2) || FWvmAmbientManaged)) {
                        // The addresses of managed functions that follow each other share one relocation.
                        int count = 0;
                        initil *last;
                        for (; p; p = p->next) {
                            if (p->kind != INIT_ADDRESS_1A && p->kind != INIT_TOKEN && p->kind != INIT_ADDRESS)
                                break;
                            tagSYMBOL *target = EmitGetSsrFromKey(p->target);
                            if (target->storage != 4 || !(target->flags & SYMBOL_MANAGED))
                                break;
                            ++count;
                            if (count & 0xffff0000) {
                                --count;
                                break;
                            }
                            last = p;
                        }
                        if (count) {
                            unsigned how;
                            if (CurrentFunction() && IsPerAppDomain(CurrentFunction()) && t->kind != INIT_TOKEN) {
                                if (InitialAppDomain)
                                    how = 4, _ReadWriteBarrier();     // keeps c2 from computing it without a branch
                                else
                                    how = 8;
                            } else {
                                how = 0;
                            }
                            if (t->kind == INIT_TOKEN) {
                                if (!(symbol->flags & SYMBOL_NO_TOKEN))
                                    pob_tokenfuncptrreloc(segment, symbol, count, 0);
                            } else {
                                pob_funcptrreloc(segment, symbol, count, how);
                            }
                            do {
                                int start = segment->position;
                                --count;
                                segment->position = start + pob_initrec(t, symbol, segment, 0);
                                t = t->next;
                            } while (count);
                            t = last;
                            break;
                        }
                    }
                    int start = segment->position;
                    segment->position = start + pob_initrec(t, symbol, segment, isBss);
                } while (0);
            }
            tls_0.state.compiland = compiland;
        } else if (kind == INIT_SYMBOL || kind != INIT_CODE) {     // the first test spares the original a compare
            if (segment)
                segment->position = t->offset + symbol->position;
        }
    }

    if (segment && segment->segmentKind != SEGMENT_ABSOLUTE)
        segment->position = position;
    first->written = 1;
}
#pragma optimize("", on)
