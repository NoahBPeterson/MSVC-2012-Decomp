// Takes a conversion off an operand and puts it on the result of the instruction.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
#include "accessors.h"
CHECKED_READ(src)
CHECKED_READ(dst)
Tuple *OptLiftSrc(Tuple *, Tuple *);
Tuple *OptInsertConvert(Tuple *, Tuple *, TupleType);
void OptChangeDstType(Tuple *, TupleType);
void SymFree(tagSYM *);
tagSYM *SymMakeTmpReg(TupleType);
void SymSetSyDef(tagSYM *, Tuple *);
Tuple *OptPushShortConvertWayDown(Tuple *, Tuple *);
static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (sym->owner->field_10)
        SymSetSyDef(sym, def);
    else
        sym->def = def;
}
// @ 0x1004c100 forced 0,1,6,8,9,10,7,2,4,5,3
Tuple *OptPopCvt(Tuple *t, Tuple *convert, TupleType type, Tuple *parent)
{
    TupleType wide = convert->type;
    if (TupleType::EquivType(type, Read_src(convert)->type))
        OptLiftSrc(convert, t);
    else {
        convert->type = type;
        Tuple *dst = convert->dst;
        SymFree((tagSYM *)dst->sym->owner);
        dst->sym = SymMakeTmpReg(type);
        dst->type = type;
        SetDef(dst->sym, convert);
        OptPushShortConvertWayDown(convert, t);
    }
    t->type = type;
    if (t->opcode != 0x53d) {
        Tuple *dst = t->dst;
        OptChangeDstType(dst, type);
    }
    Tuple *result = OptInsertConvert(t, parent, wide);
    if (!(1 << result->kind & 0xffe)) {
        Tuple::DetachInstrMemRefRegs(result);
        result->size = 2;
    }
    tlsContext.changed = 1;
    return result;
}
