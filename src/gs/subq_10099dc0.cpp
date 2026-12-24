// GSOptAnalyzeFunc (gs.obj): finds the buffers and pointer parameters of a function whose uses are not known to stay in
// bounds, and what is written through each pointer parameter.
// build: ltcg /Ob1

class TupleType {
public:
    unsigned short size : 12;
    unsigned short : 4;
    unsigned short field_2;
};
struct tagSYM;
class Tuple {
public:
    void *field_0;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c; 2: a symbol, 3: an address
    unsigned char isInstr : 1;              // 0x0d
    unsigned char : 7;
    char field_e[2];
    TupleType type;                         // 0x10
    char field_14[0xc];
    unsigned short line;                    // 0x20
    unsigned short field_22;
    tagSYM *sym;                            // 0x24
    int field_28;
    Tuple *parameters;                      // 0x2c
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindUse(Tuple *instr, Tuple **leaf);
    static int GetParameterNumberFromSym(Tuple *entry, tagSYM *sym);
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x1c];
    int size;                               // 0x1c
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;                     // 0x34; 1: a variable
    char field_35[0xa];
    unsigned char storageBits;              // 0x3f; bits 1 to 3, 1: automatic, 3: parameter
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;                      // 0x04
    char field_8[3];
    unsigned char : 5;                      // 0x0b
    unsigned char field_b_5 : 1;
    unsigned char : 2;
    tagSYM *base;                           // 0x0c
    char field_10[8];
    Tuple *definition;                      // 0x18
    int field_1c;
    unsigned long number;                   // 0x20
    int field_24;
    int offset;                             // 0x28
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                           // 0x1c
};
struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *returnSymbol;                // 0x04
    tagBLOCK **blocks;                      // 0x08
    char field_c[0x3c];
    unsigned firstLine;                     // 0x48
    char field_4c[0x98];
    unsigned : 3;                           // 0xe4
    unsigned field_e4_3 : 1;
    unsigned : 28;
};
// One pointer parameter: at most `scale` times the argument `countArg`, and `offset` bytes, are written through it.
struct tagPARAMPTRGSINFO {
    unsigned short index : 5;               // 0x00; 0 is the returned pointer, 0x1f none
    unsigned short countArg : 5;            //       0 for none
    unsigned short scale : 6;
    unsigned short offset;                  // 0x02
};
struct tagBV {
    void *head;
};
struct ThreadState {
    char field_0[0xdcb0];
    unsigned sourceLine;                    // 0xdcb0
    char field_dcb4[8];
    unsigned line;                          // 0xdcbc
};
__declspec(thread) ThreadState tls_0;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// noalias: it does not keep the address of the results, so their stack slots are free again after the last read.
__declspec(noalias) int GSOptCheckUseIsSafe(Tuple *t, Tuple *use, tagSYM **pbase, unsigned __int64 *poffset, unsigned __int64 *pscale,
                        int *pflag);
int GSCallArgIsVulnerable(Tuple *call, unsigned index);
void SbvSetBit(tagBV *bv, unsigned long bit);

// The queries below have their matched bodies in bitvect, tuple and buffercandidate.cpp. They only read memory: the
// link knows it, so the code here keeps what it read in registers over these calls.
struct SparseWord {                         // a node of a sparse bit vector
    unsigned long firstBit;
    unsigned long bits[2];
    SparseWord *next;
};
extern const unsigned long BIT_masks[][2];

__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *n = (SparseWord *)bv->head;
    while (n && n->firstBit < (bit & ~63))
        n = n->next;
    if (!n || n->firstBit != (bit & ~63))
        return 0;
    return ((n->bits[0] & BIT_masks[bit & 63][0]) | (n->bits[1] & BIT_masks[bit & 63][1])) != 0;
}

__declspec(noinline) Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    for (t = t->next; t; t = t->next)
        if (t->kind == kind)
            return t;
    return 0;
}

