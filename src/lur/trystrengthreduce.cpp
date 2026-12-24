// Strength-reduces one variable of a loop: checks that everything the variable is computed from can be reduced, then
// builds the reduced instructions and hands back the new induction variable.
enum SR_Action { SR_None = 0 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM;
struct tagBLOCK;

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    unsigned link : 2;
    unsigned defNo : 30;
    Tuple *prev;                    // 0x18: for an operand, the instruction that defines it
    unsigned field_1c : 6;
    unsigned isAddress : 1;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18: the only definition, for a temporary
};
struct FLOWEDGE {
    char field_0[8];
    tagBLOCK *block;                // 0x08
};
struct tagBLOCK {
    char field_0[8];
    FLOWEDGE *preds;                // 0x08
};
struct tagLOOP {
    char field_0[0x10];
    tagBLOCK *top;                  // 0x10
};
struct ThreadState {
    char field_0[0xdcb4];
    int line;                       // 0xdcb4: given to new tuples
};
extern __declspec(thread) ThreadState tls_8;
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

int LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
int LurIsIvInstr(Tuple *t, SR_Action action);
int LurIsIvSrc(tagLOOP *loop, Tuple *instr, Tuple *src, Tuple **vars, int *count, SR_Action action);
Tuple *LurFindInIvHash(Tuple *def, tagBLOCK *block, int isAddress, SR_Action action);
Tuple *LurAddToIvHash(Tuple *def, TupleType type, int isAddress, SR_Action action);
Tuple *LurStrengthReductionNewInstr(Tuple *t, TupleType type, SR_Action action);
void LurStrengthReduceAppendSrc(Tuple *t, Tuple *leaf, TupleType type, Tuple **vars, int *count, tagBLOCK *block,
                                SR_Action action);
Tuple *LurStrengthReduceInitialValue(tagLOOP *loop, Tuple *iv, Tuple *leaf, tagBLOCK *block, TupleType type,
                                     SR_Action action);
void LurInsertTree(Tuple *t);

static __forceinline Tuple *Def(Tuple *t) { __assume(t != 0); return t->prev; }
static __forceinline void SetLine(unsigned short line)
{
    State()->line = line;
}
// Whether the leaf is a register or a symbol.
static __forceinline int IsRegOrSym(Tuple *leaf)
{
    int mask = 1 << leaf->kind & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1004a8c0 forced 0,1,2,3,4,5,6,9,7,8,10,11,13,14,16,17,18,19,20,21,22,23,24,25,26,27,30,31,32,33,34,12,35,15,28,29; frame align pad; conv ?LurIsIvSrc@@YIHPAUtagLOOP@@PAVTuple@@1PAPAV2@PAHW4SR_Action@@@Z dead=0; conv ?LurStrengthReduceInitialValue@@YIPAVTuple@@PAUtagLOOP@@PAV1@1PAUtagBLOCK@@VTupleType@@W4SR_Action@@@Z dead=0
Tuple *LurTryStrengthReduceVar(tagLOOP *loop, Tuple *t, TupleType type, SR_Action action)
{
    tagBLOCK *block = loop->top;
    if (block)
        block = block->preds->block;
    Tuple *found = LurFindInIvHash(t->dst, block, 1, action);
    if (found)
        return found;

    Tuple *vars[16];
    Tuple *created[16];
    int count = 1;
    vars[0] = t->dst;
    for (int i = 0; i < count; i++) {
        Tuple *def = vars[i]->prev;
        if (LurIsInstrInLoop(loop, def)) {
            if (!LurIsIvInstr(def, action))
                return 0;
            for (Tuple *src = def->src; src; src = src->next)
                if (!LurIsIvSrc(loop, def, src, vars, &count, action))
                    return 0;
        }
    }

    count = 1;
    vars[0] = t->dst;
    int numCreated = 0;
    for (int j = 0; j < count; j++) {
        Tuple *leaf = vars[j];
        Tuple *def = leaf->prev;
        Tuple *iv = LurFindInIvHash(leaf, block, 1, action);
        if (!iv)
            iv = LurAddToIvHash(leaf, type, 1, action);
        if (!Def(iv)) {
            Tuple *instr;
            SetLine(def->line);
            if (LurIsInstrInLoop(loop, def)) {
                instr = LurStrengthReductionNewInstr(def, type, action);
                if (!IsRegOrSym(leaf) || !leaf->sym->def) {
                    Tuple::InsertAfter(def, instr);
                    if (instr->opcode != 0x529)
                        created[numCreated++] = instr;
                }
                instr->field_2c = def->field_2c;
                for (Tuple *src = def->src; src; src = src->next)
                    LurStrengthReduceAppendSrc(instr, src, type, vars, &count, block, action);
                iv->isAddress = 0;
                Tuple::AppendDst(instr, iv);
                if (IsRegOrSym(leaf) && leaf->sym->def)
                    iv->sym->def = instr;
            } else
                instr = LurStrengthReduceInitialValue(loop, iv, leaf, block, type, action);
            iv->prev = instr;
        }
    }
    for (int k = 0; k < numCreated; k++)
        LurInsertTree(created[k]);
    return LurFindInIvHash(t->dst, block, 1, action);
}
