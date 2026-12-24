// PtInlGenCall (ptinl.obj): ends the inlined part of a partially inlined function with the call of the remainder: the
// arguments that are still needed are added to the call, then comes a branch to the exit.
struct tagBV;
struct tagARC;
struct tagSYM;
struct s_realt;
class Tuple;
class TupleType {
public:
    unsigned bits;                                      // bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseTypeBits() const { return bits & 0x1f000; }
};
class BottomUpInformation {
public:
    int field_0;
    bool get_ipPtlInlineeNoReturn();
};
struct FunctionInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;                       // 0x50
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long offset;                               // 0x28, the place among the parameters
    char field_2c[0x58 - 0x2c];
    FunctionInfo *info;                                 // 0x58
};
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char field_9;                              // 0x09, 2: the address is taken
    unsigned char field_a;
    unsigned char field_b_0 : 5;
    unsigned char field_b_5 : 1;                        // 0x0b, 0x20
    unsigned char field_b_6 : 2;
    tagSYM *base;                                       // 0x0c, of a part of a variable
    int field_10;
    int field_14;
    Tuple *definition;                                  // 0x18
    int field_1c;
    unsigned long key;                                  // 0x20
    int field_24;
    int offset;                                         // 0x28
};
struct tagPROBEINFO {
    char field_0[0x18];
    __int64 id;                                         // 0x18
    char field_20[0x20];
    __int64 callId;                                     // 0x40
    unsigned char field_48;
    unsigned char field_49;                             // 0x49, 0x20
    unsigned char field_4a;                             // 0x4a, 0x10
};
class Tuple {
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    char field_d[3];
    TupleType type;                                     // 0x10
    int field_14[4];
    tagSYM *sym;                                        // 0x24
    tagPROBEINFO *probe;                                // 0x28
    Tuple *parameters;                                  // 0x2c, of the entry
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38[2];
    unsigned char convention;                           // 0x40
    char field_41[7];
    unsigned char callFlags;                            // 0x48

