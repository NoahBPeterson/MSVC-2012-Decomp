// build: ltcg /O2
// The first walk over a function's instructions: which symbols have their address taken, which globals and which
// restrict variables the interference pass has to track, and whether the function can throw (interf.obj).

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;

class TupleType {
public:
    union {
        unsigned bits;                          // bits 12..16: the base type
        struct { unsigned short size : 12; };
    };
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { unsigned short n = size; __assume(this != 0); return n; }
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

enum { TUPLE_IS_INSTR = 1 };

// The layout of tuple.h, with the member functions that this file needs.
class Tuple {
public:
    void *vtable;
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d
    unsigned char field_e, field_f;
    TupleType type;                             // 0x10
    int field_14;
    Tuple *prev;                                // 0x18
    unsigned operandFlags_0 : 7;                // 0x1c
    unsigned isSingleUse : 1;
    unsigned isVolatile : 1;
    unsigned operandFlags_9 : 23;
    unsigned short line, field_22;
    union { tagSYM *sym; unsigned short rangeNumber; unsigned char rangeBytes[2]; };     // 0x24
    int field_28;
    Tuple *parameters;                          // 0x2c
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34
    int field_38;
    union { int field_3c; Tuple *inlineList; };
    int field_40, field_44;
    unsigned short intrinNum;                   // 0x48

    unsigned char get_kind();
    tagSYM *get_sym();
    static Tuple *FindNext(Tuple *, unsigned char kind);
    static Tuple *FindPrev(Tuple *, unsigned char kind);
    static Tuple *MakePragma(unsigned long code);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **leaf);
    static Tuple *FindMemRef(Tuple *t, Tuple *leaf, Tuple **list);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static void SetManagedInfoFromTuple(Tuple *t, Tuple *from);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static void Remove(Tuple *t, int);
    static void Free(Tuple *t);
};

struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { ItfPool = 5 };
tagBV *BvAllocPbv(tagMEMPOOL);

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, Ltcg;
extern const unsigned long SymExtractOpcode[];

class BottomUpInformation {
    char field_0[0x39];
    unsigned char byte_39;
    unsigned char field_3a_0 : 4;
    unsigned char ipIsNoThrow : 1;              // 0x3a
    unsigned char field_3a_5 : 3;
    bool CanWriteRealValue();
public:
    static bool IsReadDeterministic(tagSYMBOL *);
    __forceinline bool IsNoThrow();
    void set_ipIsNoThrow(bool value);
};
struct SymInfo {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x48];
    BottomUpInformation info;                   // 0x50
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                             // 0x20
    int field_24;
    unsigned number;                            // 0x28
    char field_2c[8];
    unsigned char kind;                         // 0x34
    char field_35[2];
    Tuple *label;                               // 0x37
    unsigned typeKind : 5;                      // 0x3b
    unsigned storage : 4;
    unsigned field_3b_9 : 1;
    unsigned isNoThrow : 1;
    unsigned field_3b_11 : 4;
    unsigned hasSummary : 1;
    unsigned field_3b_16 : 16;
    unsigned char isRestrict : 1;               // 0x3f
    unsigned char field_3f_1 : 7;
    unsigned char field_40_0 : 2;
    unsigned char isWpaNoRestrict : 1;          // 0x40
    unsigned char field_40_3 : 5;
    char field_41[0x17];
    SymInfo *summary;                           // 0x58
};
#pragma pack(pop)
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind;                         // 0x08
    unsigned char flags;                        // 0x09
    unsigned char flags_a;
    unsigned char flags_b;
    tagSYM *root;                               // 0x0c
    tagSYM *next;                               // 0x10
    int field_14;
    Tuple *definition;                          // 0x18
    char field_1c[8];
    int size;                                   // 0x24
    int offset;                                 // 0x28
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagGRAPH *graph;
    char field_c[0xd8];
    unsigned field_e4_0 : 5;                    // 0xe4
    unsigned hasEh : 1;
    unsigned isNaked : 1;
    unsigned field_e4_7 : 25;
};
struct GlobalNode {
    GlobalNode *next;
    tagSYM *sym;
};
struct SymEntry {
    SymEntry *next;
    tagSYMBOL *symbol;
    int field_8[2];
    unsigned char isWpaNoRestrict : 1;          // 0x10
};
// The thread's state, from its offset 8 on.
struct ThreadState {
    char field_0[0x6e4];
    int isWorker;                               // 0x6e4
    char field_6e8[0x168];
    SymEntry *symbolMap[1024];                  // 0x850
    char field_1850[0xdcec - 0x1850];
    int isWpa;                                  // 0xdcec
    char field_dcf0[8];
    int field_dcf8;
    char field_dcfc[0x20];
    tagSYMBOL *current;                         // 0xdd1c
    char field_dd20[0xebdc - 0xdd20];
    GlobalNode *usedGlobals;                    // 0xebdc
    GlobalNode *restrictVars;                   // 0xebe0
    GlobalNode *field_ebe4;
    char field_ebe8[0x28];
    tagBV *field_ec10;
    char field_ec14[0x54];
    int tooBig;                                 // 0xec68
    char field_ec6c[0x108b8 - 0xec6c];
    int pragmaNumber;                           // 0x108b8
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// What an EH or asm instruction keeps for its scope.
struct EhScope {
    int field_0;
    int state;                                  // 0x04
    char field_8[8];
    struct EhLink *link;                        // 0x10
    char field_14[8];
    tagSYMBOL *end;                             // 0x1c
    char field_20[0x10];
    tagSYMBOL *otherEnd;                        // 0x30
};
struct EhLink {
    char field_0[0x20];
    struct EhOwner *owner;                      // 0x20
};
struct EhOwner {
    char field_0[0x10];
    tagSYMBOL *end;                             // 0x10
};
struct Funclet {
    int field_0;
    struct Handler *handler;                    // 0x04
};
struct Handler {
    char field_0[0x34];
    tagFUNC *func;                              // 0x34
};

int WpaSymIsUserRestrict(tagSYM *);
int WpaSymCanBeRestrict(tagSYM *);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);

