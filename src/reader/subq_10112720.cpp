// build: ltcg /O1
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
    unsigned char condition;                            // 0x0f, 0x20 of a branch: unordered
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    int operandFlags;                                   // 0x1c, 1: unordered, 0x100: volatile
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
struct ValidateNoWorkerWrite {};
template<class T, class V> struct AccessControlled { T value; };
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
extern const unsigned short g_1002a820[];               // the name of this source file

__declspec(noreturn) void assert(const unsigned short *file, int line);
Tuple *RdrCmpToSub(tagTUPSTACK **, Tuple *);
int RdrQOpArmShouldBeNull(tagTUPSTACK *);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
unsigned char RdrUnsafeQuestionArm(Tuple *, int);
unsigned char RdrGetCondCode(tagTUPSTACK **);
void RdrAppendPostList(tagTUPSTACK *);
void RdrInsertPrelist(tagTUPSTACK *);
void RdrMoveCmpToBranch(Tuple *, tagTUPSTACK *);
TupleType type_aryth(TupleType, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
int MscIsQuestionable(TupleType, Tuple *, Tuple *, Tuple *, unsigned char, int, bool);
int MscQuestionToIntrinsic(Tuple *, int, Tuple **);
Tuple *RdrTupStackPop(tagTUPSTACK **);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
Tuple *RdrUnextract(tagTUPSTACK *, unsigned char *, unsigned char *);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrHoistTupStack(tagTUPSTACK *);
int ooTypeIsVoid(tagOOHASH *, unsigned);
int iltype(TupleType);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
tagSYMBOL *funcnewlabel(tagFUNC *);
tagCORSIG *IMetaGetTypeSigFromToken(tagMOD *, unsigned, int, CorElementType);

static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
// The mask is kept as a value, as in the original.
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool IsTemporary(Tuple *t) { return IsLeaf(t) && t->sym->kind == 3; }
static __forceinline bool IsDefined(Tuple *t) { return IsLeaf(t) && t->sym->definition; }
static __forceinline unsigned BaseOf(TupleType type) { return type.bits >> 12 & 0x1f; }
static __forceinline unsigned SizeOf(TupleType type) { return type.bits & 0xfff; }
static __forceinline bool IsBlock(TupleType type) { return BaseOf(type) == TY_STRUCT || BaseOf(type) == TY_UNION; }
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
static __forceinline void AssignResult(tagTUPSTACK **stack, Tuple *result, Tuple *value)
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

// @ 0x10112720 open 88% regalloc: the whole body; ours keeps the constant 1 in edi over the first half, where the original writes it out, and has one stack slot more. The block order of the profile differs too. Forcing registers and priorities did not settle it. Tried in the source without gain: special volatile (86%), the masks of IsLeaf from a kind in a local, BaseOf and SizeOf with __assume, the unsafe test through an int, one pop for the three branches
void RdrQuestionOp(tagTUPSTACK **stack, Tuple *t, tagNODE *node, int always)
{
    Tuple *elseLabel = 0;
    unsigned char cc = 0;
    int special = 0;                                    // first: an arm is unsafe; then: the result is an address
    unsigned char offset1 = 0, offset2 = 0;
    unsigned char align1 = 0, align2 = 0, found1 = 0, found2 = 0;
    Tuple *condition;
    TupleType type;
    Tuple *result;

    if (((*stack)->next->next->flags & 1) && ((*stack)->next->next->flags & 2))
        SwapTop2(stack);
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
            assert(g_1002a820, 0x22a0);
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
    } else if (value2->type.bits == value1->type.bits) {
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
                    MscIsQuestionable(type, condition->sym->definition, value2, value1, cc, 0, condition->operandFlags & 1)))) {
        // One instruction, after the code of the operands.
        Tuple *where = (*stack)->tail;
        Tuple *list = RdrTupStackPop(stack);
        if (!list) {
            where = (*stack)->tail;
            list = RdrTupStackPop(stack);
        } else if ((*stack)->head == (*stack)->tail) {
            list = RdrTupStackPop(stack);
        } else {
            Tuple::InsertListAfter((*stack)->tail, list, 0);
            list = RdrTupStackPop(stack);
        }
        if (list)
            Tuple::InsertListAfter((*stack)->tail, list, 0);
        else
            where = (*stack)->tail;
        Tuple *question = Tuple::MakeTmpQuestion(0x53d, type, condition, value2, value1, TupCCInverse[cc],
                                                 Tuple::InsertListAfter, where);
        question->unordered = condition->operandFlags & 1;
        MscQuestionToIntrinsic(question, 1, &question);
        (*stack)->tail = question;
    } else {
        // A large block goes by its address, but for one that is in a temporary.
        special = 0;
        if (IsBlock(type) && !IsSmallBlock(type) && !(value2 && IsTemporary(value2)) && !(value1 && IsTemporary(value1)) &&
            !State()->managed)
            special = 1;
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
                    assert(g_1002a820, 0x2322);
                RdrTupStackPush(stack, value1);
                RdrUnextract(*stack, &found1, &offset1);
                value1 = RdrTupStackPop(stack);
                align1 = found1;
            }
        } else if (IsSmallBlock(type) || IsBlock(type)) {
            result = Tuple::MakeUserVar(newnametab(State()->function->symtab, TY_STRUCT, SizeOf(type), 1, MP_HEAP, 4, 0, 0));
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
        if (head->next)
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
                assert(g_1002a820, 0x236c);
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
            Tuple *branch = (*stack)->tail;
            branch->condition ^= ((condition->operandFlags & 1) << 5 ^ branch->condition) & 0x20;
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
                unsigned char second = value2 ? align2 : align1;
                unsigned char first = value1 ? align1 : second;
                RdrExtract(*stack, type, 0, isVolatile ? 0x800 : 0, second < first ? second : first);
            }
        } else {
            Append(*stack, Tuple::MakeIntConst(g_103ea4bc, 0));
        }
    }
    if (sub) {
        // The subtraction goes before the comparison it was made from.
        tagTUPSTACK *entry = *stack;
        if (!condition || !IsDefined(condition))
            assert(g_1002a820, 0x23d6);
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
            assert(g_1002a820, 0x23e5);
        sub->next = definition;
        sub->prev = definition->prev;
        definition->prev = sub;
        entry->head->next = sub;
    }
}
