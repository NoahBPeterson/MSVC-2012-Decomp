// Functions of ssa_alias.obj and inline.obj reconstructed in this batch.
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK;

// The compiler's TLS block; members are named after their offsets in it.
struct TlsBlock {
    char pad_0[0xdccc];
    struct tagSYMBOL **segments;                    // 0xdccc: the segment list of the current function
    char pad_dcd0[0x1073c - 0xdcd0];
    int pgoInline;                                  // 0x1073c: whole-program inlining is on (1: PGO)
    char pad_10740[0x11488 - 0x10740];
    Tuple **renames;                                // 0x11488: SSA def number -> tuple
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;                               // __tls_index: the module's TLS slot
extern __declspec(thread) TlsBlock tls_0;

// The original declares this as a class template instance, which changes its public name.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const unsigned long RegAttrib[];

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    int attributes;                                 // 0x20
    char field_24[0x17];
    unsigned returnType;                            // 0x3b
    char field_3f[5];
    unsigned long returnSize;                       // 0x44
    char field_48[0x1a];
    short formalCount;                              // 0x62: parameters before the struct one
    char field_64[0x46];
    tagSYMBOL *field_aa;                             // 0xaa
    int field_ae;                                   // 0xae: 0x400: inlined always; 0x80: inlined anyway
};
#pragma pack(pop)

struct InlOperand {
    char pad_0[0x18];
    Tuple *definition;                              // 0x18: the only definition of the symbol
};

TupleType __fastcall p2type(unsigned kind, unsigned long size, unsigned short, unsigned short);
int __fastcall MscHasStructParam(int attributes, TupleType type, unsigned long size);
int __fastcall UsesMBArg(Tuple *t);
int __fastcall InlBadSegmentCrossing(tagSYMBOL *a, tagSYMBOL *b);
int __fastcall PogoAlwaysInline(tagSYMBOL *sym);
extern const TupleType g_103e7a7c;

// ---------------------------------------------------------------------------------------------------------------
// The SSA rename stacks of ssa_alias.obj.

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 0x08: 1: register, 2: symbol, ...
    unsigned char field_9;                           // 0x09: bit 1
    unsigned char field_a;                          // 0x0a: bit 0x80
    char pad_b;
    tagSYM *field_c;                                // 0x0c: base symbol
    int field_10;                                   // 0x10
    char pad_14[0x18 - 0x14];
    void *field_18;                                 // 0x18: the symbol's definition
    char pad_1c[0x20 - 0x1c];
    unsigned field_20;                              // 0x20: register number
    char pad_24[0x44 - 0x24];
    unsigned char field_44;                         // 0x44: bit 2
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c: first tuple
    Tuple *last;                                    // 0x20: last tuple
};

struct FuncBlocks {
    tagBLOCK *first;                                // 0x00
};

struct tagFUNC {
    char pad_0[8];
    FuncBlocks *blocks;                             // 0x08
};

enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };
enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2, SSACLASS_THREE = 3 };

struct tagOPTRENAME {
    int state;                                      // 0x00
    int field_4;
    Tuple *field_8;
    int field_c;
    int field_10;
};

tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaGoptPopDef(Tuple *a, Tuple *b, tagBLOCK *block);

