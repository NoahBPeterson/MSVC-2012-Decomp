// GSOptAnalyzeFunc (gs.obj): finds the buffers and pointer parameters of a function whose uses are not known to stay in
// bounds, and what is written through each pointer parameter.

class TupleType {
public:
    unsigned bits;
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
    char field_28[8];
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
    unsigned char : 1;                      // 0x3f
    unsigned char storage : 3;              //       1: automatic, 3: parameter
    unsigned char : 4;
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
};
// One pointer parameter: at most `scale` times the argument `countArg`, and `offset` bytes, are written through it.
struct tagPARAMPTRGSINFO {
    unsigned short index : 5;               // 0x00; 0 is the returned pointer, 0x1f none
    unsigned short countArg : 5;            //       0 for none
    unsigned short scale : 6;
    unsigned short offset;                  // 0x02
};
struct tagBV;
struct ThreadState {
    char field_0[0xdcb0];
    unsigned sourceLine;                    // 0xdcb0
    char field_dcb4[8];
    unsigned line;                          // 0xdcbc
};
extern __declspec(thread) ThreadState tls_0;

int GSBufferCandidate(tagFUNC *func, tagSYMBOL *local);
int GSOptCheckUseIsSafe(Tuple *t, Tuple *use, tagSYM **pbase, unsigned __int64 *poffset, unsigned __int64 *pscale,
                        int *pflag);
int GSCallArgIsVulnerable(Tuple *call, unsigned index);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvSetBit(tagBV *bv, unsigned long bit);

static __forceinline bool IsAuto(tagSYMBOL *sym) { return sym->kind == 1 && sym->storage == 1; }
static __forceinline bool IsParameter(tagSYMBOL *sym) { return sym->kind == 1 && sym->storage == 3; }
// The mask in a local, returned by value, keeps the `and` of the original (docs/codegen.md).
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10099dc0 open 86% inline: whole body from the original; repeated reads of the symbol fields are shared here
bool GSOptAnalyzeFunc(tagFUNC *func, int, tagPARAMPTRGSINFO *const infos, tagBV *unsafe)
{
    bool vulnerable = false;
    Tuple *first = func->blocks[0]->first;
    Tuple *entry = Tuple::FindNext(first, 0x17);
    for (Tuple *t = first; t; t = t->next) {
        if (!t->isInstr)
            continue;
        tls_0.line = t->line;
        if (t->line)
            tls_0.sourceLine = t->line + func->firstLine;

        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (leaf->kind != 2)
                continue;
            tagSYM *sym = leaf->sym;
            if (!sym || !sym->base->symbol)
                continue;
            tagSYM *base = sym->base;
            tagSYMBOL *variable = base->symbol;
            if ((IsAuto(variable) || IsParameter(variable)) && GSBufferCandidate(func, variable)) {
                int size = sym->type.bits & 0xfff;
                int offset = sym->offset - sym->base->offset;
                if (offset < 0 || offset + size > variable->size)
                    SbvSetBit(unsafe, base->number);
            } else if (IsParameter(variable)) {
                SbvSetBit(unsafe, base->number);
            }
        }

        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            tagSYM *target;
            unsigned __int64 offset, scale;
            int flag;
            if (leaf->kind == 3) {
                if (leaf->opcode != 0x4fc && leaf->opcode != 0x500)
                    continue;
                tagSYM *sym = leaf->sym;
                tagSYM *base = sym->base;
                tagSYMBOL *variable = base->symbol;
                if (SbvTestBit(unsafe, base->number))
                    continue;
                if (IsParameter(variable)) {
                    SbvSetBit(unsafe, base->number);
                } else if (GSBufferCandidate(func, sym->base->symbol)) {
                    target = 0;
                    offset = 0;
                    scale = 1;
                    if (!GSOptCheckUseIsSafe(t, leaf, &target, &offset, &scale, &flag) || target
                        || (unsigned __int64)variable->size < offset * scale)
                        SbvSetBit(unsafe, base->number);
                }
            } else if (leaf->kind == 2) {
                tagSYM *base = leaf->sym->base;
                if (!base->symbol)
                    continue;
                tagSYMBOL *variable = base->symbol;
                if (!IsParameter(variable) || !base->field_b_5 || func->returnSymbol == variable)
                    continue;
                if (SbvTestBit(unsafe, base->number))
                    continue;
                target = 0;
                offset = 0;
                scale = 1;
                flag = 0;
                int safe = GSOptCheckUseIsSafe(t, leaf, &target, &offset, &scale, &flag);
                int number = Tuple::GetParameterNumberFromSym(entry, base);
                if (safe && target) {
                    if (SbvTestBit(unsafe, target->number) || target->base != target || !target->symbol
                        || !IsParameter(target->symbol))
                        safe = 0;
                }
                if (safe && flag) {
                    int countArg = 0;
                    if (target)
                        countArg = Tuple::GetParameterNumberFromSym(entry, target->base);
                    if (SbvTestBit(unsafe, 0)) {
                        safe = 0;
                    } else if (infos[0].index) {
                        if (infos[0].index != number || infos[0].countArg != countArg || infos[0].scale != scale
                            || infos[0].offset != offset) {
                            infos[0].index = 0x1f;
                            SbvSetBit(unsafe, 0);
                            safe = 0;
                        }
                    }
                    if (safe) {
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
                    if (offset != (unsigned short)offset) {
                        safe = 0;
                    } else {
                        if (infos[number].offset < offset)
                            infos[number].offset = (unsigned short)offset;
                        if (infos[number].scale < scale) {
                            infos[number].scale = (unsigned short)scale;
                            if (infos[number].scale != scale)
                                safe = 0;
                        }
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
                if (GSCallArgIsVulnerable(call, index))
                    vulnerable = true;
            }
        }
    }
    return vulnerable;
}
