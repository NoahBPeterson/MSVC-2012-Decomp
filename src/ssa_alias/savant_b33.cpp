// SSA partially-available and pop peepholes (ssa_alias.obj, 17.00.61030).
// build: /O2
// Tuple, block and thread-state layouts are read off the code of that build.

#include <intrin.h>

struct tagBLOCK;
struct tagFUNC;
struct tagSYM;

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind;                                // 0x0c
    unsigned char flags;                               // 0x0d
    unsigned char field_e;                             // 0x0e
    unsigned char condition;                           // 0x0f
    unsigned type_bits;                                // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line;                               // 0x20
    unsigned short field_22;                           // 0x22
    union {
        int field_24;                                  // 0x24
        struct {
            unsigned char field_24_byte;
            unsigned char field_25;
            unsigned char field_26;
            unsigned char field_27;
        };
    };
    int field_28;                                      // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34
    int field_38;                                      // 0x38
    int field_3c;
    int field_40;
    int field_44;
};

struct tagBLOCK {
    int field_0;
    tagBLOCK *next;                                    // 0x04
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    Tuple *first;                                      // 0x1c
    Tuple *last;                                       // 0x20
};

struct BlockList {
    int field_0;
    tagBLOCK *first;                                   // 0x04
};

struct tagFUNC {
    int pad[2];
    BlockList *blocks;                                 // 0x08
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                                // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;                                 // 0x20
    char pad_24[0x20];
    unsigned char field_44;                            // 0x44
};

extern const unsigned long RegAttrib[];

// Thread-local state from offset 8 of the thread's block on.
struct SsaTls {
    char pad_0[0x114c0];
    int partialMode;                                   // 0x114c0
};
extern __declspec(thread) SsaTls tls_8;

void __fastcall SsaPotentialPRE(Tuple *t1, Tuple *t2);