__declspec(noinline) int GSBufferCandidate(tagFUNC *func, tagSYMBOL *local)
{
    if (func->symbol->flags & 0x10000000)
        return 0;
    if (!(local->flags & 0x4000000))
        return 0;
    if (func->field_e4_3)
        return 1;
    return local->size > 4;
}

__declspec(noinline) int Tuple::GetParameterNumberFromSym(Tuple *entry, tagSYM *sym)
{
    sym = sym->base;
    int number = 1;
    for (Tuple *param = entry->parameters; param; param = param->next, ++number)
        if (sym == param->sym->base)
            return number;
    return -1;
}

// By-value reads of a symbol; the __assume keeps them int-sized compares, as in the original.
static __forceinline int Kind(tagSYMBOL *sym)
{
    int kind = sym->kind;
    __assume(kind >= 0);
    return kind;
}
static __forceinline int Storage(tagSYMBOL *sym)
{
    int storage = (sym->storageBits >> 1) & 7;
    __assume(storage >= 0);
    return storage;
}
static __forceinline int IsVariable(int kind, tagSYMBOL *sym)
{
    return kind == 1 && (Storage(sym) == 1 || Storage(sym) == 3);
}
static __forceinline int IsParameter(int kind, tagSYMBOL *sym) { return kind == 1 && Storage(sym) == 3; }
static __forceinline tagSYM *Base(tagSYM *sym)
{
    tagSYM *base = sym->base;
    __assume(base != 0);
    return base;
}
// A second read of the same field; the barrier keeps the compiler from using the first one, as the original does.
static __forceinline tagSYMBOL *SymbolAgain(tagSYM *sym)
{
    _ReadWriteBarrier();
    return sym->base->symbol;
}
static __forceinline unsigned short Line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line != 0xffff);
    return line;
}
// The mask in a local, returned by value, keeps the `and` of the original (docs/codegen.md).
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10099dc0 forced 0,15,5,6,7,1,2,3,8,9,10,18,19,70,20,21,11,12,13,14,22,30,23,24,42,43,44,57,58,59,60,76,77,84,85,91,92,93,94,95,101,102,103,116,105,106,107,97,98,25,26,31,32,45,46,47,61,62,63,64,65,27,28,38,39,40,41,29,4,33,34,104,80,81,82,66,67,68,69~,86~,88,89,90,54,55,56,72,73,74,75,53,16,17,35,36,37,48,49,51,52,78,79,111,112,113,114,122,123,124,83,50,71,117,118,119,120,121,125,126,127,99,115,100,108,109,110,96,87; frame align pad; spill _returnedCountArg$1; reg __tls_index$1 ecx; reg __tls_array$1 edx; prio __tls_index$1 last; cse L58#5 off; speed off; counts entry=1000000 fill
bool GSOptAnalyzeFunc(tagFUNC *func, int, tagPARAMPTRGSINFO *const infos, tagBV *unsafe)
{
    bool unsafeCall = false;
    Tuple *first = func->blocks[0]->first;
    Tuple *entry = Tuple::FindNext(first, 0x17);
    for (Tuple *t = first; t; t = t->next) {
        if (!t->isInstr)
            continue;
        tls_0.line = t->line;
        _ReadWriteBarrier();
        if (Line(t))
            tls_0.sourceLine = Line(t) + func->firstLine;

        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            unsigned char kind = leaf->kind;
            __assume(kind != 0);
            if (kind != 2)
                continue;
            tagSYM *sym = leaf->sym;
            if (!sym)
                continue;
            tagSYM *base = Base(sym);
            tagSYMBOL *variable = base->symbol;
            if (!variable)
                continue;
            if (IsVariable(Kind(variable), variable) && GSBufferCandidate(func, variable)) {
                int offset = sym->offset - Base(sym)->offset;
                int size = sym->type.size;
                if (offset < 0 || offset + size > variable->size)
                    SbvSetBit(unsafe, sym->base->number);
            } else if (IsParameter(Kind(variable), variable)) {
                SbvSetBit(unsafe, base->number);
            }
        }

        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            tagSYM *target;
            unsigned __int64 offset, scale;
            int returned;
            if (leaf->kind == 3 && (leaf->opcode == 0x4fc || leaf->opcode == 0x500)) {
                tagSYM *sym = leaf->sym;
                tagSYM *base = Base(sym);
                tagSYMBOL *variable = base->symbol;
                if (SbvTestBit(unsafe, base->number))
                    continue;
                if (IsParameter(Kind(variable), variable)) {
                    SbvSetBit(unsafe, base->number);
                } else if (GSBufferCandidate(func, SymbolAgain(sym))) {
                    target = 0;
                    scale = 1;
                    offset = 0;
                    if (!GSOptCheckUseIsSafe(t, leaf, &target, &offset, &scale, &returned) || target
                        || (unsigned __int64)variable->size < scale * offset)
                        SbvSetBit(unsafe, base->number);
                }
            } else if (leaf->kind == 2) {
                if (!Base(leaf->sym)->symbol)
                    continue;
                tagSYM *base = Base(leaf->sym);
                tagSYMBOL *variable = base->symbol;
                if (!IsParameter(Kind(variable), variable) || !base->field_b_5 || func->returnSymbol == variable)
                    continue;
                if (SbvTestBit(unsafe, base->number))
                    continue;
                target = 0;
                scale = 1;
                offset = 0;
                returned = 0;
                int safe = GSOptCheckUseIsSafe(t, leaf, &target, &offset, &scale, &returned);
                int number = Tuple::GetParameterNumberFromSym(entry, base);
                if (safe && target) {
                    if (SbvTestBit(unsafe, target->number) || target->base != target || !target->symbol
                        || !IsParameter(Kind(target->symbol), target->symbol))
                        safe = 0;
                }
                if (safe && returned) {
                    int returnedCountArg;
                    if (target)
                        returnedCountArg = Tuple::GetParameterNumberFromSym(entry, target->base);
                    else
                        returnedCountArg = 0;
                    if (SbvTestBit(unsafe, 0)) {
                        safe = 0;
                    } else if (infos[0].index
                               && (infos[0].index != number || infos[0].countArg != returnedCountArg
                                   || infos[0].scale != scale || infos[0].offset != offset)) {
                        infos[0].index = 0x1f;
                        SbvSetBit(unsafe, 0);
                        safe = 0;
                    } else {
                        infos[0].index = number;
                        number = 0;
                    }
                }
                if (safe && target) {
                    int countArg = Tuple::GetParameterNumberFromSym(entry, target->base);
                    if (!infos[number].countArg)
                        infos[number].countArg = countArg;
                    else if (infos[number].countArg != countArg)
                        safe = 0;
                }
                if (safe) {
                    if (offset == (unsigned short)offset) {
                        if (infos[number].offset < offset)
                            infos[number].offset = (unsigned short)offset;
                        if (infos[number].scale < scale) {
                            infos[number].scale = (unsigned short)scale;
                            if (infos[number].scale != scale)
                                safe = 0;
                        }
                    } else {
                        safe = 0;
                    }
                }
                if (!safe)
                    SbvSetBit(unsafe, base->number);
            }
        }

        if (t->opcode == 0x524 && IsSymLeaf(t->dst) && t->dst->sym->definition) {
            Tuple *use;
            Tuple *call = Tuple::FindUse(t, &use);
            if (call->kind == 0xe) {
                int index = 0;
                for (Tuple *arg = t->src->next; arg && arg != use; arg = arg->next)
                    ++index;
                if (!GSCallArgIsVulnerable(call, index))
                    unsafeCall = true;
            }
        }
    }
    return unsafeCall;
}

// A second caller: with one only, the link would build the kind into FindNext.
Tuple *NextOfKind(Tuple *t, unsigned char kind)
{
    return Tuple::FindNext(t, kind);
}
