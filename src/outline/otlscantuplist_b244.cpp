// build: ltcg /EHs-c-
// Looks through the instructions of an outlined function for what its symbol and its attributes have to say.
struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagBESYMTAB;

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
// One node of the debug-scope list.
struct DebugScope {
    int level;
    tagSYMLIST *symbols;                // +4
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    unsigned type;                      // +0x10: bits 12..16 are the base type
    int field_14;
    Tuple *prev;
    int field_1c;
    unsigned short line, field_22;
    int field_24;
    tagSYMLIST *symbols;                // +0x28: what a block-begin tuple declares
    union { DebugScope *scope; tagSYMBOL *symbol; };    // +0x2c
    Tuple *src;
    Tuple *dst;                         // +0x34
    int field_38;
    union { Tuple *list; Tuple **lists; };              // +0x3c
    char field_40[8];
    unsigned short intrinNum;           // +0x48
    char field_4a[6];
    unsigned char field_50;             // +0x50

    static Tuple *FindPrevLabelOrInstrBB(Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void ReplaceBranchTarget(Tuple *branch, Tuple *label, int);
};

struct FlowBlock { char field_0[0x1c]; Tuple *first; Tuple *last; };
struct FlowGraph { FlowBlock *head; FlowBlock *tail; };

struct tagFUNC {
    tagSYMBOL *symbol;                  // +0
    int field_4;
    FlowGraph *graph;                   // +8
    char field_c[0xc];
    tagSYMTAB *symbols;                 // +0x18
    char field_1c[0xc];
    DebugScope *scopes;                 // +0x28
    char field_2c[0xb8];
    unsigned flags;                     // +0xe4
    unsigned moreFlags;                 // +0xe8
};

struct OutlineOptions { char field_0[0x1c]; int unsupported; };
// What is kept of an outlined function until it is compiled.
struct OutlinedProc {
    tagFUNC *func;
    tagBESYMTAB *symbolTable;           // +4
    OutlineOptions *options;            // +8
    char field_c[0x35];
    unsigned char field_41;             // +0x41
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                     // +0x20
    int field_24;
    unsigned long hash;                 // +0x28
    char field_2c[8];
    unsigned char field_34;             // +0x34
    char field_35[0xb];
    unsigned char field_40;             // +0x40
    char field_41[0x1b];
    unsigned attributes;                // +0x5c
    char field_60[0x52];
    OutlinedProc *outlined;             // +0xb2
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0x39];
    unsigned char field_39;             // +0x39: used outside the outlined range
    unsigned char field_3a;             // +0x3a
};

struct tagMOD { char field_0[0x388]; unsigned char field_388; char field_389[0xf]; unsigned char field_398; };
// The part of the thread's state that starts at 8.
struct ThreadState { char field_8[0x848]; tagMOD *module; };
// The state of the thread, defined here so that this file's own link puts it at 0 as in the original.
__declspec(thread) char tls_0[0x2000];

void SymFree(tagSYM *);
void OtlCopyUnsharedSymbol(tagSYM *, tagFUNC *, tagFUNC *, tagBESYMTAB *);
tagSYMLIST *SsrRemoveFromSymList(tagSYMBOL *, tagSYMLIST **);
void symmove(tagSYMBOL *, tagSYMTAB *, tagSYMTAB *);
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
tagSYMBOL *newlabel();
int WvmGetUnsupportedIntrinsicFromMSIL(Tuple *);
int OtlScanTuplist(tagFUNC *, tagFUNC *, Tuple *, unsigned long);

static __forceinline tagMOD *Module()
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    return state->module;
}

