// build: ltcg /Oi /Zc:wchar_t-
// Batch 187: SduReplicateDeftree (sdsu.obj), libentry (p2symtab.obj), LmdBegin (lglobmd.obj).

struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

class Tuple {
public:
    void *vtable;                                  // 0x00
    Tuple *next;                                   // 0x04
    unsigned long opcode;                          // 0x08
    unsigned char kind;                            // 0x0c
    unsigned char flags;                           // 0x0d
    unsigned char field_e;                         // 0x0e
    unsigned char condition;                       // 0x0f
    TupleType type;                                // 0x10
    int field_14;                                  // 0x14
    Tuple *prev;                                   // 0x18
    unsigned operandFlags;                         // 0x1c
    unsigned short line;                           // 0x20
    unsigned short field_22;                       // 0x22
    tagSYM *sym;                                   // 0x24
    union { int field_28; tagSYM *reg; };           // 0x28
    tagSYM *indirectSym;                           // 0x2c
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    int field_38;                                  // 0x38
    unsigned char field_3c;                        // 0x3c
    char field_3d[0x1b];                           // 0x3d

    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char f);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off,
                                       Tuple *a, Tuple *b, unsigned int n, unsigned char cc);
    static unsigned char __fastcall QueryDefsLeaf(Tuple *instr, Tuple *leaf);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall AppendDst(Tuple *a, Tuple *b);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    void set_isGcPtrRef(unsigned char v);
};

// A symbol, as the SDSU and LMD code sees it.
struct tagSYM {
    TupleType field_0;                             // 0x00 the symbol's type
    char field_4[4];                               // 0x04
    unsigned char field_8;                         // 0x08
    unsigned char field_9;                         // 0x09
    unsigned char field_a;                         // 0x0a
    char field_b;                                  // 0x0b
    tagSYM *field_c;                               // 0x0c
    int field_10;                                  // 0x10
    char field_14[4];                              // 0x14
    Tuple *definition;                             // 0x18
    char field_1c[4];                              // 0x1c
    unsigned long field_20;                        // 0x20
    char field_24[0x20];                           // 0x24
    unsigned char field_44;                        // 0x44
};

// Its body stands in tuple/operands.cpp. It is here because the linked caller keeps x and t in ecx and edx over the call.
__declspec(noinline) unsigned char Tuple::QueryDefsLeaf(Tuple *instr, Tuple *leaf)
{
    for (Tuple *dst = instr->dst; dst; dst = dst->next)
        if (dst == leaf)
            return 1;
    return 0;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned char AlignOf(Tuple *t)
{
    unsigned char align = t->field_3c;
    __assume(t != 0);
    return align;
}

int __fastcall cant_replicate(Tuple *t);
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **a, Tuple **b);

// @ 0x1008cba0 forced 0,2,3,4,5,14,16,8,15,1,6,9,10,11,13,12/7; frame align pad
Tuple *__fastcall SduReplicateDeftree(Tuple *t, Tuple *x, Tuple **a, Tuple **b)
{
    Tuple *p = t->kind == 6 ? t->src : t;
    if (Tuple::QuerySideEffectHelper(t, 1) || cant_replicate(t)) {
        Tuple *dst = p->sym->definition->dst;
        Tuple *tmp = Tuple::MakeTmpVar(dst->type);
        Tuple *un = Tuple::MakeUnary(0x510, dst->type, tmp, dst, 0, 0);
        // Nothing else points to the two results: the test of t->kind below moves in front of the stores.
        Tuple **__restrict last = b;
        Tuple **__restrict first = a;
        *last = un;
        *first = un;
        if (t->kind == 6) {
            Tuple *ind = Tuple::MakeIndir(t->opcode, t->type, 0, 0, tmp, 0, t->field_28, AlignOf(t));
            if (x) {
                if (Tuple::QueryDefsLeaf(x, t))
                    Tuple::ReplaceDst(x, t, ind);
                else
                    Tuple::ReplaceSrc(x, t, ind);
                ind = Tuple::Copy(ind, MEMPOOL_ZERO);
            }
            return ind;
        }
        Tuple *copy = Tuple::Copy(tmp, MEMPOOL_ZERO);
        copy->type = t->type;
        return copy;
    }
    Tuple *r = SduReplicatePureTree(p->sym, a, b);
    if (KindOf(t) == 6) {
        r = Tuple::MakeIndir(t->opcode, t->type, 0, 0, r, 0, t->field_28, AlignOf(t));
        if (t->flags & 0x80)
            r->set_isGcPtrRef(1);
    }
    return r;
}

// ---------------------------------------------------------------------------
// libentry (p2symtab.obj): the symbol table's entry for a name, made if it is new.

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

enum tagSSR_TYPE { };

