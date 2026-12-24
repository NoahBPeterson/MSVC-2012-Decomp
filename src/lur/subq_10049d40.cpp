// LurHoistConverts: hoist the conversions and addresses of a loop's induction
// variables out of the loop (lur.obj).
#include "lur.h"

struct SsaRegister {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 1 a machine register
    unsigned char field_9[0x20 - 9];
    unsigned number;                // 0x20: its attribute in RegAttrib
};

struct tagSYM {
    unsigned char field_0[0xa];
    unsigned char flags_a;          // 0x0a: bit 1 marks an IV hash entry visited
    unsigned char field_b[0x18 - 0xb];
    Tuple *definition;              // 0x18
};

struct LoopTail {
    unsigned char field_0[0x40];
    int field_40;                   // 0x40
};

struct TupleWide {
    unsigned char field_0[0x2c];
    int field_2c;                   // 0x2c: the block the instruction belongs to
};

extern const unsigned long RegAttrib[];

void __fastcall LurHoistAddr(tagLOOP *, Tuple *, int);
int __fastcall LurInvariantTree(tagLOOP *, Tuple *, int);
enum SR_Action { SR_NONE = 0 };
Tuple *__fastcall LurFindInIvHash(Tuple *, tagBLOCK *, int, SR_Action);
void __fastcall LurHoistOpconvertForOpcmp(tagLOOP *, Tuple *, Tuple *);
int __fastcall LurTryWidenComparison(tagLOOP *, Tuple *);
void __fastcall LurSetIvHashVisited(int);
void __fastcall LurClearVisited(tagLOOP *);

static __forceinline int KindIn(Tuple *t, int set)
{
    int mask = 1 << t->kind;
    mask &= set;
    __assume(mask >= 0);
    return mask;
}

static __forceinline int IsInteger(const TupleType &type)
{
    int mask = 1 << type.BaseType();
    mask &= 0x1e;
    __assume(mask >= 0);
    return mask;
}

// The base type where it stands in the word. Volatile, because the original reads the word again here.
static __forceinline unsigned TypeBase(const TupleType &type)
{
    return *(const volatile unsigned *)&type.bits & 0x1f000;
}

static __forceinline int TypeSize(const TupleType &type)
{
    return *(const unsigned short *)&type.bits & 0xfff;
}

// Volatile, because the original reads the field again.
static __forceinline Tuple *Read_ud_link(Tuple *t) { return *(Tuple *volatile *)&t->ud_link; }

static __forceinline int IsRegOrSym(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemory(unsigned char kind)
{
    // Keeps this mask apart from the one above: the original shifts twice.
    __assume(kind != 0xff);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// A leaf that has a definition: not a machine register that has none.
static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    if (!IsRegOrSym(t->kind) && !IsMemory(t->kind))
        return 0;
    if (t->kind == 1 && t->reg && ((SsaRegister *)t->reg)->kind == 1
        && (RegAttrib[((SsaRegister *)t->reg)->number] & 4))
        return 0;
    return t->ud_link;
}

// @ 0x10049d40 forced 0,1,3,4,5,6,44,45,46,47,2~,26,35,36,38,39,40,42,43,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,27,29,30,31,33,34,48,62,63,64,49,61,50,51,52,53,54,55,59,56,58,60,57,65,67,66,68,69,70,71,72,73,74/23,24,25,28,32,37,41; shrinkwrap off; recalc k0 on; reg _next$1#2 edx; reg t904 ecx; reg t901 ecx
void __fastcall LurHoistConverts(tagLOOP *loop)
{
    if (loop->flags_4c & 1)
        return;
    for (tagBLOCK *b = loop->header; b != *(tagBLOCK **)loop->latch; b = *(tagBLOCK **)b) {
        Tuple *next;
        Tuple *last = b->field_20;
        for (Tuple *t = b->field_1c->next; t != last; t = next) {
            next = t->next;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            switch (t->opcode) {
            case 0x510:
                if (t->dst->kind == 6) {
                    Tuple *def = DefinitionOf(t->dst->src);
                    if (def)
                        LurHoistAddr(loop, def->ud_link, 0);
                }
                // fall through
            case 0x512:
                if (t->src->kind == 6) {
                    Tuple *def = DefinitionOf(t->src->src);
                    if (def)
                        LurHoistAddr(loop, def->ud_link, 0);
                }
                break;
            case 0x514: {
                if (!(loop->flags_4c & 2))
                    break;
                if (((TupleWide *)t)->field_2c != (int)(long)loop->latch)
                    break;
                if (!IsInteger(t->type))
                    break;
                Tuple *src = t->src;
                if (!IsInteger(src->type) || t->type.BaseType() != 1)
                    break;
                if (TypeBase(src->type) != 0x1000)
                    break;
                if (TypeSize(t->type) != 8 || TypeSize(src->type) != 4)
                    break;
                if (!KindIn(t->dst, 6) || !((tagSYM *)t->dst->sym)->definition)
                    break;
                Tuple *leaf;
                Tuple *user = Tuple::FindUse(t, &leaf);
                if (user->opcode != 0x53d)
                    break;
                Tuple *s = user->src;
                if (s == leaf)
                    s = s->next;
                if (!KindIn(s, 6) || !((tagSYM *)s->sym)->definition)
                    break;
                if (!LurInvariantTree(loop, s, 1))
                    break;
                src = t->src;
                if (Read_ud_link(src) && LurFindInIvHash(src->ud_link, (tagBLOCK *)loop->field_10, 0, SR_NONE)) {
                    next = t->next;
                    LurHoistOpconvertForOpcmp(loop, t, user);
                }
                break;
            }
            }
        }
    }
    LurSetIvHashVisited(1);
    for (tagBLOCK *b = loop->header; b != *(tagBLOCK **)loop->latch; b = *(tagBLOCK **)b) {
        for (Tuple *t = b->field_1c->next; t != b->field_20; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            switch ((unsigned)t->opcode) {
            case 0x529:
            case 0x52c:
            case 0x52d:
            case 0x53d:
                break;
            default:
                for (Tuple *s = t->src; s; s = s->next) {
                    if (s->kind == 2)
                        ((tagSYM *)s->sym)->flags_a &= ~2;
                }
                break;
            }
        }
    }
    for (tagBLOCK *b = loop->header; b != *(tagBLOCK **)loop->latch; b = *(tagBLOCK **)b) {
        Tuple *t = b->field_20->ud_link;
        while ((t->flags & TUPLE_IS_INSTR) && t->opcode == 0x52a)
            t = t->ud_link;
        Tuple *compare = t->ud_link;
        if (t->kind == 0x11 && compare->opcode == 0x53d)
            LurTryWidenComparison(loop, compare);
    }
    LurSetIvHashVisited(0);
    LurClearVisited(loop);
    ((LoopTail *)loop)->field_40 = 0;
}
