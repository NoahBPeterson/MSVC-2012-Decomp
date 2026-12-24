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
extern unsigned RegAttrib[];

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

// The complement of notRenamed, with the tests written in the order the compiler tests them.
static __forceinline bool renamed(tagSYM *sym)
{
    if (sym->field_c->field_10 != 0)
        return false;
    unsigned char cls = sym->kind;
    return (cls == 5 || cls == 3 || cls == 4 || cls == 6) &&
           (sym->field_9 & 2) && (sym->field_a & 0x80);
}

// @ 0x1005e650 open 80%
void __fastcall SsaGoptPushEntry(tagFUNC *func, SSACLASS cls)
{
    tagBLOCK *block = func->blocks->first;
    Tuple *label = 0;
    for (Tuple *t = block->first; t; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x17) {
            label = t;
            break;
        }
    }
    if (cls == 1) {
        for (Tuple *p = label->parameters; p; p = p->next) {
            unsigned char k = p->kind;
            if (!((1 << k) & 0x66))
                continue;
            if (k == 1) {
                tagSYM *u = (tagSYM *)p->field_28;
                if (u && u->kind == 1 && (RegAttrib[u->field_20] & 4))
                    continue;
                continue;
            }
            bool push = true;
            if (k == 2) {
                tagSYM *s = (tagSYM *)p->field_24;
                if (NoCodeGenPass) {
                    if (s->field_44 & 4)
                        push = false;
                } else if (s->field_c->field_10 == 0 && (s->kind == 5 || s->kind == 3 ||
                                                         s->kind == 4 || s->kind == 6) &&
                           (s->field_9 & 2) && (s->field_a & 0x80)) {
                    push = false;
                }
            }
            if (push) {
                p->prev = label;
                SsaOptPushDefRename(label, SSA_CONTEXT_ONE, p, (int)tls_0.renames[(unsigned)p->field_14 >> 2], block);
            }
        }
    } else if (cls == 3) {
        for (Tuple *p = label->parameters; p; p = p->next) {
            unsigned char k = p->kind;
            bool push = false;
            if (k == 1) {
                push = true;
            } else if (k == 2) {
                tagSYM *s = (tagSYM *)p->field_24;
                if (NoCodeGenPass) {
                    if (s->field_44 & 4)
                        push = true;
                } else if (notRenamed(s)) {
                    push = true;
                }
            }
            if (push) {
                p->prev = label;
                SsaOptPushDefRename(label, SSA_CONTEXT_ONE, p, (int)tls_0.renames[(unsigned)p->field_14 >> 2], block);
            }
        }
    } else {
        for (Tuple *p = label->parameters; p; p = p->next) {
            unsigned char k = p->kind;
            if (!((1 << k) & 0x66))
                continue;
            if (k == 1) {
                tagSYM *u = (tagSYM *)p->field_28;
                if (u && u->kind == 1 && (RegAttrib[u->field_20] & 4))
                    continue;
            }
            p->prev = label;
            SsaOptPushDefRename(label, SSA_CONTEXT_ONE, p, (int)tls_0.renames[(unsigned)p->field_14 >> 2], block);
        }
    }
}

// @ 0x101697e0 open 75%
tagOPTRENAME *__fastcall SsaGoptPopAliased(Tuple *t, tagBLOCK *block)
{
    tagOPTRENAME *saved = 0;
    if (t->opcode != 0x529) {
        for (Tuple *p = t->src; p; p = p->next) {
            unsigned char k = p->kind;
            if ((1 << k) & 6) {
                tagSYM *s = (tagSYM *)p->field_24;
                if (k == 2 && s->field_18)
                    continue;
                if (k == 1 && p->field_28) {
                    tagSYM *u = (tagSYM *)p->field_28;
                    if (u->kind == 1 && (RegAttrib[u->field_20] & 4))
                        continue;
                }
            } else if (!((1 << k) & 0x60)) {
                continue;
            }
            if (!(p->field_14 & 3))
                continue;
            if (NoCodeGenPass) {
                if (k == 1)
                    continue;
                if (k == 2 && (((tagSYM *)p->field_24)->field_44 & 4))
                    continue;
            } else {
                if (k == 1)
                    continue;
                if (k == 2 && notRenamed((tagSYM *)p->field_24))
                    continue;
            }
            saved = SsaGoptPopDef(p, p, block);
        }
    }
    for (Tuple *p = t->dst; p; p = p->next) {
        unsigned char k = p->kind;
        unsigned mask = 1 << k;
        if (mask & 6) {
            tagSYM *s = (tagSYM *)p->field_24;
            if (k == 2 && s->field_18)
                continue;
            if (k == 1 && p->field_28) {
                tagSYM *u = (tagSYM *)p->field_28;
                if (u->kind == 1 && (RegAttrib[u->field_20] & 4))
                    continue;
            }
        } else if (!(mask & 0x60)) {
            if (t->opcode != 0x529 || k != 7)
                continue;
        }
        if (!(p->field_14 & 3))
            continue;
        if (NoCodeGenPass) {
            if (k == 1)
                continue;
            if (k == 2 && (((tagSYM *)p->field_24)->field_44 & 4))
                continue;
        } else {
            if (k == 1)
                continue;
            if (k == 2 && notRenamed((tagSYM *)p->field_24))
                continue;
        }
        saved = SsaGoptPopDef(p, p, block);
    }
    return saved;
}