    __forceinline int IsKind(int kinds) const
    {
        int mask = 1 << kind & kinds;
        if (!mask)                                      // keeps the `and`, which would become a `test` of the byte
            return 0;
        return mask;
    }
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, Insert, Tuple *);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *dst, Tuple *value, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *FindNext(Tuple *, unsigned char);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static void AppendSdsuDst(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
struct tagBLOCK {
    int field_0[3];
    tagARC *successors;                                 // 0x0c
    int field_10[3];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
};
struct tagFG {
    tagBLOCK *entry;                                    // 0x00
    tagBLOCK *exit;                                     // 0x04
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    tagSYMBOL *returnSlot;                              // 0x04, the hidden parameter for the result
    tagFG *graph;                                       // 0x08
};
struct tagSBVNEXTPOS {
    int field_0[3];
};
enum _pogo_probe_type { POGO_PROBE_12 = 12 };

struct ThreadState {
    char field_0[0xdca0];
    TupleType pointerType;                              // 0xdca0
    char field_dca4[0x1073c - 0xdca4];
    int pogoMode;                                       // 0x1073c, 2: instrumented
};
extern __declspec(thread) ThreadState tls_0;

extern const unsigned long SymAddressOpcode[];
extern const unsigned long SymExtractOpcode[];
extern TupleType g_103ea4a0;
struct s_realt {
    int field_0[4];
};
extern s_realt Flzero;

tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
tagPROBEINFO *PogoSetCallIntrInfo(Tuple *, unsigned);
tagBV *SbvCreateFrom(tagBV *);
void SbvFree(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned char SbvTestAndClrBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SSGetBESym(tagSYMBOL *);
bool SSGetEEAlwaysPartialInline(tagSYMBOL *);
tagSYM *SymKeyToSym(unsigned long);
void SymSetAddrTaken(tagSYM *);
int PtInlArgNeededAtEntry(tagBLOCK *, tagSYM *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

static __forceinline Tuple *CopyToTemporary(Tuple *value, Tuple *call)
{
    return Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertBefore, call);
}

// An argument the remainder never looks at: any value does.
static __forceinline Tuple *MakeZero(TupleType type)
{
    if (type.BaseTypeBits() == 0x5000)
        return Tuple::MakeFloatConst(type, &Flzero);
    return Tuple::MakeIntConst(type, 0);
}
static __forceinline Tuple *MakeZeroArgument(TupleType type, Tuple *call)
{
    return Tuple::MakeTmpUnary(0x50d, type, MakeZero(type), Tuple::InsertBefore, call);
}

// By the parameter, then by the place inside it.
// The original reads the symbol again for each test; the __assume after the read keeps c2 from merging the reads.
static __forceinline tagSYM *SymOf(Tuple *t) { tagSYM *sym = t->sym; __assume(t != 0); return sym; }

// By the parameter, then by the place inside it.
static __forceinline bool ComesBefore(tagSYM *a, tagSYM *base, unsigned long parameter, Tuple *t)
{
    if (parameter < t->sym->base->symbol->offset)
        return true;
    if (base != SymOf(t)->base)
        return false;
    tagSYM *b = SymOf(t);
    return a->offset - base->offset < b->offset - b->base->offset;
}

// @ 0x10180100 open 94% regalloc: every statement agrees. With a profile that never takes the rare branches (counts entry=1000 L2#1=1/0 L10#1=1/0 L41#1=1/0 L45#1=1/0 L67#1=1/0 L76#2=0/1 ... bi@125.0, bi@269.0 and bi@281.0=0:0:0 fill, speed off, frame align pad) and conv of MakeReturn dead=2, the hot part and the cold one have the original's blocks and nearly all its registers; reg func#1 edi and block#2 ebx give the end. Left: the insertion loop (after ecx, next edx, whole moved from edx to edi, where c2 loads it again), the homes of list and after, and the order of the two halves of the probe's id
void PtInlGenCall(tagFUNC *func, tagBLOCK *block, Tuple *original, tagBV *arguments, tagBV *addressed,
                  unsigned long entries, unsigned long entry, int probeId)
{
    if (tls_0.pogoMode == 2 && probeId != -1) {
        Tuple *probe = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(POGO_PROBE_12, 0));
        probe->probe->id = probeId;
        Tuple::InsertBefore(block->last, probe);
    }
    unsigned char convention = original->convention;
    Tuple *call = Tuple::MakeCall(original->opcode, original->type, 0, original->src, convention,
                                  Tuple::InsertBefore, block->last);
    if (tls_0.pogoMode != 0) {
        tagPROBEINFO *info = PogoSetCallIntrInfo(call, 0);
        info->field_49 |= 0x20;
        info->field_4a |= 0x10;
        info->callId = probeId;
    }
    call->callFlags |= 1;
    Tuple *result = original->dst;
    if (result) {
        if (result->IsKind(6) && result->sym->definition)
            Tuple::AppendSdsuDst(call, Tuple::MakeTmpReg(result->type));
        else
            Tuple::AppendDst(call, Tuple::MakeTmpVar(result->type));
        Tuple::MakeReturn(0x528, call->dst->type, 0, call->dst, Tuple::InsertAfter, call);
    }

    tagBV *left = SbvCreateFrom(arguments);
    if (func->returnSlot) {
        tagSYM *sym = SSGetBESym(func->returnSlot);
        if (SbvTestBit(arguments, sym->key)) {
            Tuple *copy = CopyToTemporary(Tuple::MakeUserVar(func->returnSlot), call);
            copy->dst->sym->field_b_5 = 1;
            Tuple::AppendSrc(call, copy->dst);
            SbvClrBit(left, sym->key);
        }
    }
    for (Tuple *parameter = Tuple::FindNext(func->graph->entry->first, 0x17)->parameters; parameter;
         parameter = parameter->next) {
        tagSYM *sym = parameter->sym;
        if (SbvTestAndClrBit(left, sym->key)) {
            Tuple *copy;
            if (SbvTestBit(addressed, sym->key)) {
                copy = Tuple::MakeTmpUnary(0x50d, tls_0.pointerType, Tuple::MakeDataAddr(SymAddressOpcode[sym->kind], sym),
                                           Tuple::InsertBefore, call);
                copy->dst->sym->field_b_5 = 1;
            } else if (entries > 1 && !PtInlArgNeededAtEntry(block, sym)) {
                copy = MakeZeroArgument(parameter->type, call);
            } else {
                copy = CopyToTemporary(parameter, call);
                copy->dst->sym->field_b_5 = parameter->sym->field_b_5;
            }
            Tuple::AppendSrc(call, copy->dst);
        }
    }
    if (SSGetEEAlwaysPartialInline(func->symbol) && entries > 1) {
        Tuple *copy = CopyToTemporary(Tuple::MakeIntConst(g_103ea4a0, entry), call);
        Tuple::AppendSrc(call, copy->dst);
    }

    // What is left are locals: they go behind the parameters, sorted.
    Tuple *list = 0;
    tagSBVNEXTPOS position;
    for (unsigned long key = SbvNextEx(left, &position); key != ~0ul; key = SbvNextEx(0, &position)) {
        tagSYM *variable = SymKeyToSym(key);
        Tuple *value;
        if (SbvTestBit(addressed, variable->key)) {
            value = Tuple::MakeDataAddr(SymAddressOpcode[variable->kind], variable);
            if (variable->base->field_10)
                SymSetAddrTaken(variable);
            else
                variable->field_9 |= 2;
        } else {
            value = Tuple::MakeSym(SymExtractOpcode[variable->kind], variable->type, variable);
        }
        tagSYM *whole = variable->base;
        unsigned long parameterOffset = whole->symbol->offset;
        if (!list || ComesBefore(variable, whole, parameterOffset, list)) {
            value->next = list;
            list = value;
        } else {
            Tuple *after = list;
            for (;;) {
                Tuple *next = after->next;
                if (!next || ComesBefore(variable, whole, parameterOffset, next))
                    break;
                after = next;
            }
            value->next = after->next;
            after->next = value;
        }
    }
    while (list) {
        Tuple *item = list;
        list = item->next;
        item->next = 0;
        Tuple *moved;
        if (SbvTestBit(addressed, item->sym->key) || PtInlArgNeededAtEntry(block, item->sym)) {
            moved = CopyToTemporary(item, call);
            if (item->kind == 2 && item->sym->field_b_5 || item->IsKind(0x18))
                moved->dst->sym->field_b_5 = 1;
        } else {
            moved = MakeZeroArgument(item->type, call);
        }
        Tuple::AppendSrc(call, moved->dst);
    }

    SbvFree(left);
    unsigned long opcode = func->symbol->info->bottomUp.get_ipPtlInlineeNoReturn() ? 0x54e : 0x547;
    Tuple::MakeBranch(opcode, 0, Tuple::FindOrMakeAnAdjacentLabel(func->graph->exit->first), 0, 0, Tuple::InsertBefore,
                      block->last);
    FgChangeSink(block->successors, func->graph->exit, func);
}
