// Batch 227: the symbol walk over a tuple list.

#include "tuple.h"

// The data handed to a SymWalk callback: 0x14 bytes.
struct tagSYMWALKDATA {
    int slot;               // +0
    void *field_4;          // +4
    void *field_8;          // +8
    int field_c;            // +0xc
    int field_10;           // +0x10: the argument the walk was started with
};

// The parts of a back-end symbol this walk reads (src/include/sym.h has the rest).
struct tagSYM {
    TupleType type;         // +0x00
    tagSYMBOL *symbol;      // +0x04
    unsigned char field_8;  // +8: its kind
    char field_9;
    unsigned char mark;     // +0xa: the bits a walk sets
    char field_b[0x18 - 0xb];
    Tuple *field_18;        // +0x18: a definition tuple
    char field_1c[4];
    tagSYM *field_20;       // +0x20
    tagSYM *field_24;       // +0x24
    tagSYM *field_28;       // +0x28
    tagSYM *field_2c;       // +0x2c
};

// What Tuple+0x3c points at for the kinds that carry one.
struct tagTUPLEAUX {
    void *field_0;          // +0
    void *field_4;          // +4
    char field_8[0x1c - 8];
    void *field_1c;         // +0x1c
    void *field_20;         // +0x20
    void *field_24;         // +0x24
    void *field_28;         // +0x28
    void *field_2c;         // +0x2c
};

// Something a tuple at +0x34 points at (not understood beyond these offsets).
struct tagTUPLELINK {
    char field_0[8];
    void *field_8;          // +8
    char field_c[0x34 - 0xc];
    tagTUPLELINK *field_34;  // +0x34
};

void __fastcall SymMarkVisited(tagSYMWALKDATA *data);

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)
#define TLS ((char *)((void **)__readfsdword(0x2c))[_tls_index])

static __forceinline void MarkSym(tagSYM *sym)
{
    sym->mark |= 2;
}

// ---- putsym (p2symtab.obj) ----
//
// The thread block at offset 8 is declared here as a whole object so that the
// walk of its 0x848 field keeps the original's `add eax, 8` TLS base.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// A reader-writer lock: a positive count is shared holders, a negative one an
// exclusive holder, whose thread is in owner.
class rwlock {
    void *lock;                 // 0x00
    long count;                 // 0x04
    unsigned long owner;        // 0x08
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --count;
    }
    __forceinline void Release()
    {
        if (count > 0) {
            _InterlockedDecrement(&count);
            ReleaseSRWLockShared(&lock);
        } else if (++count == 0) {
            owner = 0;
            ReleaseSRWLockExclusive(&lock);
        }
    }
};

struct tagMOD;
struct tagSYMTAB;
struct tagSYMLIST;

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    tagMOD *module;         // 0x08
    char field_c[0x1c];     // 0x0c
    unsigned long hash;     // 0x28
    char field_2c[8];       // 0x2c
    unsigned char kind;     // 0x34
    char field_35[2];       // 0x35
    unsigned long aliasKey; // 0x37
    union {                 // 0x3b: not aligned
        unsigned long flags_3b;
        struct {
            unsigned long : 5;
            unsigned long ssrKind : 4;   // bits 5..8
            unsigned long : 6;
            unsigned long ssrFlag : 1;   // bit 15
        };
    };
};
#pragma pack(pop)

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};

struct tagMOD {
    char field_0[0x388];
    unsigned char flags_388;   // 0x388
};

struct TlsBlock8 {
    char field_0[0x848];
    tagMOD *module;            // 0x848: the module of the file being compiled (TLS 0x850)
};
extern __declspec(thread) TlsBlock8 tls_8;

extern tagSYMTAB Symtab0;
extern rwlock *global_symtab_lock;
extern tagSYMBOL *GlobTypedefList;

enum PutSymFlags { PUT_DEFAULT = 0 };

