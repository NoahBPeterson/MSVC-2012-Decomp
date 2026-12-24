// A separate copy of the part of a function that partial inlining keeps: the blocks marked as the inlinee's, and for
// each way out of them a call of the whole function.
struct tagSYM;
struct tagSYMBOL;
struct tagBV;

class TupleType {
public:
    unsigned bits;
    // Forced inline: a build with a profile would keep them as calls.
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

enum { KIND_18 = 0x18, KIND_LABEL = 0x1a };
enum { TUPLE_IS_INSTR = 1 };
enum { OP_CALL = 0x545, OP_BRANCH = 0x547, OP_RETURN = 0x528, OP_ARGUMENT = 0x50d };

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;
    int field_14;
    Tuple *prev;
    char field_1c[0x14];
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *copy;                // 0x3c: what the copy has in this label's place

    static Tuple *MakeBlock();
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void ClearRenameTmpSyms(Tuple *t);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, Insert insert, Tuple *where);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee, unsigned char convention,
                           Insert insert, Tuple *where);
    static Tuple *MakeTmpCall(unsigned long opcode, TupleType type, Tuple *callee, unsigned char convention,
                              Insert insert, Tuple *where);
    static Tuple *MakeReturn(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *target, Tuple *a, Tuple *b,
                             Insert insert, Tuple *where);
    static Tuple *CopyOneUnique(Tuple *t, Tuple *where);
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char storage;
};

struct tagBLOCK;
struct Arc {
    int field_0;
    Arc *next;
    tagBLOCK *block;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    Arc *preds;
    char field_c[0xc];
    unsigned inInlinee : 1;     // 0x18
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[0xac];
    __int64 count;              // 0xd0
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct BottomUpInfo {
    int field_0[4];
    __int64 callCount;          // 0x10: how often the inlinee calls the rest
};
#pragma pack(push, 1)
struct Summary {
    char field_0[0x9a];
    BottomUpInfo *info;
};
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned returnBits;        // 0x3b: the kind of the return value in the low five
    char field_3f[5];
    unsigned long typeIndex;    // 0x44
    char field_48[0x10];
    Summary *summary;           // 0x58
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
};
enum { RETURNS_NOTHING = 7 };

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

extern const unsigned long SymExtractOpcode[];
extern const unsigned long SymAddressOpcode[];
extern TupleType g_103ea498;    // 0x3008
extern TupleType g_103ea49c;    // 0x8000

tagSYMBOL *newlabel();
unsigned TypeOfFrontEndType(unsigned kind, unsigned long index);
// Stand-in for the one in misc.obj: with a body here the compiler sees that the callee does not keep the address it
// gets, and holds the type in a register over later calls, as the original does.
__declspec(noinline) TupleType MscFunctionReturnType(tagSYMBOL *sym)
{
    TupleType type;
    type.bits = TypeOfFrontEndType(sym->returnBits & 0x1f, sym->typeIndex);
    return type;
}
bool PtInlHasStructParam(tagSYMBOL *sym, TupleType type);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void PtInlRetargetInlineeTransfer(Tuple *transfer);
Tuple *PtInlCopyInlineeLabel(Tuple *label);
void FgFreeExistingGraph(tagFUNC *func);
void FgBuildFlowGraphMinimal(tagFUNC *func, bool);

// The assertion keeps the masked value a dword: the original compares eax, not al.
static __forceinline unsigned ReturnKind(tagSYMBOL *symbol)
{
    unsigned kind = symbol->returnBits & 0x1f;
    __assume(symbol != 0);
    return kind;
}

