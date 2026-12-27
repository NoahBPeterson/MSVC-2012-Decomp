// Notes the variables that are used although no definition reaches them.
#include "context.h"
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagSYM { char field_0[8]; unsigned char kind; unsigned char bits9; unsigned char bitsA; char field_b; tagSYM *owner; tagSYM *field_10; char field_14[4]; Tuple *def; Tuple *use; unsigned number; char field_24[0x20]; unsigned char bits44; };
struct tagBV;
struct FLOWARC { FLOWARC *next; int field_4[2]; tagBLOCK *block; };
struct tagBLOCK { tagBLOCK *next; tagBLOCK *prev; int field_8; FLOWARC *succs; char field_10[8]; unsigned flags; Tuple *first; Tuple *last; char field_24[0x94]; int number; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
// Whether the leaf is a temporary or a variable nothing else can reach.
static __forceinline bool IsTemp(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass.value) {
        if (kind == 1)
            return true;
        return kind == 2 && leaf->sym->bits44 & 4;
    }
    if (kind == 1)
        return true;
    if (kind == 2) {
        tagSYM *sym = leaf->sym;
        if (!sym->owner->field_10 && (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6)) {
            if (!(sym->bits9 & 2))
                return true;
            if (sym->bitsA & 0x80)
                return false;
            return true;
        }
    }
    return false;
}

void SbvSetBit(tagBV *, unsigned long);
// @ 0x101e5e20 forced frame align pad; reg _t$1 edi
void SsaOptIncludeAllUnaliasedUses(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->head; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            unsigned char kind = t->kind;
            if (kind == 0x15 && t->opcode == 0x555)
                continue;
            int opcode = t->opcode;
            if (opcode == 0x54e || opcode == 0x54c || opcode == 0x547 || opcode == 0x54d)
                continue;
            if (opcode != 0x577 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583 && kind == 0x14
                && opcode != 0x571 && opcode != 0x56f && opcode != 0x573)
                continue;
            if (tlsContext.haveDead && IsKind(t->state, 0x12))
                continue;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                if (IsTemp(leaf) && !leaf->prev)
                    SbvSetBit(tlsContext.undefined, leaf->sym->owner->number);
        }
}
