// MscGlobalCtorPrePass: for a function that initializes this module's globals, makes the call that stands for the
// effects of all initializers, and remembers the object that the function constructs. From misc.obj.
class TupleType {
    unsigned bits;
public:
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMBOL;
class Tuple {
public:
    void *vtable;
    Tuple *next;             // 0x04
    int opcode;              // 0x08
    unsigned char kind;      // 0x0c
    char field_d[0x17];
    tagSYMBOL *sym;          // 0x24
    char field_28[8];
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34

    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *sym);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee, unsigned char,
                           void (*insert)(Tuple *, Tuple *), Tuple *where);
};

class rwlock {
public:
    void Release() throw();
};
extern rwlock *global_symtab_lock;
class AutoReadLock {
    rwlock *lock;
    bool held;
public:
    AutoReadLock(rwlock *, char *, int) throw();
    ~AutoReadLock() { if (held) lock->Release(); }
};

struct tagSYMBOL;
struct tagSYMLIST;
struct SymTarget {
    char field_0[0x20];
    unsigned field_20;       // 0x20
};
struct SymDef {
    char field_0[4];
    SymTarget *target;       // 0x04
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    unsigned char kind;      // 0x08
    char field_9[3];
    SymDef *type;            // 0x0c
    char field_10[8];
    Tuple *def;              // 0x18  of a temporary: the instruction that sets it
    char field_1c[0x1f];
    int returnType;          // 0x3b
    char field_3f[5];
    unsigned returnSize;     // 0x44
    char field_48[0x45];
    unsigned char field_8d;  // 0x8d
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;        // 0x00
    tagSYMBOL *sym;          // 0x04
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> MscInitializerDummyFuncSymbol;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e8164;                          // functions whose effects the dummy function takes over

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;            // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;         // 0x00
    tagBLOCK *last;          // 0x04
};
struct tagFUNC {
    tagSYMBOL *entry;        // 0x00
    char field_4[4];
    tagFLOWGRAPH *graph;     // 0x08
};

extern __declspec(thread) tagSYMLIST *tls_3b8;          // free list entries
extern __declspec(thread) Tuple *tls_f5f0;              // a call to the dummy function
extern __declspec(thread) tagSYMBOL *tls_f5f4;          // the object that the constructor calls initialize

class SymbolEmission {
public:
    static tagSYMBOL *FindInitializerSymbol(tagSYMBOL *sym, int remove) throw();
};
int MscInitializerOptsAreAllowed(tagFUNC *func);
void SSMarkIsBottomUpSafe(tagSYMBOL *sym);
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short);
void MscMergeFuncInterf(tagSYMBOL *sym, tagSYMBOL *other);
int WpaTupIsCtorCall(Tuple *t);

// @ 0x100f4c20 forced 0,1,2,3,44,4,6,7,8,9,10,11,41,42,30,31,32,33,34,35,36,37,38,40,5,12,23,24,25,26,27,28,29/13,14,15,16,17,18,19,20,21,22,39,43; frame align on; conv ??0AutoReadLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4
void MscGlobalCtorPrePass(tagFUNC *f)
{
    tls_f5f4 = 0;
    tagSYMBOL *init;
    {
        AutoReadLock guard(global_symtab_lock, 0, 0);
        init = SymbolEmission::FindInitializerSymbol(f->entry, 0);
    }
    if (!init)
        return;
    f->entry->field_8d |= 8;
    if (!MscInitializerOptsAreAllowed(f))
        return;

    SSMarkIsBottomUpSafe(MscInitializerDummyFuncSymbol.value);
    TupleType type;
    type = p2type(MscInitializerDummyFuncSymbol.value->returnType & 0x1f,
                            MscInitializerDummyFuncSymbol.value->returnSize, 0, 0);
    Tuple *callee = Tuple::MakeCodeAddr(0x505, MscInitializerDummyFuncSymbol.value);
    tls_f5f0 = Tuple::MakeCall(0x545, type, 0, callee, 0, 0, 0);
    while (tagSYMLIST *entry = g_103e8164.value) {
        MscMergeFuncInterf(MscInitializerDummyFuncSymbol.value, entry->sym);
        g_103e8164.value = entry->next;
        entry->next = tls_3b8;
        tls_3b8 = entry;
    }

    // All constructor calls must be for objects of one type; tls_f5f4 is the first object.
    tagSYMBOL *sym;
    for (Tuple *t = f->graph->first->first; t; t = t->next) {
        switch (t->opcode) {
        case 0x50d: {
            if (t->src->kind != 3)
                continue;
            sym = t->src->sym;
            if (sym->kind != 8 && sym->kind != 7)
                continue;
            if (!sym->type->target || !(sym->type->target->field_20 & 0x4000))
                continue;
            Tuple *leaf;
            Tuple *use = Tuple::FindUse(t, &leaf);
            if (!use || leaf != use->src->next || !WpaTupIsCtorCall(use))
                continue;
            break;
        }
        case 0x510:
        case 0x525: {
            Tuple *dst = t->dst;
            if (dst->kind == 6 &&
                (!dst->src || ((1 << dst->src->kind & 6) && dst->src->sym->def)) &&
                (!dst->dst || ((1 << dst->dst->kind & 6) && dst->dst->sym->def)) &&
                dst->src->sym->def->kind == 0x12) {
                Tuple *from = dst->src->sym->def->src->sym->def->src;
                if (from->kind == 3)
                    sym = from->sym;
            } else if (dst->kind == 2) {
                sym = dst->sym;
            } else {
                continue;
            }
            if (sym->kind != 7 && sym->kind != 8)
                continue;
            if (!sym->type->target || !(sym->type->target->field_20 & 0x4000))
                continue;
            break;
        }
        default:
            continue;
        }
        if (tls_f5f4 && sym->type != tls_f5f4->type) {
            tls_f5f4 = 0;
            return;
        }
        tls_f5f4 = sym;
    }
}