// @ 0x1004b210 forced 0,1,8,10,9,2,3,11,12,13,4,33,35,37,49,39,40,41,48,43,44,45,19,46,20,21,5,6,7,22,23,24,25,15,16,17,18,30,27,32,29,31,47,26,28,14,34,38,42/36; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?CopyOneUnique@Tuple@@SIPAV1@PAV1@0@Z dead=1; conv ?MakeTmpCall@Tuple@@SIPAV1@KVTupleType@@PAV1@EP6IX11@Z1@Z dead=0; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; frame align pad; counts entry=1000 bi@1.0=0:0:0 bi@29.0=0:0:0 bi@41.0=0:0:0 bi@49.0=0:0:0 bi@85.0=0:0:0 fill; speed off; reg _func$1 ebx; reg t703 eax; reg _label$1 ecx
void PtInlMakeInlineeCopy(tagFUNC *func, Tuple **origFirst, Tuple **origLast, tagBV *params, tagBV *byAddress)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *label = block->first->next;
        if (label->kind == KIND_LABEL)
            label->copy = 0;
    }

    tagSYMBOL *symbol = func->symbol;
    Tuple *first = Tuple::MakeBlock();
    Tuple *last = Tuple::MakeBlock();
    first->next = last;
    last->prev = first;
    Tuple *end = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(last, end);
    func->graph->last->inInlinee = 1;

    for (Tuple *t = func->graph->first->first; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            Tuple::ClearRenameTmpSyms(t);

    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (block->inInlinee) {
            for (Tuple *t = block->first->next; t != block->last->prev->next; t = t->next) {
                Tuple *copy;
                if (t->kind == KIND_LABEL) {
                    copy = PtInlCopyInlineeLabel(t);
                } else {
                    copy = Tuple::CopyOneUnique(t, 0);
                    if ((1 << t->kind) & 0xa0000)
                        PtInlRetargetInlineeTransfer(copy);
                }
                if (copy->kind == KIND_18)
                    Tuple::InsertAfter(end, copy);
                else
                    Tuple::InsertBefore(end, copy);
            }
            continue;
        }

        for (Arc *arc = block->preds; arc; arc = arc->next) {
            if (!arc->block->inInlinee)
                continue;

            // The inlinee leaves here: call the whole function instead.
            Tuple *label = block->first->next;
            if (label->kind == KIND_LABEL)
                Tuple::InsertBefore(end, PtInlCopyInlineeLabel(label));

            TupleType type = MscFunctionReturnType(symbol);
            if (PtInlHasStructParam(symbol, type))
                type = g_103ea498;

            Tuple *call;
            if (ReturnKind(symbol) == RETURNS_NOTHING)
                call = Tuple::MakeCall(OP_CALL, g_103ea49c, 0, Tuple::MakeUserAddr(func->symbol), 0,
                                       Tuple::InsertBefore, end);
            else
                call = Tuple::MakeTmpCall(OP_CALL, type, Tuple::MakeUserAddr(func->symbol), 0,
                                          Tuple::InsertBefore, end);

            tagSBVNEXTPOS pos;
            for (unsigned long key = SbvNextEx(params, &pos); key != -1; key = SbvNextEx(0, &pos)) {
                tagSYM *sym = SymKeyToSym(key);
                Tuple *arg;
                if (SbvTestBit(byAddress, key))
                    arg = Tuple::MakeDataAddr(SymAddressOpcode[sym->storage], sym);
                else
                    arg = Tuple::MakeSym(SymExtractOpcode[sym->storage], sym->type, sym);
                Tuple::MakeTmpUnary(OP_ARGUMENT, arg->type, arg, Tuple::InsertBefore, call);
                Tuple::AppendSrc(call, call->prev->dst);
            }

            Tuple *tail = call;
            if (ReturnKind(symbol) != RETURNS_NOTHING)
                tail = Tuple::MakeReturn(OP_RETURN, type, 0, call->dst, Tuple::InsertAfter, call);
            Tuple::MakeBranch(OP_BRANCH, 0, end, 0, 0, Tuple::InsertAfter, tail);
            symbol->summary->info->callCount += block->count;
            break;
        }
    }

    FgFreeExistingGraph(func);
    tagFLOWGRAPH *graph = func->graph;
    tagBLOCK *entry = graph->first;
    *origFirst = entry->first->next;
    *origLast = graph->last->last->prev;
    entry->first = first;
    func->graph->last->last = last;
    FgBuildFlowGraphMinimal(func, false);
}