int IsKnownRestrictUserVar(tagSYMBOL *);
int IsUsedUnaliasedGlobal(tagSYMBOL *);
void AddRestrictUserVar(tagSYM *);
void AddUsedUnaliasedGlobal(tagSYM *);
void FlagNakedAsmParams(tagFUNC *);
void ProcessAsmAliasing(Tuple *);
void ItfManagedStoreObjectFieldOffset(Tuple *);
int MscCorObjectAccessIntrin(unsigned short);
int FoundTooManyUsedUnaliasedGlobals(tagFUNC *, int, int);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// The functions below stand here because the whole-program link relies on what they do with the registers.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
__declspec(noinline) tagSYM *Tuple::get_sym() { return sym; }
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (sym->flags & 2)
        return;
    for (tagSYM *s = sym->root; s; s = s->next)
        s->flags |= 2;
}

void ProcessEhRange(Tuple *first, Tuple *last, int, int, int);
__declspec(noinline) void ProcessEhAliasing(Tuple *first, Tuple *last, int, int all, int hasEh, int tryRange)
{
    ProcessEhRange(first, last, all, hasEh, tryRange);
}
__declspec(noinline) void BottomUpInformation::set_ipIsNoThrow(bool)
{
    if (CanWriteRealValue())
        ipIsNoThrow = 1;
}
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline int IsReg(const Tuple *t) { return (1 << t->kind) & 6; }