static __forceinline Tuple **ListsOf(Tuple *t)
{
    __assume(t != 0);
    return t->lists;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The back end's symbol for a front-end one: its own body (p2symtab-accessors/attributes.cpp, 0x1005fc70). The caller
// below relies on ecx, which it leaves alone.
struct SymbolMapEntry { SymbolMapEntry *next; tagSYMBOL *symbol; tagSYM *beSymbol; };
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *symbol)
{
    SymbolMapEntry **map = (SymbolMapEntry **)(tls_0 + 0x858);
    __assume(map != 0);
    SymbolMapEntry *entry = map[symbol->hash & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry ? entry->beSymbol : 0;
}

static __forceinline unsigned long HashOf(tagSYMBOL *p)
{
    __assume(p != 0);
    return p->hash;
}

static __forceinline Tuple * PrevOf(Tuple *p)
{
    __assume(p != 0);
    return p->prev;
}

// Moves a symbol's entry from the outermost debug scope of one function to that of the other.
static __forceinline void MoveToScope(tagSYMBOL *symbol, tagFUNC *from, tagFUNC *to)
{
    if (from->scopes) {
        tagSYMLIST *entry = SsrRemoveFromSymList(symbol, &from->scopes->symbols);
        if (entry) {
            entry->next = to->scopes->symbols;
            to->scopes->symbols = entry;
        }
    }
}

static __forceinline int Bit40(tagSYMBOL *symbol)
{
    int bit = symbol->field_40 & 1;
    if (!bit)
        return 0;
    return bit;
}

// @ 0x101df620 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,16,17,18,19,20,21,22,23,24,25,26,27,28,29,31,32,33,34,35,36,37,38,39,40,41,30,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76
int OtlScanTuplist(tagFUNC *func, tagFUNC *from, Tuple *t, unsigned long mask, int depth)
{
    bool nested = depth > 0;
    tagSYMBOL *sym = func->symbol;
    unsigned flags = sym->flags;
    unsigned attributes = sym->attributes;
    int found = 0;
    for (; t; t = t->next) {
        switch (t->opcode) {
        case 0x555:
            found |= OtlScanTuplist(func, 0, t->list, mask, depth + 1);
            break;
        case 0x58d:
            found |= OtlScanTuplist(func, from, t->list, mask, depth + 1);
            break;
        case 0x556:
            found |= OtlScanTuplist(func, from, ListsOf(t)[9], mask);
            break;
        case 0x553:
            switch (t->intrinNum) {
            case 0x6c2:
            case 0x6c3:
                func->moreFlags |= 0x100;
                found = 1;
                break;
            case 0xdb:
            case 0x11e:
            case 0x14c:
                flags |= 0x100;
                func->flags |= 0x800;
                found = 1;
                break;
            case 0xd8:
                func->flags |= 0x1000;
                found = 1;
                break;
            }
            if (Module()->field_398 & 2) {
                int unsupported = WvmGetUnsupportedIntrinsicFromMSIL(t);
                if (unsupported)
                    sym->outlined->options->unsupported |= unsupported;
            }
            break;
        case 0x550:
            if (!(t->field_50 & 1)) {
                func->flags |= 0x8000;
                found = 1;
            }
            break;
        case 0x54e:
            if (from) {
                Tuple *label = Tuple::FindPrevLabelOrInstrBB(func->graph->tail->last);
                if (!label || KindOf(label) != 0x1a) {
                    label = Tuple::MakeLabel(newlabel());
                    Tuple::InsertBefore(PrevOf(func->graph->tail->last), label);
                }
                Tuple::ReplaceBranchTarget(t, label, 0);
            }
            break;
        case 0x579:
            OtlScanTuplist(func, from, *ListsOf(t), mask, depth + 1);
            attributes |= 0x400;
            func->flags |= 0x1000000;
            if (mask & 0x100) {
                attributes |= 0x100;
                func->flags |= 0x200000;
            }
            found = 1;
            break;
        case 0x56d:
            flags |= 0x1000;
            func->flags |= 0x4000000;
            found = 1;
            break;
        case 0x598:
            if (from) {
                for (tagSYMLIST *l = t->symbols; l; l = l->next) {
                    tagSYMBOL *s = l->symbol;
                    if (SSGetBESym(s)) {
                        tagSYM *be = SSGetBESym(s);
                        if (!be->field_39 && !be->field_3a) {
                            OtlCopyUnsharedSymbol(be, from, func, func->symbol->outlined->symbolTable);
                            SymFree(be);
                        }
                    }
                    if (s->field_34 != 0xb && Bit40(s))
                        MoveToScope(s, from, func);
                    symmove(s, from->symbols, func->symbols);
                }
                if (t->scope)
                    for (tagSYMLIST *m = t->scope->symbols; m; m = m->next)
                        if (symtablook(from->symbols, HashOf(m->symbol)))
                            symmove(m->symbol, from->symbols, func->symbols);
            }
            break;
        case 0x590:
            if (from) {
                symmove(t->symbol, from->symbols, func->symbols);
                MoveToScope(t->symbol, from, func);
            }
            break;
        case 0x583:
            func->moreFlags |= 0x20000;
            found = 1;
            break;
        case 0x57d:
            attributes |= 0x200;
            func->flags |= 0x800000;
            if (mask & 0x8000) {
                attributes |= 0x8000;
                func->moreFlags |= 2;
            }
            found = 1;
            break;
        }
        if (t->flags & 1) {
            if (!nested && (t->type & 0x1f000) == 0x5000 && t->opcode != 0x512) {
                sym->outlined->field_41 = 1;
                found = 1;
            }
            if ((Module()->field_388 & 4) && t->dst && (t->dst->flags & 0x80)) {
                func->moreFlags |= 0x10000;
                found = 1;
            }
        }
    }
    if (found && from) {
        sym->flags = flags;
        sym->attributes = attributes;
    }
    return found;
}
