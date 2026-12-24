// build: ltcg /Ob1
// vect_dd.obj: turns the address computation of a memory reference into subscripts with coefficients.
#include "tuple.h"

enum { KIND_SYMBOL = 2, KIND_CONST = 7, KIND_DO_LOOP = 0x1f };
enum { OPCODE_COPY = 0x510, OPCODE_CONVERT = 0x514, OPCODE_ADD = 0x52c, OPCODE_SUB = 0x52d, OPCODE_MUL = 0x52e };

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};

// One term of a subscript: iv * factor + addend, or a symbol.
struct Coefficient {
    Coefficient *next;
    Tuple *iv;                                      // 0x04
    Tuple *addend;                                  // 0x08
    Tuple *symbol;                                  // 0x0c
    Tuple *factor;                                  // 0x10
    Tuple *invariant;                               // 0x14
    unsigned char field_18;
    signed char symbolSign;                         // 0x19
    signed char ivSign;                             // 0x1a
};

struct Subscript {
    Subscript *next;
    Coefficient *coefficients;                      // 0x04
    Tuple *result;                                  // 0x08
    Tuple *array;                                   // 0x0c
    Tuple *owner;                                   // 0x10
    int field_14;
    __int64 offset;                                 // 0x18
    __int64 extent;                                 // 0x20
    int field_28;
    int number;                                     // 0x2c
    bool hasOffset;                                 // 0x30
    char field_31[7];
};

struct DoLoopInfo {
    char field_0[0x20];
    Tuple *iv;
};

char *getmem(unsigned pool, unsigned size);