#pragma pack(push, 1)
struct tagMOD {
    char field_0[8];                               // 0x00
    int field_8;                                   // 0x08
};
struct tagSYMBOL {
    tagSYMBOL *next;                               // 0x00
    char *name;                                    // 0x04
    tagMOD *module;                                // 0x08
    char field_c[0x14];                            // 0x0c
    unsigned long field_20;                        // 0x20
    char field_24[0x10];                           // 0x24
    unsigned char kind;                            // 0x34
    unsigned char field_35;                        // 0x35
    unsigned char flags36;                         // 0x36
    char field_37[4];                              // 0x37
    unsigned long field_3b;                        // 0x3b
    char field_3f[0x1d];                           // 0x3f
    unsigned char field_5c;                        // 0x5c
};
#pragma pack(pop)

struct SymbolEmission {
    static void __fastcall MarkAsCompilerGenerated(tagSYMBOL *sym);
};

extern tagSYMBOL *g_103ea220[0x80];

unsigned long __fastcall ModHashName(const char *name);
tagSYMBOL *__fastcall newsym(tagSSR_TYPE type, tagMEMPOOL pool);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key);
char *__fastcall pstrdup(const char *text, tagMEMPOOL pool);
tagSYMBOL *__fastcall symadd(tagSYMBOL *sym, int key);
int __fastcall to_be_emitted(tagSYMBOL *sym, int flag);
tagSYMBOL *__fastcall get_import_helper(tagSYMBOL *sym, int flag);
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *sym);
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int how);
void __fastcall CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate);
__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);
void __cdecl error(int, ...);
extern "C" int __cdecl strcmp(const char *, const char *);

static __forceinline unsigned EmissionOf(tagSYMBOL *sym)
{
    unsigned emission = (sym->field_3b >> 5) & 0xf;
    __assume(sym != 0);
    return emission;
}

// @ 0x10118780 forced 0,1,2,3,4,5,6,7,8,9,10,25,20,21,30,11,12,13,17,23,19/22,24,14,15,16,26,27,28,29,18; frame align on; conv ?get_import_helper@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; speed off; counts entry=1000 bi@9.0=0:0:0 fill; reg _found$1 ecx
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned hash = ModHashName(name) & 0x7f;
    unsigned bucket = hash;
    while (tagSYMBOL *entry = g_103ea220[bucket]) {
        const char *text = entry->name;
        __assume(text != 0);    // keeps the read apart from the comparison, so that it stays in front of it
        if (strcmp(text, name) == 0) {
            tagSYMBOL *found = g_103ea220[bucket];
            if (found->field_3b & 0x800) {
                tagSYMBOL *imported = get_import_helper(found, 0);
                lock->Release();
                return imported;
            }
            lock->Release();
            return found;
        }
        bucket = (bucket + 1) & 0x7f;
        if (bucket == hash)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1784);
    }
    tagSYMBOL *sym = newsym((tagSSR_TYPE)4, (tagMEMPOOL)4);
    SSSetKey(sym, newkey());
    char *copy = pstrdup(name, (tagMEMPOOL)4);
    __assume(sym != 0);
    sym->name = copy;
    sym->field_20 = flags;
    sym->field_3b = (sym->field_3b & 0xfffffe87) | 0x104087;
    if (!type)
        SymbolEmission::MarkAsCompilerGenerated(sym);
    sym = symadd(sym, 0);
    if (EmissionOf(sym) != 4) {
        if (!(sym->field_5c & 0x20))
            CgMarkInstantiateAndPropagate(sym, 1);
        if (!type && !(sym->field_20 & 0x2000))
            error(0x10c, und_namew(sym->field_3b & 0x400 ? get_nonimport(sym) : sym, 0), sym->module->field_8);
    }
    if (sym->field_3b & 0x400)
        g_103ea220[bucket] = get_nonimport(sym);
    else
        g_103ea220[bucket] = sym;
    to_be_emitted(sym, (sym->flags36 >> 5) & 1);
    lock->Release();
    return sym;
}

// ---------------------------------------------------------------------------
// LmdBegin (lglobmd.obj): the start of a local global-optimization pass over a function.

struct tagBV {
    char field_0[4];                               // 0x00
    unsigned char field_4;                         // 0x04 the pool it was made in
};

// The function's instruction list, as the LMD pass reads it: a head sentinel and a tail sentinel.
struct tagFUNCBody {
    char field_0[0x1c];                            // 0x00
    Tuple *first;                                  // 0x1c
    Tuple *last;                                   // 0x20
};
struct tagFUNCLists {
    tagFUNCBody *body;                             // 0x00
    tagFUNCBody *bodyEnd;                          // 0x04
};
struct tagFUNC {
    char field_0[8];                               // 0x00
    tagFUNCLists *field_8;                         // 0x08
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall LmdInsertExitLiveOut(Tuple *exit);
void __fastcall LmdBeginHandleEntry(Tuple *entry);

void __fastcall LmdBegin(tagFUNC *func, int flags);