tagSYMBOL *__fastcall ModPutSsr(tagSYMBOL *);
tagSYMBOL *__fastcall symtablook(tagSYMTAB *, unsigned long);
int __fastcall SsrFree(tagSYMBOL *);
tagSYMBOL *__fastcall ModCheckLocalGlobalSsr(tagSYMBOL *);
tagSYMBOL *__fastcall newsym(int, int);
unsigned long __fastcall SSSetKey(tagSYMBOL *, unsigned long);
void __fastcall SsrFixAaAddressed(tagSYMBOL *);
void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *);
void __fastcall addsegment(tagSYMBOL *);

// Put a symbol into a symbol table, merging or replacing it first when the
// table's policy says so.
// @ 0x10123080 open 71% frame: the link's and esp,-8 and the four-byte TLS base add are missing; regalloc: the ssr kind tests fold to one and/cmp mask; the import and global references differ in form
tagSYMBOL *__fastcall putsym(tagSYMTAB *table, tagSYMBOL *sym, PutSymFlags flags)
{
    bool global = table == &Symtab0;
    rwlock *lock = global_symtab_lock;
    if (global)
        lock->AcquireExclusive();
    tagSYMBOL *saved = sym;

    do {
        if (Ltcg.value) {
            if (table == &Symtab0) {
                sym = ModPutSsr(sym);
                break;
            }
        } else if (table == &Symtab0 && sym->kind == 0xb) {
            sym->next = GlobTypedefList;
            GlobTypedefList = sym;
            break;
        }

        TlsBlock8 *state = &tls_8;
        __assume(state != 0);
        if (state->module->flags_388 & 1) {
            unsigned char kind = sym->kind;
            if ((kind == 1 && sym->ssrKind == 2) ||
                (kind == 4 && !sym->ssrFlag)) {
                tagSYMBOL *found = symtablook(table, sym->hash);
                if (found) {
                    SsrFree(sym);
                    sym = found;
                    break;
                }
            }
        }

        if (Ltcg.value) {
            if ((sym->kind == 1 && sym->ssrKind == 2) ||
                (sym->kind == 4 && sym->ssrKind == 4)) {
                unsigned long key = sym->hash;
                if (ModCheckLocalGlobalSsr(sym) != sym) {
                    tagSYMBOL *n = newsym(0x21, 0);
                    SSSetKey(n, key);
                    sym = n;
                }
            }
        }

        {
            unsigned index = sym->hash & 0x3ff;
            sym->next = table->buckets[index];
            table->buckets[index] = sym;
        }
    } while (0);
    if (!(flags & 1))
        SsrFixAaAddressed(sym);
    if (sym->kind == 4)
        SsrTryAddEntryPredefinedInfo(sym);
    if (sym->kind == 9 && saved == sym)
        addsegment(sym);
    if (global)
        lock->Release();
    return sym;
}

// ---- RtcInsertAllocaChecks (gz.obj) ----
//
// The runtime-check pass: for each alloca intrinsic it makes sure the
// address-taken local of the function exists, builds the check on its address
// and guards the result.

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;              // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0x48 - 0xc];
    unsigned lineBase;          // 0x48
    long stackAlignment;        // 0x4c
    char field_50[0xc];
    unsigned char frameFlags;   // 0x5c
    char field_5d[0x87];
    unsigned flags;             // 0xe4
};

// The thread state fields used here (absolute offsets in the thread block).
struct ThreadState {
    char pad_0[0xdca0];
    TupleType currentType;      // 0xdca0
    char pad_dca4[0xe0ec - 0xdca4];
    tagSYM *addrTakenSym;       // 0xe0ec: the local whose address was taken
};
extern __declspec(thread) ThreadState tls_0;

extern tagSYMBOL *g_10028064;
extern char g_10028074[];
extern TupleType g_103e79cc;
extern tagSYM *SymExtractOpcode[];

void __fastcall InsertBefore(Tuple *, Tuple *);
void __fastcall InsertAfter(Tuple *, Tuple *);