// Do two symbols name the same storage, in whole or in part?
static __forceinline bool Overlaps(const tagSYM *a, const tagSYM *b)
{
    return a == b || (a->root == b->root && a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// The next instruction that uses the symbol; *out is the operand that names it.
__declspec(noinline) Tuple *Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    for (Tuple *use = t->next; use; use = use->next) {
        if (use->flags & 1) {
            Tuple *s = use->src;
            while (s && !(IsReg(s) && Overlaps(s->sym, sym)))
                s = s->next;
            if (s) {
                if (out)
                    *out = s;
                return use;
            }
        } else if (((1 << use->kind) & 0xffe) && IsReg(use) && Overlaps(use->sym, sym)) {
            if (out)
                *out = use;
            break;
        }
    }
    return 0;
}
// The body of tuple/finddstsym.cpp (0x10069360): the link sees that it does not write edx, and sym stays there over the
// call.
__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->root == sym->root &&
                (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// The memory operand of t that has leaf in its address; *list is the operand list it stands in.

__forceinline bool BottomUpInformation::IsNoThrow()
{
    SymInfo *owner = (SymInfo *)((char *)this - 0x50);
    if (CGnodes.value == 0 || State()->field_dcf8 != 0 || !IsReadDeterministic(owner->symbol))
        return false;
    return ipIsNoThrow;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Fields read as values of their own (docs/codegen.md, "Accessors").
static __forceinline unsigned short IntrinOf(Tuple *t)
{
    unsigned short n = t->intrinNum;
    __assume(t != 0);
    return n;
}
#define VALUE_OF(name, type, field) \
    static __forceinline unsigned name(type *p) \
    { \
        unsigned value = p->field; \
        __assume(p != 0); \
        return value; \
    }
static __forceinline unsigned IsVolatile(const Tuple *p)
{
    unsigned isVolatile = p->isVolatile;
    __assume(p != 0);
    return isVolatile;
}
VALUE_OF(SymbolKind, tagSYMBOL, kind)
VALUE_OF(HasSummary, tagSYMBOL, hasSummary)
VALUE_OF(IsNoThrowSymbol, tagSYMBOL, isNoThrow)
VALUE_OF(IsRestrict, tagSYMBOL, isRestrict)
VALUE_OF(StorageOf, tagSYMBOL, storage)
VALUE_OF(IsWpaNoRestrict, tagSYMBOL, isWpaNoRestrict)
// (The barrier keeps the load in front of the arguments that follow it.)
static __forceinline Tuple *LabelOf(tagSYMBOL *symbol)
{
    Tuple *label = symbol->label;
    _ReadWriteBarrier();
    return label;
}
static __forceinline unsigned char FlagsOf(tagSYM *sym)
{
    unsigned char flags = sym->flags;
    __assume(sym != 0);
    return flags;
}
static __forceinline tagSYM *RootOf(tagSYM *sym)
{
    _ReadWriteBarrier();
    return sym->root;
}
static __forceinline int SymKind(tagSYM *sym)
{
    _ReadWriteBarrier();
    return sym->kind;
}

// Tuple::GetCallFeSym
static __forceinline tagSYMBOL *CallFeSym(Tuple *callee)
{
    if (callee->kind == 4)
        return (tagSYMBOL *)callee->sym;
    int mask = (1 << callee->kind) & 0x1e;
    if (mask) {
        tagSYMBOL *symbol = callee->sym->root->symbol;
        if (symbol)
            return IsNoThrowSymbol(symbol) ? symbol : 0;
    }
    return 0;
}

static __forceinline int IsNoThrowCall(Tuple *t)
{
    tagSYMBOL *symbol = CallFeSym(t->src);
    if (!symbol)
        return 0;
    if (symbol->flags & 0x800)
        return 1;
    return SymbolKind(symbol) == 4 && HasSummary(symbol) && symbol->summary->info.IsNoThrow();
}

static __forceinline int IsUserRestrict(Tuple *leaf)
{
    tagSYM *root = leaf->sym->root;
    if (!root->root->symbol || !(root->flags_b & 0x20))
        return 0;
    tagSYMBOL *symbol = root->symbol;
    return symbol && symbol->kind == 1 && IsRestrict(symbol);
}

static __forceinline int CanBeRestrict(Tuple *leaf)
{
    if (!State()->isWpa || FWvmSafe.value)
        return 0;
    tagSYMBOL *symbol = leaf->sym->root->symbol;
    if (!symbol || !(leaf->sym->flags_b & 0x20) || (leaf->sym->flags & 4) || leaf->sym->root->next)
        return 0;
    if (SymbolKind(symbol) != 1 || StorageOf(symbol) == 2 || (symbol->flags & 0x2080))
        return 0;
    return Ltcg.value || leaf->sym->kind == 3 || leaf->sym->kind == 4 || leaf->sym->kind == 5 || leaf->sym->kind == 6;
}

static __forceinline SymEntry *FindEntry(ThreadState *state, tagSYMBOL *symbol)
{
    SymEntry *entry = state->symbolMap[symbol->number & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    __assume(state != 0);
    return entry;
}

static __forceinline unsigned IsNoRestrict(tagSYMBOL *symbol)
{
    unsigned noRestrict = IsWpaNoRestrict(symbol);
    ThreadState *state = &tls_0.state;
    if (state && tls_0.state.isWorker) {
        SymEntry *entry = FindEntry(state, symbol);
        unsigned extra;
        if (entry)
            extra = entry->isWpaNoRestrict;
        else
            extra = 0;
        noRestrict |= extra;
    }
    return noRestrict;
}

static __forceinline int IsKnownRestrict(tagSYMBOL *symbol)
{
    if (!symbol)
        return 0;
    for (GlobalNode *p = tls_0.state.restrictVars; p; p = p->next)
        if (symbol == p->sym->symbol)
            return 1;
    return 0;
}

static __forceinline unsigned BaseTypeOf(tagSYM *sym) { return RootOf(sym)->type & 0x1f000; }

static __forceinline int IsNewUnaliasedGlobal(tagSYM *sym)
{
    if (SymKind(sym) != 7 && SymKind(sym) != 8)
        return 0;
    if (BaseTypeOf(sym) == 0x6000 || BaseTypeOf(sym) == 0x7000)
        return 0;
    tagSYMBOL *symbol = sym->symbol;
    if (!symbol || (symbol->typeKind != 3 && symbol->typeKind != 4 && symbol->typeKind != 12))
        return 0;
    return !RootOf(sym)->next && !(FlagsOf(sym) & 6) && !(symbol->flags & 0x2000) &&
           !IsUsedUnaliasedGlobal(symbol);
}

static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->get_kind()) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void MarkAddrTaken(tagSYM *sym)
{
    if (sym->root->next)
        SymSetAddrTaken(sym);
    else
        sym->flags |= 2;
}

static __forceinline int IsObjectWrite(Tuple *t)
{
    return IntrinOf(t) == 0x7a6 || IntrinOf(t) == 0x7a7;
}

// 1 when the function is too big for the interference pass; else how many pragmas 0x598 with a number it has, and one.
// @ 0x1010be60 forced 0,1,2,3,4,7,8,9,10,11,22,77,42,43,14,15,16,17,18,19,20,21,12,13,53,54,55,56,57,5,6,62,63,64,65,66,67,68,69,70,71,72,78,81,92,93,94,102,103,82,83,98,99,100,110,111,112,113,133,134,135,142,144,145,87,104,117,118,119,120,169,170,136,44,45,46,84,88,89,90,91,121,122,123,124,157,158,159,160,161,171,137,138,139,140,141,146,147,148,149,86,23,34,35,36,50,38,39,37,40,41,24,25,26,27,28,29,30,31,32,49,47,48,105,106,107,108,101,51,52,73,74,75,150,151,85,33,61,166,167,172,79,125,126,127,164,58,59,60,129,130,95,156,76,168,114,128,116,115/152,96,97,109,80,143,153,154,155,162,163,131,132,165; lines docs/forced/1010be60.txt
unsigned ComputeAddressTaken(tagFUNC *func, Tuple *t)
{
    unsigned result = 1;
    int instructions = 0;
    int calls = 0;
    int globals = 0;
    int noThrow = 1;
    State()->usedGlobals = 0;
    State()->restrictVars = 0;
    State()->field_ebe4 = 0;
    if (State()->pragmaNumber) {
        Tuple *entry = Tuple::FindNext(func->graph->first->first, 0x17);
        Tuple *pragma = Tuple::MakePragma(0x598);
        Tuple::InsertAfter(entry, pragma);
        pragma->field_28 = State()->pragmaNumber;
        Tuple *exit = Tuple::FindPrev(func->graph->last->last, 0x18);
        pragma = Tuple::MakePragma(0x599);
        Tuple::InsertBefore(exit, pragma);
        pragma->field_28 = tls_0.state.pragmaNumber;
        State()->pragmaNumber = 0;
    }
    if (!func->hasEh) {
        tagBV *set = BvAllocPbv(ItfPool);
        set->pool = ItfPool;
        State()->field_ec10 = set;
    }

    Tuple *next;
    for (; t; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR)) {
            unsigned char kind = KindOf(t);
            if (kind == 0x16) {
                if (t->opcode == 0x598 && t->field_28)
                    ++result;
            } else if (kind == 0x17) {
                for (Tuple *p = t->parameters; p; p = p->next) {
                    if (p->type.BaseType() == 6 || p->type.BaseType() == 7) {
                        tagSYM *root = p->sym->root;
                        MarkAddrTaken(root);
                        root->flags |= 4;
                    }
                }
            }
            continue;
        }
        unsigned opcode = t->opcode;
        ++instructions;
        t->rangeBytes[0] = 0;
        t->rangeBytes[1] = 0;
        if (opcode >= 0x53d) switch ((unsigned)t->opcode) {
        case 0x53d:
            continue;
        case 0x545:
            ++calls;
            if (!IsNoThrowCall(t))
                noThrow = 0;
            break;
        case 0x553:
            if (MscCorObjectAccessIntrin(IntrinOf(t)))
                ItfManagedStoreObjectFieldOffset(t);
            break;
        case 0x555:
            ProcessAsmAliasing(t->inlineList);
            continue;
        case 0x56d: {
            EhScope *scope = (EhScope *)t->field_3c;
            tagSYMBOL *end = scope->state == 2 ? scope->otherEnd : scope->end;
            ProcessEhAliasing(t, LabelOf(end), 0, 0, func->hasEh, 1);
            continue;
        }
        case 0x579:
            ProcessEhAliasing(((Funclet *)t->field_3c)->handler->func->graph->first->first, 0, 0, 1, func->hasEh, 0);
            continue;
        case 0x57d:
            if (!func->hasEh) {
                EhOwner *owner = ((EhScope *)t->field_3c)->link->owner;
                if (owner)
                    ProcessEhAliasing(t, owner->end->label, 0, 0, 0, 0);
            }
            continue;
        }

        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (KindOf(dst) != 2)
                continue;
            if (WpaSymIsUserRestrict(dst->sym) ||
                (WpaSymCanBeRestrict(dst->sym) && !SSGetIsWpaNoRestrict(dst->sym->root->symbol))) {
                if (!IsKnownRestrictUserVar(dst->sym->symbol))
                    AddRestrictUserVar(dst->sym);
            }
        }

        for (Tuple *src = t->src; src; src = src->next) {
            if (KindOf(src) == 3) {
                tagSYM *sym = src->sym;
                Tuple *use;
                if (t->opcode == 0x52c && src == t->src && KindOf(src->next) == 7 && IsSymLeaf(t->dst) &&
                    t->dst->get_sym()->definition && src->next->field_28 >= 0 && !(sym->flags_a & 0x40)) {
                    // An address plus a constant whose only use is a memory operand: use the part of the symbol there.
                    Tuple *leaf;
                    use = Tuple::FindUse(t, &leaf);
                    if (leaf->isSingleUse) {
                        Tuple *list;
                        Tuple *memory = Tuple::FindMemRef(use, leaf, &list);
                        if (memory->kind == 6) {
                            long offset = src->next->field_28;
                            unsigned long size = memory->type.Size();
                            tagSYM *part = SymMakeEquiv(sym, memory->type, size, offset);
                            Tuple *operand = Tuple::MakeSym(SymExtractOpcode[sym->kind], memory->type, part);
                            operand->isVolatile = IsVolatile(memory);
                            Tuple::SetManagedInfoFromTuple(operand, memory);
                            if (list == use->src)
                                Tuple::ReplaceSrc(use, memory, operand);
                            else
                                Tuple::ReplaceDst(use, memory, operand);
                            Tuple::Remove(t, 0);
                            break;
                        }
                    }
                }
                if (t->opcode == 0x50d) {
                    if (IsSymLeaf(t->dst) && t->dst->get_sym()->definition &&
                        (sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6)) {
                        // (the operand it finds is not needed)
                        use = Tuple::FindUseSym(t, t->dst->sym, &use);
                        if (use->opcode == 0x553 && IsObjectWrite(use)) {
                            if (!Tuple::FindDstSym(use, sym))
                                Tuple::AppendDst(use, Tuple::MakeSym(0x4fc, *(TupleType *)&sym->type, sym));
                            break;
                        }
                    }
                }
                MarkAddrTaken(sym);
            } else if (KindOf(src) == 2 && (IsUserRestrict(src) ||
                                          (CanBeRestrict(src) && !IsNoRestrict(src->sym->root->symbol)))) {
                if (!IsKnownRestrict(src->sym->symbol))
                    AddRestrictUserVar(src->sym);
            } else if (KindOf(src) == 2 && IsNewUnaliasedGlobal(src->sym)) {
                AddUsedUnaliasedGlobal(src->sym);
                ++globals;
            }
        }
    }

    if (FoundTooManyUsedUnaliasedGlobals(func, calls, globals))
        tls_0.state.usedGlobals = 0;
    if ((func->symbol->flags & 0x400) && func->isNaked)
        FlagNakedAsmParams(func);
    if (noThrow)
        tls_0.state.current->summary->info.set_ipIsNoThrow(true);
    if (instructions > 10000) {
        tls_0.state.tooBig = 1;
        return 1;
    }
    return result;
}
