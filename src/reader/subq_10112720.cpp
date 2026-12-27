// build: ltcg /O1 /Zc:wchar_t-
// RdrQuestionOp (reader.obj): reads the conditional operator a ? b : c, whose three operands are the top entries of the
// stack: as one QUESTION instruction where that is safe and cheap, else as two branches that assign a result.
#pragma pack(push, 1)
struct tagCORSIG;
struct tagMOD;
struct tagOOHASH;
struct tagSYMTAB;
struct tagSYMBOL {
    int field_0[2];
    tagMOD *module;                                     // 0x08
    char field_c[0x20 - 0xc];
    int attributes;                                     // 0x20
    char field_24[0x4d - 0x24];
    unsigned typeToken;                                 // 0x4d
    int field_51;
    tagCORSIG *signature;                               // 0x55
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x328];
    tagOOHASH *types;                                   // 0x328
};
struct tagOONODE {
    char field_0[0x1c];
    tagOONODE *nextInBucket;                            // 0x1c
    unsigned token;                                     // 0x20
    char field_24[0x30 - 0x24];
    unsigned char kind;                                 // 0x30
    char field_31[3];
    unsigned char flags_34;
};
struct tagOOHASH {
    tagOONODE *buckets[1000];
};
struct tagFUNC {
    int field_0[6];
    tagSYMTAB *symtab;                                  // 0x18
};
enum tagMEMPOOL { MP_HEAP = 0 };
enum CorElementType { ELEMENT_TYPE_END = 0 };
enum TyBaseType { TY_STRUCT = 6, TY_UNION = 7 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};
class Tuple;
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08, 3: a temporary
    unsigned char field_9[3];
    int field_c[3];
    Tuple *definition;                                  // 0x18
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c, 1 and 2: a leaf with a symbol, 6: a memory operand
    unsigned char flags;
    unsigned char allocationFlags;                      // 0x0e
    union {
        unsigned char condition;                        // 0x0f
        struct { unsigned char field_f_0 : 5, isUnorderedBranch : 1, field_f_6 : 2; };
    };
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    union {
        int operandFlags;                               // 0x1c
        struct {
            unsigned isUnordered : 1, field_1c_1 : 7, isVolatile : 1, field_1c_9 : 5, field_1c_14 : 4, field_1c_18 : 14;
        };
    };
    unsigned short line;                                // 0x20
    unsigned short field_22;
    tagSYM *sym;                                        // 0x24
    int field_28[2];
    Tuple *base;                                        // 0x30
    Tuple *index;                                       // 0x34
    int field_38;
    unsigned char field_3c;
    unsigned char unordered;                            // 0x3d

    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpQuestion(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, unsigned char, Insert, Tuple *);
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04, a block; the tuples come after it
    Tuple *tail;                                        // 0x08
    unsigned short flags;                               // 0x0c, 1: a condition that is branches already
    unsigned short field_e;
    Tuple *list;                                        // 0x10, the label those branches go to
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};
struct tagNODE {
    int op;                                             // 0x00
    int field_4[9];
    tagSYMBOL *symbol;                                  // 0x28
};
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
struct ReaderState {                                    // names count from the start of the thread's block
    char field_8[0x850 - 8];
    tagMOD *module;                                     // 0x850
    char field_854[0xdcd0 - 0x854];
    tagFUNC *function;                                  // 0xdcd0
    char field_dcd4[0xdcf4 - 0xdcd4];
    int wvm;                                            // 0xdcf4
    char field_dcf8[0x108c4 - 0xdcf8];
    unsigned size;                                      // 0x108c4, of the value on top of the stack
    char field_108c8[0x123f4 - 0x108c8];
    int managed;                                        // 0x123f4
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103ea4b0;                            // the type of an address
extern TupleType g_103ea4b8;                            // no value
extern TupleType g_103ea4bc;                            // the type of an int constant
extern TupleType g_103ea4cc;                            // no type
extern AccessControlled<int, ValidateNoWorkerWrite> QuestionHasCorsig;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const unsigned char TupCCInverse[];

__declspec(noreturn) void assert(const unsigned short *file, int line);
Tuple *RdrCmpToSub(tagTUPSTACK **, Tuple *);
int RdrQOpArmShouldBeNull(tagTUPSTACK *);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
unsigned char RdrUnsafeQuestionArm(Tuple *, int);
// noalias on this and two more below: they get addresses of locals and do not keep them, which the original's link saw
// from their bodies. It lets the locals share stack slots.
__declspec(noalias) unsigned char RdrGetCondCode(tagTUPSTACK **);
void RdrAppendPostList(tagTUPSTACK *);
void RdrInsertPrelist(tagTUPSTACK *);
void RdrMoveCmpToBranch(Tuple *, tagTUPSTACK *);
TupleType type_aryth(TupleType, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
int MscIsQuestionable(TupleType, Tuple *, Tuple *, Tuple *, unsigned char, int, bool);
__declspec(noalias) int MscQuestionToIntrinsic(Tuple *, int, Tuple **);
Tuple *RdrTupStackPop(tagTUPSTACK **);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
__declspec(noalias) Tuple *RdrUnextract(tagTUPSTACK *, unsigned char *, unsigned char *);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrHoistTupStack(tagTUPSTACK *);
int iltype(TupleType);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
tagSYMBOL *funcnewlabel(tagFUNC *);
tagCORSIG *IMetaGetTypeSigFromToken(tagMOD *, unsigned, int, CorElementType);

// The real bodies of six small callees, kept as calls: the original was linked as a whole program and knew which registers
// they leave alone, that they keep no address and that ooTypeIsVoid writes no memory. The last matters for value1, whose
// address RdrAddCvts gets: a call that may write memory makes c2 load it again. The bodies of ooTypeIsVoid, ooFindType and
// ooHashToken are those of src/oograph (typeisvoid.cpp, findtype.cpp, hash.cpp).
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b) { return a.bits == b.bits; }
__declspec(noinline) Tuple *Tuple::GetListTail(Tuple *t)
{
    Tuple *tail = 0;
    for (; t; t = t->next)
        tail = t;
    return tail;
}
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
__declspec(noinline) unsigned ooHashToken(unsigned token) { return token % 1000; }
__declspec(noinline) tagOONODE *ooFindType(tagOOHASH *hash, unsigned token)
{
    for (tagOONODE *n = hash->buckets[ooHashToken(token)]; n; n = n->nextInBucket)
        if (n->token == token)
            return n;
    return 0;
}
__declspec(noinline) int ooTypeIsVoid(tagOOHASH *hash, unsigned token)
{
    if ((token & 0xff000000) == 0x1b000000)
        return 0;
    tagOONODE *node = ooFindType(hash, token);
    if ((node->flags_34 & 4) && node->kind == 1)
        return 1;
    return 0;
}
bool SameType(const TupleType &a, const TupleType &b) { return TupleType::EquivType(a, b); }
// Another caller, so that the link does not take the last argument for a constant 0.
void InsertRangeAfter(Tuple *where, Tuple *first, Tuple *last) { Tuple::InsertListAfter(where, first, last); }

static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
// The mask is kept as a value, as in the original.
static __forceinline int IsLeaf(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool Same(TupleType a, const TupleType &b) { return a.bits == b.bits; }
static __forceinline bool IsTemporary(Tuple *t) { return IsLeaf(t) && t->sym->kind == 3; }
static __forceinline bool IsDefined(Tuple *t) { return IsLeaf(t) && t->sym->definition; }
static __forceinline unsigned BaseOf(const TupleType &type) { return type.bits >> 12 & 0x1f; }
static __forceinline unsigned SizeOf(TupleType type) { return type.bits & 0xfff; }
static __forceinline bool IsBlock(const TupleType &type) { return BaseOf(type) == TY_STRUCT || BaseOf(type) == TY_UNION; }
// A block that fits a register.
static __forceinline bool IsSmallBlock(TupleType type)
{
    return IsBlock(type) && SizeOf(type) && (unsigned short)SizeOf(type) <= 8 && !(SizeOf(type) & SizeOf(type) - 1) &&
           !State()->managed;
}
static __forceinline void SwapTop2(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    *stack = top->next;
    top->next = (*stack)->next;
    (*stack)->next = top;
}
static __forceinline void Append(tagTUPSTACK *stack, Tuple *t)
{
    Tuple::InsertListAfter(stack->tail, t, 0);
    stack->tail = t;
}
static __forceinline Tuple *Destination(tagTUPSTACK *arm)
{
    return RdrQOpArmShouldBeNull(arm) ? 0 : RdrTopStackDst(arm, 0, g_103ea4cc);
}
static __forceinline bool IsUnsafe(tagTUPSTACK *arm, Tuple *value, int always)
{
    return arm->prelist || arm->postlist || RdrUnsafeQuestionArm(value, always) || RdrUnsafeQuestionArm(arm->tail, always);
}
// An arm whose value nobody takes, but that has definitions to keep.
static __forceinline bool NeedsUse(Tuple *t)
{
    return IsDefined(t) || (t->kind == 6 && (!t->base || IsDefined(t->base)) && (!t->index || IsDefined(t->index)));
}
static __forceinline void AssignResult(tagTUPSTACK **stack, Tuple *result, Tuple *&value)
{
    if (!value)
        return;
    if (result) {
        if (IsBlock(result->type))
            (*stack)->tail = Tuple::MakeMbUnary(0x525, result->type, result, value,
                                                Tuple::MakeIntConst(g_103ea4bc, State()->size), Tuple::InsertListAfter,
                                                (*stack)->tail);
        else
            (*stack)->tail = Tuple::MakeUnary(0x510, result->type, result, value, Tuple::InsertListAfter, (*stack)->tail);
    } else if (NeedsUse(value)) {
        Tuple *use = Tuple::MakeExcept(0x577, g_103ea4b8);
        Tuple::AppendSrc(use, value);
        Append(*stack, use);
    }
}
static __forceinline void AttachLists(tagTUPSTACK **stack)
{
    if ((*stack)->prelist)
        RdrInsertPrelist(*stack);
    if ((*stack)->postlist)
        RdrAppendPostList(*stack);
}

// @ 0x10112720 forced 0,3,5,6,7,8,9,11,13,14,15,16,17,19,23,27,30,32,33,34,35,38,39,58,59,60,77,78,79,80,85,97,98,104,105,106,107,109,111,112,113,114,115,116,117,129,130,132,134,135,136,137,139,145,146,147,148,149,150,151,165,167,169,171,172,174,175,184,185,201,40,41,42,44,45,46,48,49,53,54,56,57,18,10,47,1,2,20,21,170,131,166,37,108,119,121,153,155,183,36,63,64,67,68,69,70,72,73,75,76,86,87,88,89,91,92,93,96,140,141,142,144,176,177,178,180,181,182,168,55,24,25,26,133,50,51,81,82,83,84,52,43,65,66,99,100,101,102,103,110,118,152,4,12,31,71,138,143,164,179/200,22,28,29,61,62,74,90,94,95,120,122,123,124,125,126,127,128,154,156,157,158,159,160,161,162,163,173,186,187,188,189,190,191,196,197,198,192,193,194,195,199; reg _oldTop$1 edx; cse L59#1 off; cse L94#8 off; cse L114#6 off; cse L191#5 off; corder _found2$1 < _found1$1 < _first$1; reg _second$1 cl; reg _top$1#4 edx; reg _signature$1 ecx; cse L56#1 off; cse L57#2 off; conv ?MakeTmpQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@11EP6IX11@Z1@Z dead=0; copyprop L7#1 off; copyprop L7#2 off; copyprop L7#3 off; reg k0#1 ecx; order 0 15 < 16 < 14; reg k0#2 ecx; reg t2765 eax; reg t2759 ecx; reg t2753 eax; reg t2701 eax; reg t2679 ecx; hold 85 8 < 6
void RdrQuestionOp(tagTUPSTACK **stack, Tuple *t, tagNODE *node, int always)
{
    Tuple *elseLabel = 0;
    unsigned char cc = 0;
    int special = 0;                                    // first: an arm is unsafe; then: the result is an address
    unsigned char offset2 = 0, offset1 = 0;
    unsigned char align1 = 0;                           // the other three are copies of it, as in the original
    unsigned char align2 = align1, found2 = align1, found1 = align1;
    Tuple *condition;
    TupleType type;
    Tuple *result;

    tagTUPSTACK *oldTop = *stack;
    tagTUPSTACK *newTop = oldTop->next;
    if ((newTop->next->flags & 1) && (newTop->next->flags & 2)) {
        *stack = newTop;
        oldTop->next = (*stack)->next;
        (*stack)->next = oldTop;
    }
    Tuple *sub = RdrCmpToSub(stack, t);
    tagTUPSTACK *arm = *stack;
    Tuple *value1 = Destination(arm);
    if (IsUnsafe(arm, value1, always))
        special = 1;
    arm = arm->next;
    Tuple *value2 = Destination(arm);
    if (IsUnsafe(arm, value2, always))
        special = 1;
    tagTUPSTACK *test = arm->next;
    if (test->flags & 1) {
        elseLabel = test->list;
        test->list = 0;
        condition = 0;
        if (test->postlist)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x22a0);
    } else {
        cc = RdrGetCondCode(&test);
        arm->next = test;
        condition = RdrTopStackDst(test, 1, g_103ea4cc);
        if (test->postlist) {
            special = 1;
            RdrAppendPostList(test);
            if (!State()->wvm || FWvmSafe.value)
                RdrMoveCmpToBranch(condition->sym->definition, test);
        }
    }
    // The type of the result.
    if (!value2) {
        if (value1)
            type = value1->type;
        else
            type = g_103ea4b8;
    } else if (!value1) {
        type = value2->type;
    } else if (value2->type.bits == g_103ea4b8.bits || value1->type.bits == g_103ea4b8.bits) {
        type = g_103ea4b8;
    } else if (Same(value2->type, value1->type)) {
        type = value2->type;
    } else {
        type = type_aryth(value2->type, value1->type);
        RdrAddCvts(&value1, type, &(*stack)->tail);
        SwapTop2(stack);
        RdrAddCvts(&value2, type, &(*stack)->tail);
        SwapTop2(stack);
    }
    if (!special && condition && !TupleType::EquivType(type, g_103ea4b8) && (!State()->managed || always) &&
        (always || (!PogoMasterFlag.value &&
                    MscIsQuestionable(type, condition->sym->definition, value2, value1, cc, 0,
                                      (condition->operandFlags & 1i64) != 0)))) { // 64 bits wide: a byte is read and pushed, as in the original
        // One instruction, after the code of the operands.
        Tuple *where = (*stack)->tail;
        Tuple *list = RdrTupStackPop(stack);
        if (!list) {
            where = (*stack)->tail;
            list = RdrTupStackPop(stack);
        } else if ((*stack)->head == (*stack)->tail) {
            RdrTupStackPop(stack);
        } else {
            Tuple::InsertListAfter((*stack)->tail, list, 0);
            list = RdrTupStackPop(stack);
        }
        tagTUPSTACK *top = *stack;
        if (list)
            Tuple::InsertListAfter(top->tail, list, 0);
        else
            where = top->tail;
        Tuple *question = Tuple::MakeTmpQuestion(0x53d, type, condition, value2, value1, TupCCInverse[cc],
                                                 Tuple::InsertListAfter, where);
        question->unordered = condition->operandFlags & 1;
        MscQuestionToIntrinsic(question, 1, &question);
        (*stack)->tail = question;
    } else {
        // A large block goes by its address, but for one that is in a temporary.
        special = IsBlock(type) && !IsSmallBlock(type) && !(value2 && IsTemporary(value2)) &&
                  !(value1 && IsTemporary(value1)) && !State()->managed;
        int isVolatile;
        if (QuestionHasCorsig.value && tls_0.state.managed && node && node->symbol &&
            !ooTypeIsVoid(tls_0.state.module->types, node->symbol->typeToken)) {
            result = Tuple::MakeUserVar(newnametab(tls_0.state.function->symtab, iltype(type), SizeOf(type), 1, MP_HEAP, 4, 0, 0));
            tagSYMBOL *symbol = result->sym->symbol;
            tagCORSIG *signature = IMetaGetTypeSigFromToken(symbol->module, node->symbol->typeToken, 0, ELEMENT_TYPE_END);
            symbol->attributes |= 0x2000000;
            symbol->signature = signature;
        } else if (special) {
            result = Tuple::MakeTmpVar(g_103ea4b0);
            isVolatile = (value2 && (value2->operandFlags & 0x100)) || (value1 && (value1->operandFlags & 0x100));
            if (value1) {
                if (IsTemporary(value1))
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x2322);
                RdrTupStackPush(stack, value1);
                RdrUnextract(*stack, &found1, &offset1);
                value1 = RdrTupStackPop(stack);
                align1 = found1;
            }
        } else if (IsSmallBlock(type) || IsBlock(type)) {
            unsigned size = SizeOf(type);               // before the function is read: the order decides a register
            result = Tuple::MakeUserVar(newnametab(State()->function->symtab, TY_STRUCT, size, 1, MP_HEAP, 4, 0, 0));
        } else if (TupleType::EquivType(type, g_103ea4b8)) {
            result = 0;
        } else {
            result = Tuple::MakeTmpVar(type);
        }
        // The first arm: ... goto end, else:
        AssignResult(stack, result, value1);
        AttachLists(stack);
        if (!elseLabel)
            elseLabel = Tuple::MakeLabel(funcnewlabel(State()->function));
        tagTUPSTACK *top = *stack;
        Tuple *head = top->head;
        Tuple *labelTail = Tuple::GetListTail(elseLabel);
        if ((*stack)->head->next)
            Tuple::InsertListAfter(labelTail, head->next, 0);
        else
            top->tail = labelTail;
        (*stack)->head->next = elseLabel;
        Tuple *endLabel = Tuple::MakeLabel(funcnewlabel(tls_0.state.function));
        Append(*stack, endLabel);
        Tuple *end = (*stack)->tail;
        Tuple *list1 = RdrTupStackPop(stack);
        // The second arm.
        if (special && value2) {
            if (IsTemporary(value2))
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x236c);
            RdrTupStackPush(stack, value2);
            RdrUnextract(*stack, &found2, &offset2);
            value2 = RdrTupStackPop(stack);
            align2 = found2;
        }
        AssignResult(stack, result, value2);
        AttachLists(stack);
        (*stack)->tail = Tuple::MakeBranch(0x547, 0, endLabel, 0, 0, Tuple::InsertListAfter, (*stack)->tail);
        Tuple::InsertListAfter((*stack)->tail, list1, 0);
        (*stack)->tail = end;
        Tuple *arms = RdrTupStackPop(stack);
        // The condition.
        if ((*stack)->flags & 1) {
            (*stack)->flags &= ~3;
        } else {
            condition->operandFlags &= 0xfffc3fff;
            (*stack)->tail = Tuple::MakeBranch(0x546, cc, elseLabel, condition, condition->sym->definition,
                                               Tuple::InsertListAfter, (*stack)->tail);
            unsigned char unordered = condition->isUnordered;
            (*stack)->tail->isUnorderedBranch = unordered;
            condition->operandFlags &= ~1;
        }
        Tuple::InsertListAfter((*stack)->tail, arms, 0);
        (*stack)->tail = end;
        RdrHoistTupStack(*stack);
        // The value of the whole.
        if ((value2 || value1) && result) {
            Tuple *copy = Tuple::Copy(result, MP_HEAP);
            (*stack)->tail = copy;
            (*stack)->head->next = copy;
            copy->prev = (*stack)->head;
            if (special) {
                unsigned char second = align1;
                if (value2)
                    second = align2;
                unsigned char first = value1 ? align1 : second;
                unsigned char align = second < first ? second : first;
                RdrExtract(*stack, type, 0, isVolatile ? 0x800 : 0, align);
            }
        } else {
            Append(*stack, Tuple::MakeIntConst(g_103ea4bc, 0));
        }
    }
    if (sub) {
        // The subtraction goes before the comparison it was made from.
        tagTUPSTACK *entry = *stack;
        if (!condition || !IsDefined(condition))
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x23d6);
        Tuple *definition = condition->sym->definition;
        for (; entry; entry = entry->next) {
            if (entry->prelist && entry->prelist->head->next == definition) {
                entry = entry->prelist;
                break;
            }
            if (entry->head->next == definition)
                break;
        }
        if (!entry)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x23e5);
        sub->next = definition;
        sub->prev = definition->prev;
        definition->prev = sub;
        entry->head->next = sub;
    }
}