// The masks of a kind, returned by value: that keeps the original's `and eax, ...` before the jump.
static __forceinline unsigned IsSymbolLeaf(unsigned char kind)
{
    unsigned mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned IsMemoryLeaf(unsigned char kind)
{
    unsigned mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned IsLeaf(unsigned char kind)
{
    unsigned mask = (1u << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// A symbol or a memory operand that SSA renames: anything but a register the target keeps for itself.
static __forceinline bool IsRenamedLeaf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!IsSymbolLeaf(kind)) {
        unsigned char again = kind;
        __assume(again != 0xff);
        if (!IsMemoryLeaf(again))
            return false;
    }
    if (kind == 1) {
        tagSYM *reg = (tagSYM *)leaf->field_28;
        if (reg && reg->kind == 1 && (RegAttrib[reg->field_20] & 4))
            return false;
    }
    return true;
}

static __forceinline bool IsCandidate(Tuple *t)
{
    if (t->kind == 0x15 && t->opcode == 0x555)
        return false;
    int op = t->opcode;
    if (op != 0x577) {
        if (op == 0x547 || op == 0x54e || op == 0x54d || op == 0x54c)
            return false;
        if (t->kind == 0x14 && op != 0x574 && op != 0x58f && op != 0x583 && op != 0x571 && op != 0x56f && op != 0x573)
            return false;
    }
    SsaTls *state = &tls_8;
    __assume(state != 0);
    return !(state->partialMode && t->field_25 == 0x12);
}

// @ 0x1008eb30 forced 0,1,2,3,4,6,7,8,9,10,11,18,19,20,21,23,29,30,32,33,37,39,40,41,42,45,46,47,48,54,55,56,57,58,22,27,28~,24,25,26,43,44,34,35,36,12,13,14,15,16,17,5~,38,31/49,50,51,52,53; copyprop L10#25 off; copyprop L9#6 off; prio _t$1 1; reg _t$1 edi; reg _first$1 ebx; reg _prev$1 edx; reg _def$1 ebx; reg _block$1 ecx; reg t583 eax
void __fastcall SsaGoptPartial(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        Tuple *first = block->first;
        Tuple *prev;
        for (Tuple *t = block->last->prev; t != first; t = prev) {
            prev = t->prev;
            if (!(t->flags & 1) || !IsCandidate(t))
                continue;
            for (Tuple *src = t->src; src; src = src->next) {
                if (!IsRenamedLeaf(src) && (t->opcode != 0x529 || src->kind != 7))
                    continue;
                Tuple *def = src->prev;
                if (def) {
                    if ((src->field_14 & 3) == 1) {
                        SsaPotentialPRE(src, def->prev);
                    } else {
                        if (IsLeaf(def->kind) && (def->field_14 & 3) == 1) {
                            Tuple *last = def->prev;
                            if (last && last->kind != 0x17)
                                SsaPotentialPRE(def, last->prev);
                        }
                        if (!(src->prev->field_14 & 3))
                            src->prev = src->prev->prev;
                    }
                }
                Tuple *phi = src->prev;
                if (phi && (phi->field_14 & 3) == 2) {
                    Tuple *copy = phi->prev;
                    if (copy && copy->opcode == 0x529) {
                        unsigned char live = copy->field_24_byte;
                        __assume(copy != 0);
                        if (live)
                            src->prev = 0;
                    }
                }
            }
            int state = t->field_14;
            if (!(state & 3) && state) {
                Tuple *phi = (Tuple *)state;
                if ((phi->field_14 & 3) == 2) {
                    Tuple *copy = phi->prev;
                    if (copy && copy->opcode == 0x529 && copy->field_24_byte)
                        t->field_14 = 0;
                }
            }
        }
    }
}

enum SSACLASS { SSA_ALIASED = 1, SSA_UNALIASED = 2, SSA_OTHER = 3 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T v; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct tagOPTRENAME {
    int state;                                         // 0x00
    int field_4;                                       // 0x04
    Tuple *field_8;                                    // 0x08
    int field_c;                                       // 0x0c
    int field_10;                                      // 0x10
};

tagOPTRENAME *__fastcall SsaGoptPopDef(Tuple *a, Tuple *b, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaGoptPopAliased(Tuple *t, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaGoptPopTup(Tuple *t, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaGoptProbeTos(Tuple *t, tagBLOCK *block);

// As IsCandidate, with the byte at 0x25 read into a register first, as the original does here.
static __forceinline bool IsPoppable(Tuple *t)
{
    if (t->kind == 0x15 && t->opcode == 0x555)
        return false;
    int op = t->opcode;
    if (op != 0x577) {
        if (op == 0x547 || op == 0x54e || op == 0x54d || op == 0x54c)
            return false;
        if (t->kind == 0x14 && op != 0x574 && op != 0x58f && op != 0x583 && op != 0x571 && op != 0x56f && op != 0x573)
            return false;
    }
    SsaTls *state = &tls_8;
    __assume(state != 0);
    if (!state->partialMode)
        return true;
    unsigned char kind = t->field_25;
    _ReadWriteBarrier();
    if (kind == 0x12)
        return false;
    return true;
}

// Whether nothing else can reach the value an operand names: a register, or a scalar whose address is not taken.
static __forceinline bool IsUnaliased(Tuple *t)
{
    if (NoCodeGenPass.v)
        return t->kind == 1 || (t->kind == 2 && (((tagSYM *)t->field_24)->field_44 & 4));
    if (t->kind == 1)
        return true;
    if (t->kind != 2)
        return false;
    tagSYM *sym = (tagSYM *)t->field_24;
    if (((tagSYM *)sym->field_c)->field_10)
        return false;
    if (sym->kind != 3 && sym->kind != 4 && sym->kind != 5 && sym->kind != 6)
        return false;
    return !(sym->field_9 & 2) || !(sym->field_a & 0x80);
}

// @ 0x10169490 forced 0,1,2,4,5,6,7,8,9,16,17,20,22,23,24,25,27,28,30,31,32,34,35,36,37,40,41,76,77,26~,21,39,33~,10,11,12,13,14,15,18,42,43,44,49,50,29,59,60,65,66,74,75,3~,45,46/19,38,47,48,51,52,53,54,55,56,57,58,61,62,63,64,67,68,69,70,71,72,73; conv ?SsaGoptPopDef@@YIPAUtagOPTRENAME@@PAVTuple@@0PAUtagBLOCK@@@Z dead=0,2; conv ?SsaGoptPopAliased@@YIPAUtagOPTRENAME@@PAVTuple@@PAUtagBLOCK@@@Z dead=1; conv ?SsaGoptPopTup@@YIPAUtagOPTRENAME@@PAVTuple@@PAUtagBLOCK@@@Z dead=1; conv ?SsaGoptProbeTos@@YIPAUtagOPTRENAME@@PAVTuple@@PAUtagBLOCK@@@Z dead=1; prio _t$1 1; reg _t$1 esi; prio _prev$1 2; reg _prev$1 ebx; reg _dst$1 edi; prio _def$1 3; reg _def$1 edx; reg _first$1 ebx; reg _cls$1 edi; reg _tos$1 eax; frame align pad; reg t630 eax; slot _savedSymbol$8582 -4; slot _savedBit$8579 -8; slot _cls$1$8752 -12
void __fastcall SsaOptPop(tagBLOCK *block, SSACLASS cls)
{
    Tuple *first = block->first;
    Tuple *prev;
    for (Tuple *t = block->last->prev; t != first; t = prev) {
        prev = t->prev;
        if (!(t->flags & 1) || !IsPoppable(t)) {
            unsigned char kind = t->kind;
            _ReadWriteBarrier();   // the original compares the register, not the memory
            if (kind != 0x15 || t->opcode != 0x555)
                continue;
        }
        tagOPTRENAME *def;
        if (cls == SSA_ALIASED) {
            def = SsaGoptPopAliased(t, block);
        } else if (cls == SSA_OTHER) {
            def = 0;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                // volatile: the original keeps both on the stack and reads them back for the second test
                unsigned char kind = dst->kind;
                unsigned bit = 1u << kind;
                unsigned savedBit;
                *(volatile unsigned *)&savedBit = bit;
                unsigned symbol = bit & 6;
                volatile unsigned savedSymbol = symbol;
                if (symbol) {
                    if (((tagSYM *)dst->field_24)->field_18 && kind != 1)
                        continue;
                    symbol = savedSymbol;
                }
                _ReadWriteBarrier();
                if (!symbol && !(savedBit & 0x60))
                    continue;
                if (kind == 1) {
                    tagSYM *reg = (tagSYM *)dst->field_28;
                    if (reg && reg->kind == 1 && (RegAttrib[reg->field_20] & 4))
                        continue;
                }
                if (dst->field_14 & 3)
                    def = SsaGoptPopDef(dst, dst, block);
            }
            _ReadWriteBarrier();   // the original tests def here even when there was no dst
        } else {
            def = SsaGoptPopTup(t, block);
        }
        if (!def || t->opcode != 0x529 || def->field_10)
            continue;
        if (cls == SSA_OTHER) {
            if (!IsUnaliased(t))
                continue;
        } else if (cls == SSA_ALIASED) {
            if (IsUnaliased(t))
                continue;
        }
        tagOPTRENAME *tos = SsaGoptProbeTos(t, block);
        if (tos)
            --tos->field_10;
    }
}