class DataDependence {
    static bool DD_IsAPseudoDimension(Tuple *);
    static bool DD_InstrHasTwoIvs(Tuple *);
    static unsigned char DD_CollectConstant(Coefficient *, Tuple *, Tuple *);
    static Subscript *DD_CreateNPushSubscript(Tuple *);
    static Coefficient *DD_CreateNPushCoeff(Subscript *, Tuple *);
    static Coefficient *DD_GetCoefficientNode(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
    static Coefficient *DD_GetCoefficientNodeDoubleIV(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
    static unsigned char DD_CreateEquations_ParseArrayBase(Tuple *, Tuple *, Tuple **, Tuple **, bool *, __int64 *, int *);
    static int DD_SimplifyAndClassifyEquations(Tuple *, Tuple *, int);
    static bool CollectTerms(Tuple *t, Coefficient *coeff);
    static Tuple *DD_CreateEquations(Tuple *, Tuple *, Tuple *, tagBLOCK *);
};

// The callees whose unread arguments the whole-program link drops.
__declspec(noinline) Subscript *DataDependence::DD_CreateNPushSubscript(Tuple *owner)
{
    Subscript *sub = (Subscript *)getmem(0x21, sizeof(Subscript));
    sub->field_28 = 0;
    sub->coefficients = 0;
    sub->owner = owner;
    Subscript *head = (Subscript *)owner->field_14;
    owner->field_14 = (int)sub;
    if (head)
        sub->next = head;
    return sub;
}

__declspec(noinline) Coefficient *DataDependence::DD_CreateNPushCoeff(Subscript *sub, Tuple *)
{
    Coefficient *coeff = (Coefficient *)getmem(0x21, sizeof(Coefficient));
    coeff->invariant = 0;
    coeff->iv = 0;
    coeff->symbol = 0;
    coeff->addend = 0;
    coeff->factor = 0;
    Coefficient *head = sub->coefficients;
    sub->coefficients = coeff;
    if (head)
        coeff->next = head;
    return coeff;
}

Subscript *SortSubscripts(Subscript *);

__declspec(noinline) int DataDependence::DD_SimplifyAndClassifyEquations(Tuple *stmt, Tuple *, int)
{
    for (Subscript *s = ((Subscript *)stmt->field_14)->next; s; s = s->next)
        if (!s->coefficients)
            return 0;
    return SortSubscripts((Subscript *)stmt->field_14)->array == 0;
}

static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline Tuple *reread(Tuple *&link) { return *(Tuple *volatile *)&link; }
static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int constantMask(unsigned char kind)
{
    int mask = (1u << kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline unsigned char sameBaseType(Tuple *a, Tuple *b)
{
    unsigned char same = !((a->type.bits ^ b->type.bits) & 0x1f000);
    _ReadWriteBarrier();
    return same;
}

// Accessors with an assertion, as in accessors.h: the original computes the
// kind mask and follows the links again at each use.
static __forceinline tagSYM *operandSym(Tuple *p) { __assume(p != 0); return p->sym; }
static __forceinline Tuple *operandDef(Tuple *p) { __assume(p != 0); return p->ud_link; }
static __forceinline Tuple *symDefinition(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline DoLoopInfo *loopInfo(Tuple *p) { __assume(p != 0); return (DoLoopInfo *)p->field_3c; }
static __forceinline Tuple *loopIv(DoLoopInfo *info) { __assume(info != 0); return info->iv; }

static __forceinline Tuple *definitionOf(Tuple *operand)
{
    if (kindMask(kindOf(operand)) == 0)
        return 0;
    return symDefinition(operandSym(operand));
}

static __forceinline bool isDefinedBy(Tuple *operand, Tuple *instr)
{
    return definitionOf(operand) && operand->sym->definition == instr;
}

static __forceinline bool isIv(Tuple *operand)
{
    if (kindMask(kindOf(operand)) && !definitionOf(operand)) {
        Tuple *def = operandDef(operand);
        if (def && reread(def->ud_link) != 0 && kindOf(reread(def->ud_link)) == KIND_DO_LOOP &&
            def == loopIv(loopInfo(reread(def->ud_link))))
            return true;
    }
    return false;
}

// The front end marks the constants of an address: 0x1f the extent of a dimension, 0x1e an offset into a structure.
// Written as two returns: as one `&&` expression CollectTerms keeps the constant 0x1f in a register.
static __forceinline bool isExtent(Tuple *t)
{
    if (t->kind == KIND_CONST)
        return (t->condition & 0x1f) == 0x1f;
    return false;
}

static __forceinline int baseTypeMask(Tuple *t)
{
    int mask = (1 << ((t->type.bits >> 12) & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// The operands of a sum: loop variables, symbols and constants. False when one does not fit into the coefficient.
__forceinline bool DataDependence::CollectTerms(Tuple *t, Coefficient *coeff)
{
    for (Tuple *s = t->src; s; s = s->next) {
        unsigned char kind = kindOf(s);
        if (kind == KIND_CONST) {
            if (isExtent(s))
                continue;
            _ReadWriteBarrier();
            if (isExtent(s))
                continue;
            if (!DD_CollectConstant(coeff, t, s))
                return false;
            continue;
        }
        if (isIv(s)) {
            bool negative = t->opcode == OPCODE_SUB && s == t->src->next;
            if (!coeff->iv) {
                coeff->iv = s;
                if (negative)
                    coeff->ivSign = -1;
            } else {
                Coefficient *second = coeff->next;
                if (!second || !DD_InstrHasTwoIvs(t))
                    return false;
                second->iv = s;
                if (negative)
                    coeff->next->ivSign = -1;        // followed again, not through `second`
            }
            continue;
        }
        if (kind == 3 || kind == 4)
            return false;
        if (definitionOf(s)) {
            if (t->opcode == OPCODE_SUB && s == t->src->next)
                return false;
            continue;
        }
        if (kind != KIND_SYMBOL)
            return false;
        bool positive = t->opcode == OPCODE_ADD || (t->opcode == OPCODE_SUB && s == t->src);
        bool negative = t->opcode == OPCODE_SUB && s == t->src->next;
        if (positive || negative) {
            if (coeff->symbol)
                return false;
            coeff->symbol = s;
            coeff->symbolSign = negative ? -1 : 1;
        } else {
            if (coeff->invariant)
                return false;
            coeff->invariant = s;
        }
    }
    return true;
}

// @ 0x1015f940 open 97% regalloc: the opcode and the kinds of the operands are read once into locals, as in the original (93% to 95%). Before that change, counts filled in and 28 forced registers left 85 of 1600 instruction differences, with esi and edi pushed later than here and six stack slots different; that was not measured again. 95% to 97%: isExtent with two returns, used for both tests in CollectTerms (immediates, as in the original), `coeff->next->ivSign` and `sub->number = number`. Left in the plain build: the block order, `and [mem], 0` for `handled` and `coeff`, one stack slot, and register choices
Tuple *DataDependence::DD_CreateEquations(Tuple *start, Tuple *end, Tuple *stmt, tagBLOCK *)
{
    Tuple *handled = 0;
    Tuple *t = start;
    bool created = false;
    int number = 1;
    if (!end)
        return 0;
    Coefficient *coeff = 0;
    Subscript *sub = DD_CreateNPushSubscript(stmt);
    sub->number = number;
    if (end->opcode != OPCODE_ADD)
        return 0;
    Tuple *array = 0;
    Tuple *arrayOwner = 0;
    bool hasOffset = false;
    __int64 offset = 0;
    int count = 0;
    if (!DD_CreateEquations_ParseArrayBase(stmt, end, &array, &arrayOwner, &hasOffset, &offset, &count))
        return 0;
    if (count != 1)
        return 0;

    bool noExtents = true;
    for (Tuple *p = t; p != end->next; p = p->next) {
        if (p->flags & TUPLE_IS_INSTR) {
            for (Tuple *s = p->src; s; s = s->next) {
                if (isExtent(s)) {
                    noExtents = false;
                    break;
                }
            }
            if (!noExtents)
                break;
        }
    }

    for (; t != end->next; t = t->next) {
        if (t == arrayOwner || t == handled)
            continue;
        int opcode = t->opcode;
        if (opcode == OPCODE_ADD) {
            Tuple *s = t->src;
            if (kindOf(reread(s->next)) == KIND_CONST && (reread(s->next)->condition & 0x1f) == 0x1e)
                continue;
        }
        if (t->field_14 != (int)stmt)
            break;
        if (opcode == OPCODE_MUL || opcode == OPCODE_ADD || opcode == OPCODE_SUB) {
            Tuple *left = t->src;
            Tuple *right = left->next;
            Tuple *other = 0;
            Tuple *extent = 0;
            if (noExtents) {
                if (left->kind == KIND_CONST) {
                    extent = left;
                    other = right;
                } else if (right->kind == KIND_CONST) {
                    extent = right;
                    other = left;
                } else if (DD_IsAPseudoDimension(left)) {
                    extent = left;
                    other = right;
                } else if (DD_IsAPseudoDimension(right)) {
                    extent = right;
                    other = left;
                }
            } else if (isExtent(left)) {
                extent = left;
                other = right;
            } else if (isExtent(right)) {
                extent = right;
                other = left;
            }
            t->field_2c = number;
            if (extent) {
                if (extent->kind == KIND_CONST) {
                    sub->number = (int)*(__int64 *)&extent->field_28;
                    sub->extent = *(__int64 *)&extent->field_28;
                } else {
                    // The extent is a variable: look for the multiplication that uses this product.
                    Tuple *product = t;
                    Tuple *use = t->next;
                    if (use->opcode == OPCODE_CONVERT && isDefinedBy(use->src, t) &&
                        definitionOf(use->dst)) {
                        product = use;
                        use = use->next;
                    }
                    if (use->opcode == OPCODE_MUL) {
                        Tuple *first = use->src;
                        Tuple *found, *partner;
                        if (isDefinedBy(first, product)) {
                            found = first;
                            partner = first->next;
                        } else if (isDefinedBy(first->next, product)) {
                            found = first->next;
                            partner = first;
                        } else {
                            found = 0;
                            partner = 0;
                        }
                        Subscript *outer = sub->next;
                        bool nested = outer != 0;
                        if (found && kindOf(partner) == KIND_CONST && nested) {
                            sub->number = outer->number + 1;
                            handled = use;
                        }
                    }
                }
                unsigned char kind = kindOf(other);
                if (isIv(other)) {
                    coeff = DD_CreateNPushCoeff(sub, t);
                    coeff->iv = other;
                } else if (constantMask(kind)) {
                    if (!baseTypeMask(other))
                        break;
                    coeff = DD_CreateNPushCoeff(sub, t);
                    coeff->addend = other;
                } else if (!definitionOf(other)) {
                    if (kind != KIND_SYMBOL)
                        break;
                    coeff = DD_CreateNPushCoeff(sub, t);
                    bool negative = t->opcode == OPCODE_SUB && other == t->src->next;
                    coeff->symbol = other;
                    coeff->symbolSign = negative ? -1 : 1;
                }
                sub->result = t->dst;
                sub = DD_CreateNPushSubscript(stmt);
                sub->number = 0;
                ++number;
                created = true;
            } else {
                if (DD_InstrHasTwoIvs(t))
                    coeff = DD_GetCoefficientNodeDoubleIV(stmt, t, coeff, &number, &sub);
                else
                    coeff = DD_GetCoefficientNode(stmt, t, coeff, &number, &sub);
                if (!coeff) {
                    Tuple *s = t->src;
                    unsigned char kind = kindOf(s);
                    if (kind != KIND_SYMBOL && kind != KIND_CONST)
                        break;
                    if (kindOf(reread(s->next)) != KIND_SYMBOL && kindOf(reread(s->next)) != KIND_CONST)
                        break;
                    coeff = DD_CreateNPushCoeff(sub, t);
                }
                if (!CollectTerms(t, coeff))
                    break;
            }
        } else if (opcode == OPCODE_COPY) {
            Tuple *s = t->src;
            if (definitionOf(s))
                continue;
            if (!isIv(s) || ((unsigned short)stmt->type.bits & 0xfff) != 1)
                break;
            coeff = DD_CreateNPushCoeff(sub, t);
            coeff->iv = s;
            sub->result = t->dst;
            sub = DD_CreateNPushSubscript(stmt);
            ++number;
            created = true;
        } else if (opcode == OPCODE_CONVERT) {
            Tuple *s = t->src;
            if (!sameBaseType(s, t) || !baseTypeMask(s))
                break;
            unsigned char kind = kindOf(s);
            if (definitionOf(s))
                continue;
            if (!isIv(s) && kind != KIND_SYMBOL)
                break;
            Tuple *use = Tuple::FindUse(t, 0);
            if (!use)
                break;
            Tuple *left = use->src;
            if (use->opcode == OPCODE_MUL &&
                (isExtent(left) || (kindOf(reread(left->next)) == KIND_CONST &&
                                    (reread(left->next)->condition & 0x1f) == 0x1f) ||
                 DD_IsAPseudoDimension(left) || DD_IsAPseudoDimension(left->next))) {
                coeff = DD_CreateNPushCoeff(sub, t);
                if (isIv(s)) {
                    coeff->iv = t->src;
                } else {
                    coeff->symbol = t->src;
                    coeff->symbolSign = 1;
                }
                continue;
            }
            if (!isIv(s) || ((unsigned short)stmt->type.bits & 0xfff) != 1)
                break;
            coeff = DD_CreateNPushCoeff(sub, t);
            coeff->iv = s;
            sub->result = t->dst;
            sub = DD_CreateNPushSubscript(stmt);
            ++number;
            created = true;
        } else {
            break;
        }
    }

    bool any = *(volatile bool *)&created;
    if (t != end->next || !any)
        return 0;
    Coefficient *left = sub->coefficients;
    if (left && (left->invariant || left->iv || left->symbol || left->addend || left->factor))
        return 0;
    sub->coefficients = 0;
    sub->array = Tuple::UseLeaf(array);
    sub->hasOffset = hasOffset;
    sub->offset = offset;
    return DD_SimplifyAndClassifyEquations(stmt, end, number) ? array : 0;
}
