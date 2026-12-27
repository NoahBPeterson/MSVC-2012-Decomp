#include "context.h"
struct tagSYMBOL;
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[8];
    class Tuple *definition;
    char field_1c[0x10];
    tagSYM *renamed;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[0xf];
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; };
    union { tagSYM *reg; tagSYMBOL **symbols; unsigned address; };
    union { tagSYM *indirectSym; tagSYMBOL *label; };
    Tuple *src, *dst;
    int displacement;
    unsigned char field_3c;

    static int IsSttniCmp(Tuple *);
    static unsigned char IsOpcodeSignSensitive(unsigned long);
    static unsigned char IsStatementRoot(Tuple *);
    static tagSYMBOL *GetFeSym(Tuple *);
    static void ClearRenameTmpSyms(Tuple *);
    static int CmpMemRefFields(Tuple *, Tuple *);
};

// @ 0x101aac10 forced 0,1,2,5,6/3,4
int Tuple::IsSttniCmp(Tuple *t)
{
    switch (t->opcode) {
    case 0x272: case 0x273: case 0x274: case 0x275:
    case 0x368: case 0x369: case 0x36e: case 0x36f:
        return 1;
    default:
        return 0;
    }
}

// @ 0x1017c420 forced 0,1,6,2,7,8/3,4,5
unsigned char Tuple::IsOpcodeSignSensitive(unsigned long op)
{
    switch (op) {
    case 0x514:
    case 0x534: case 0x535: case 0x536: case 0x537:
    case 0x53d:
    case 0x541: case 0x542: case 0x543: case 0x544:
        return 1;
    default:
        return 0;
    }
}

// @ 0x101840e0 forced 0,1,7,8,11,9,12,13/2,3,4,5,6,10; reg t183 esi; reg t180 edx; reg t181 ecx; speed off
unsigned char Tuple::IsStatementRoot(Tuple *t)
{
    switch (t->kind) {
    case 0xc: case 0xd: case 0xe: case 0x10: case 0x12:
        if (t->dst && ((1u << t->dst->kind) & 6) && t->dst->sym->definition)
            return 0;
        return 1;
    case 0xf: case 0x11: case 0x13:
        return 1;
    default:
        return 0;
    }
}

// @ 0x10071450 forced 0,2,8,9,12,13,1,14,15,16,17,10,11/3,4,6,7,5
tagSYMBOL *Tuple::GetFeSym(Tuple *t)
{
    int kind = t->kind;
    // Keep the recursive tail jumps to GetFeSym instead of a short loop backedge.
    if (kind == 0xe) {
        tagSYMBOL *symbol = GetFeSym(t->src);
        __assume(t != 0);
        return symbol;
    }
    if (kind > 0xe) {
        if (kind == 0x11) {
            tagSYMBOL *symbol = GetFeSym(t->src);
            __assume(t != 0);
            return symbol;
        }
        if (kind == 0x17)
            return *t->symbols;
        if (kind == 0x1a)
            return t->label;
        return 0;
    }
    if (kind <= 0)
        return 0;
    if (kind <= 3)
        return t->sym->root->symbol;
    if (kind == 4)
        return t->symbol;
    if ((unsigned)(kind - 5) <= 1 && t->indirectSym)
        return t->indirectSym->root->symbol;
    return 0;
}

// @ 0x1004b5f0 forced 0,1,2,3,4,5,6,7,8,9,11,12,10
void Tuple::ClearRenameTmpSyms(Tuple *t)
{
    Tuple *operand = t->dst;
    int pass = 0;
    for (;;) {
        if (!operand) {
            if (pass++)
                break;
            operand = t->src;
            if (!operand)
                break;
        }
        if (((1u << operand->kind) & 6) && operand->sym->definition) {
            operand->sym->root->renamed = 0;
            if (operand->kind == 1 && operand->reg->kind == 3 &&
                operand->reg->definition && operand->reg != operand->sym)
                operand->reg->root->renamed = 0;
        }
        operand = operand->next;
    }
}

int SymCmpSym(tagSYM *, tagSYM *);

// @ 0x1017c0b0 forced 0,2,3,4,6,7,9,8,10,11,5~,1; reg _x$1 edi; reg _y$1 ebx; reg _x$2 eax; reg _y$2 ecx; reg t223 cl; reg t222 bl; speed off
int Tuple::CmpMemRefFields(Tuple *a, Tuple *b)
{
    if (a->displacement != b->displacement)
        return a->displacement < b->displacement ? -1 : 1;
    unsigned x = (a->operandFlags >> 10) & 7, y = (b->operandFlags >> 10) & 7;
    if (x != y)
        return x < y ? -1 : 1;
    x = a->operandFlags & 15;
    y = b->operandFlags & 15;
    if (x != y)
        return x < y ? -1 : 1;
    if (tlsContext.tls_dd40 && a->field_3c != b->field_3c)
        return a->field_3c < b->field_3c ? -1 : 1;
    if (tlsContext.tls_dd3c && a->address != b->address)
        return a->address < b->address ? -1 : 1;
    return SymCmpSym(a->indirectSym, b->indirectSym);
}