// Does a symbol stand for a value that is not renamed? The same test SsaOptTos makes.
static __forceinline bool notRenamed(tagSYM *sym)
{
    if (sym->field_c->field_10 != 0)
        return false;
    unsigned char cls = sym->kind;
    return (cls == 5 || cls == 3 || cls == 4 || cls == 6) &&
           (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// The kinds of operand that are renamed: 1 a register, 2 a symbol, 5 and 6 an indirection.
static __forceinline bool isRenamedKind(unsigned char kind)
{
    return ((1 << kind) & 0x66) != 0;
}

// A register that takes no part in the renaming.
static __forceinline bool isFixedRegister(Tuple *t)
{
    tagSYM *reg = (tagSYM *)t->field_28;
    return reg && reg->kind == 1 && (RegAttrib[reg->field_20] & 4);
}

// An operand that no aliased store can change: a register, or a symbol that is not renamed.
static __forceinline bool isUnaliased(Tuple *t, unsigned char kind)
{
    if (NoCodeGenPass)
        return kind == 1 || (kind == 2 && (((tagSYM *)t->field_24)->field_44 & 4));
    return kind == 1 || (kind == 2 && notRenamed((tagSYM *)t->field_24));
}

// @ 0x1005e650 forced 0,1,2,3,4,5,6,31,32,33,34,39,40,41,42,46,48,49,50,60,35,36,37,38,7,8,9,10,14,19,20,21,22,26,29,30,47~,27,28,23,24,25/11,12,13,15,16,17,18,43,44,45,51,52,53,54,55,56,57,58,59; order 0 7 < 6
void __fastcall SsaGoptPushEntry(tagFUNC *func, SSACLASS cls)
{
    tagBLOCK *block = func->blocks->first;
    Tuple *label = 0;
    for (Tuple *t = block->first; t; t = t->next) {
        unsigned char kind = t->kind;
        __assume(kind <= 0x1f);                     // keeps the read and the test two instructions
        if (kind == 0x17) {
            label = t;
            break;
        }
    }
    if (cls == SSACLASS_ONE) {
        for (Tuple *p = label->parameters; p; p = p->next) {
            unsigned char kind = p->kind;
            if (!isRenamedKind(kind) || (kind == 1 && isFixedRegister(p)))
                continue;
            if (isUnaliased(p, kind))
                continue;
            p->prev = label;
            SsaOptPushDefRename(label, SSA_CONTEXT_ONE, p, (int)tls_0.renames[(unsigned)p->field_14 >> 2], block);
        }
    } else if (cls == SSACLASS_THREE) {
        for (Tuple *p = label->parameters; p; p = p->next) {
            if (!isUnaliased(p, p->kind))
                continue;
            p->prev = label;
            SsaOptPushDefRename(label, SSA_CONTEXT_ONE, p, (int)tls_0.renames[(unsigned)p->field_14 >> 2], block);
        }
    } else {
        for (Tuple *p = label->parameters; p; p = p->next) {
            unsigned char kind = p->kind;
            if (!isRenamedKind(kind) || (kind == 1 && isFixedRegister(p)))
                continue;
            p->prev = label;
            SsaOptPushDefRename(label, SSA_CONTEXT_ONE, p, (int)tls_0.renames[(unsigned)p->field_14 >> 2], block);
        }
    }
}

// Whether the operand's kind is one of the set; the mask is a value of its own in the original.
static __forceinline int kindIn(Tuple *t, int set)
{
    int mask = (1 << t->kind) & set;
    if (!mask)
        return 0;
    return mask;
}

// isUnaliased with the classes in the order that the loop over the sources has; each test reads the class again.
static __forceinline bool isUnaliasedSource(Tuple *t)
{
    if (NoCodeGenPass)
        return t->kind == 1 || (t->kind == 2 && (((tagSYM *)t->field_24)->field_44 & 4));
    if (t->kind == 1)
        return true;
    if (t->kind != 2)
        return false;
    tagSYM *sym = (tagSYM *)t->field_24;
    if (sym->field_c->field_10)
        return false;
    volatile unsigned char *cls = &sym->kind;
    return (*cls == 3 || *cls == 4 || *cls == 5 || *cls == 6) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// The same with the order of the loop over the destinations.
static __forceinline bool isUnaliasedDest(Tuple *t)
{
    if (NoCodeGenPass)
        return t->kind == 1 || (t->kind == 2 && (((tagSYM *)t->field_24)->field_44 & 4));
    if (t->kind == 1)
        return true;
    if (t->kind != 2)
        return false;
    tagSYM *sym = (tagSYM *)t->field_24;
    if (sym->field_c->field_10)
        return false;
    unsigned char cls = sym->kind;
    return (cls == 4 || cls == 3 || cls == 5 || cls == 6) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// @ 0x101697e0 forced 0,1,2,3,5,7,8,9,11,27,28,29,30,31,32,34,36,37,38,42,43,48,58,59,60,61,6,4~,49,50,51,55,56,57,33~,35,40,41~,12,17,18,19,26,52,53,54/10,13,14,15,16,20,21,22,23,24,25,39,44,45,46,47; conv ?SsaGoptPopDef@@YIPAUtagOPTRENAME@@PAVTuple@@0PAUtagBLOCK@@@Z dead=0,2; speed on; cse L12#4 off; cse L12#5 off; cse L12#6 off; cse L12#10 off; cse L12#11 off; reg t627 edx; reg _mask$1 edi
tagOPTRENAME *__fastcall SsaGoptPopAliased(Tuple *t, tagBLOCK *block)
{
    tagOPTRENAME *top = 0;
    if (t->opcode != 0x529) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (kindIn(leaf, 6)) {
                tagSYM *sym = (tagSYM *)leaf->field_24;
                __assume(sym != 0);                         // the symbol is read before the kind is tested
                if (leaf->kind != 1 && sym->field_18)
                    continue;
            }
            if ((kindIn(leaf, 6) || kindIn(leaf, 0x60)) && !(leaf->kind == 1 && isFixedRegister(leaf)) &&
                (leaf->field_14 & 3) && !isUnaliasedSource(leaf))
                SsaGoptPopDef(t, leaf, block);
        }
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        if (kindIn(leaf, 6)) {
            tagSYM *sym = (tagSYM *)leaf->field_24;
            __assume(sym != 0);                         // the symbol is read before the kind is tested
            if (leaf->kind != 1 && sym->field_18)
                continue;
        }
        if ((((kindIn(leaf, 6) || (1 << leaf->kind & 0x60)) && !(leaf->kind == 1 && isFixedRegister(leaf))) ||
             (t->opcode == 0x529 && leaf->kind == 7)) &&
            (leaf->field_14 & 3) && !isUnaliasedDest(leaf))
            top = SsaGoptPopDef(t, leaf, block);
    }
    return top;
}