tagSYM *__fastcall newname(short type, unsigned n, int flags, int pool, int a, unsigned long b);
Tuple *__fastcall MakeUserVar(tagSYM *sym);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeUnary(unsigned opcode, Tuple *a, TupleType type, Tuple *b);
Tuple *__fastcall MakeTmpVar(TupleType type);
Tuple *__fastcall MakeTmpUnary(unsigned opcode, Tuple *a, TupleType type,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeBinary(unsigned opcode, Tuple *a, TupleType type, Tuple *b, Tuple *c);
Tuple *__fastcall MakeDataAddr(unsigned opcode, tagSYM *sym,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeCodeAddr(unsigned opcode, Tuple *t, int n,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeCall(unsigned opcode, Tuple *b, TupleType type, Tuple *a);
void *__fastcall libentry(void *a, int b, int c);
void __fastcall ChangeSDSUtoSDMU(Tuple *t);
void __fastcall AppendSrc(Tuple *t, Tuple *src);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);

// @ 0x101a9cb0 open 90% layout: the profile moved the whole body to a cold piece; regalloc: InsertBefore is kept in a register where the original pushes it, and next lives in a register instead of [ebp-4]
void __fastcall RtcInsertAllocaChecks(tagFUNC *func)
{
    if (!(func->flags & 0x1000))
        return;

    ThreadState *tls = &tls_0;
    tls->addrTakenSym = 0;
    Tuple *userVar = 0;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (t->kind != 0x12 || t->intrinNum != 0xd8 || !t->dst)
            continue;

        if (!tls->addrTakenSym) {
            Tuple *after = Tuple::FindNext(func->graph->first->marker, 0x17);
            tls->addrTakenSym = newname(3, 8, 1, 0, 4, 0);
            tls->addrTakenSym->symbol = g_10028064;
            userVar = MakeUserVar(tls->addrTakenSym);
            MakeIntConst(tls->currentType, 0, InsertAfter, after);
            MakeUnary(0x510, userVar, tls->currentType, 0);
        }

        Tuple *next = t->next;
        Tuple *def = t->src->sym->field_18;
        Tuple *op = def->src;
        TupleType type = op->type;
        Tuple *tmpVar = MakeTmpVar(type);
        Tuple *tmpUnary = MakeTmpUnary(0x510, op, type, InsertBefore, def);
        Tuple *dstOfTmp = tmpUnary->dst;
        Tuple *konst = MakeIntConst(type, 0x24, InsertBefore, def);
        MakeBinary(0x52c, tmpUnary, type, dstOfTmp, konst);
        ReplaceSrc(def, def->src, tmpUnary);

        Tuple *dst = t->dst;
        if (((1 << dst->kind) & 6) && dst->sym->field_18)
            ChangeSDSUtoSDMU(t);

        Tuple *addr = MakeDataAddr((unsigned long)SymExtractOpcode[userVar->sym->field_8],
                                   userVar->sym, InsertBefore, next);
        Tuple *addrTmp = MakeTmpUnary(0x50d, addr, tls->currentType, InsertBefore, next);
        Tuple *addrTmp2 = MakeTmpUnary(0x50d, addrTmp, addrTmp->type, InsertBefore, next);
        Tuple *addrTmp3 = MakeTmpUnary(0x50d, dst, dst->type, InsertBefore, next);
        void *entry = libentry(g_10028074, 0, 0);
        Tuple *code = MakeCodeAddr(0x505, (Tuple *)entry, 4, InsertBefore, next);
        Tuple *call = MakeCall(0x545, 0, g_103e79cc, code);
        AppendSrc(call, addrTmp3->dst);
        AppendSrc(call, addrTmp2->dst);
        AppendSrc(call, addrTmp->dst);
        Tuple *limit = MakeIntConst(dst->type, 0x20, InsertBefore, next);
        MakeBinary(0x52c, dst, dst->type, dst, limit);
    }
}
