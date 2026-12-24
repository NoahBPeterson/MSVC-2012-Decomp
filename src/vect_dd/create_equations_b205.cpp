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
    // noalias, on these three: the original was linked as a whole program and knew that they keep none of the addresses
    // of locals they are given, so the subscript pointer stays in a register. (Inferred from the code; they were not read.)
    __declspec(noalias) static Coefficient *DD_GetCoefficientNode(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
    __declspec(noalias) static Coefficient *DD_GetCoefficientNodeDoubleIV(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
    __declspec(noalias) static unsigned char DD_CreateEquations_ParseArrayBase(Tuple *, Tuple *, Tuple **, Tuple **, bool *, __int64 *, int *);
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
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Reads behind a barrier: the original loads these fields again where c2 would reuse the first load.
static __forceinline unsigned char conditionAgain(Tuple *p) { _ReadWriteBarrier(); return p->condition; }
static __forceinline __int64 valueOf(Tuple *p) { __int64 value = *(__int64 *)&p->field_28; __assume(p != 0); return value; }
static __forceinline Tuple *linkOf(Tuple *p) { _ReadWriteBarrier(); return p->ud_link; }
static __forceinline Tuple *nextOf(Tuple *p) { _ReadWriteBarrier(); return p->next; }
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

static __forceinline Tuple *definitionOfKind(unsigned char kind, Tuple *operand)
{
    if (kindMask(kind) == 0)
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
        if (def && linkOf(def) != 0 && kindOf(linkOf(def)) == KIND_DO_LOOP &&
            def == loopIv(loopInfo(linkOf(def))))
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
            if (kindOf(s) == KIND_CONST && (conditionAgain(s) & 0x1f) == 0x1f)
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
                    second->ivSign = -1;
            }
            continue;
        }
        if (kind == 3 || kind == 4)
            return false;
        if (definitionOfKind(kind, s)) {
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

// @ 0x1015f940 forced 0,3,4,1,2,5,6,7,16,17,18,30,31,26,27,28,29,8,9,13,14,23,24,25,40,42,43,45,46,95,96,81,49,50,51,52,55,56,90,91,65,66,67,68,15,32,33,237,238,239,240,253,254,255,264,100,10,11,12,21,109,22,19,20,41,69,70,71,115,116,117,160,161,162,187,188,189,190,229,230,231,256,191,192,225,226,227,228,246,247,249,250,251,261,262,263,268,252,76,44,48,53,54,97,98,133,134,153,154,173,174,175,102,135,136,103,104,155,156,157,37,38,39,257,258,269,270,57,87,59,72,73,74,77,78,79,118,119,120,121,122,163,164,165,139,75,34,35,36,62,63,64,108~,146,147,148,182,183,193,194,195,196,197,198,112,137,138,113,114,158,159,178,179,180,181,209,210,211,241,242,88,89,140,144,145,141,142,143,110,111,184,185,186,212,213,214,215,216,217,47,80,105,106,107,218,219,233,234,235,232,220,221,265,266,267,243,244,248,259,260,236,176,177,199,200,222,223,224,82,83,123,124,125,168,169,170,84,101,166,58,201,202,203,204,205,206,207,208,85,86,126,149,150,129,130,131,132,167,127,151,152,128/245,171,172,60,61,99,92,93,94; lines docs/forced/1015f940.txt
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
            if (kindOf(nextOf(s)) == KIND_CONST && (nextOf(s)->condition & 0x1f) == 0x1e)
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
                    sub->number = (int)valueOf(extent);
                    sub->extent = valueOf(extent);
                } else {
                    // The extent is a variable: look for the multiplication that uses this product.
                    Tuple *use = t->next;
                    Tuple *product = t;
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
                } else if (!definitionOfKind(kind, other)) {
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
                    if (kindOf(nextOf(s)) != KIND_SYMBOL && kindOf(nextOf(s)) != KIND_CONST)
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
            if (!sameBaseType(t, t->src) || !baseTypeMask(s))
                break;
            unsigned char kind = kindOf(s);
            if (definitionOf(s))
                continue;
            if (!isIv(s) && kind != KIND_SYMBOL)
                break;
            Tuple *use = Tuple::FindUse(t, 0);
            if (!use)
                break;
            Tuple *left;
            if (use->opcode == OPCODE_MUL &&
                (left = use->src, isExtent(left) || (kindOf(nextOf(left)) == KIND_CONST &&
                                    (nextOf(left)->condition & 0x1f) == 0x1f) ||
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

    if (t != end->next)
        return 0;
    if (!created)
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
