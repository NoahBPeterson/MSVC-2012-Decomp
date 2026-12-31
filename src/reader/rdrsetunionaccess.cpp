// Marks a field access of a union as unsafe unless the field's layout says otherwise.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)
CHECKED_READ(symbol)
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct OperandFlags {
    unsigned : 14;
    unsigned condition : 4;
    unsigned unsafeUnion : 1;
};
static __forceinline OperandFlags &Flags(Tuple *t) { return *(OperandFlags *)&t->block; }
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
struct tagCILMETASCOPE { int field_0; };
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;
};
struct tagSYMBOL {
    char field_0[0x3f];
    unsigned char : 6;
    unsigned char safeLayout : 1;
};
struct tagSYMLINK {
    int field_0;
    int field_4;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    tagSYMLINK *owner;
};
int ItfManagedParseObjectField(Tuple *, int *, int *, tagMOD **);
int IMetaIsSafeLayout(tagCILMETASCOPE *, unsigned long);
template<class T> static __forceinline Tuple *Read_src(T *p) { __assume(p != 0); return p->src; }
static __forceinline int IsUnionSym(Tuple *t)
{
    if (t->kind == 2 && t->sym->owner->field_4 && t->sym->symbol)
        return 1;
    return 0;
}
static __forceinline int IsImmediate(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 7)
        return 1;
    return 0;
}
// Marks an operand whose access goes through a union without a safe layout.
// @ 0x100b8920 forced 0,4,5,6,7,8,9,10,21,16,17,18,19,11,15,20,1,2/3,12,13,14~
void RdrSetUnionAccess(Tuple *t)
{
    if (t->kind == 0x12) {
        int field;
        int token;
        tagMOD *mod;
        if (ItfManagedParseObjectField(t, &field, &token, &mod)) {
            if (!IMetaIsSafeLayout(&mod->scope, field))
                Flags(t->dst).unsafeUnion = 1;
            return;
        }
    }
    if (t->flags & 1) {
        Tuple *dst = t->dst;
        if (t->opcode == 0x52c) {
            Tuple *left = t->src;
            if (IsUnionSym(left) && IsImmediate(left->next)) {
                Flags(dst).unsafeUnion = Read_symbol(left->sym)->safeLayout;
                return;
            }
            Tuple *right = left->next;
            if (IsUnionSym(right) && IsImmediate(Read_src(t))) {
                Flags(dst).unsafeUnion = Read_symbol(right->sym)->safeLayout;
                return;
            }
        }
        Flags(dst).unsafeUnion = 1;
    } else if (t->kind == 2 && t->sym->owner->field_4 && t->sym->symbol)
        Flags(t).unsafeUnion = t->sym->symbol->safeLayout;
    else
        Flags(t).unsafeUnion = 1;
}
