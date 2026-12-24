// Inserts the write checks for the operands that an intrinsic writes through.
// build: ltcg
#define TLS_START 0x110
#define TLS_STATE tls_110
#include "bgi_checks_b207.h"
struct tagINTR_INFO { unsigned __int64 flags; int field_8[4]; };
extern const tagINTR_INFO Intrin_attrs[];
TupleType IntrinsicWriteType(Tuple *);
void CheckSymWriteInBounds(tagSYM *, unsigned);
int IsUnsafeLocal(tagSYM *);
int IsUnsafeGlobal(tagSYM *);
void InsertWriteCheck(tagFUNC *, Tuple *, Tuple *);

// The real body (bgi/globals.cpp, 0x101c8820): the whole-program link knows that it leaves ecx (the symbol) alone.
__declspec(noinline) int IsTemp(tagSYM *sym)
{
    tagSYMBOL *info = sym->first->symbol;
    return !info || info->field_35 == 0x26;
}

CHECKED_READ(def)
CHECKED_READ(sym)
static __forceinline int NeedsNoCheck(int number)
{
    return number == 0x2b7 || number == 0x2b6 || (number >= 0x401 && (number <= 0x404 ||
        (number > 0x4ab && (number <= 0x4af || (unsigned)(number - 0x6b1) <= 0xd))));
}

// @ 0x101c7f70 exact
void InsertWriteCheckBeforeIntrinsic(tagFUNC *fn, Tuple *t)
{
    int number = t->intrinNum;
    if (NeedsNoCheck(number))
        return;
    SetLine(fn, t);
    Tuple *written[4] = { 0 };
    written[0] = Intrin_attrs[number].flags & 0x800 ? t->src : 0;
    for (int i = 0; i < 4; i++) {
        if (!written[i])
            continue;
        TupleType type = IntrinsicWriteType(t);
        Tuple *address = Read_def(written[i]->sym)->src;
        if (address->kind == 3) {
            tagSYM *sym = address->sym;
            unsigned mode = TLS_STATE.module->flags >> 27 & 0xf;
            if (mode == 1 || mode == 3 || mode == 5)
                CheckSymWriteInBounds(sym, type.bits & 0xfff);
            else if ((IsUnsafeLocal(sym) || IsUnsafeGlobal(sym)) && !IsTemp(sym))
                InsertWriteCheck(fn, t, Tuple::MakeSymSimple(sym));
        } else {
            Tuple *def = written[i]->sym->def;
            if (KindIn(address->kind, 6) && address->sym->def)
                Tuple::ChangeSDSUtoSDMU(address->sym->def);
            else if (address->kind == 6 || address->operandFlags & 0x100) {
                def->opcode = MapOpcode(0x510);
                Tuple::ChangeSDSUtoSDMU(def);
                Tuple *copy = Tuple::Copy(def->dst, POOL_0);
                copy = Tuple::Copy(Tuple::MakeTmpUnary(0x50d, written[i]->type, copy, Tuple::InsertAfter, def)->dst, POOL_0);
                Tuple::ReplaceSrc(t, written[i], copy);
                address = def->dst;
            }
            if (KindIn(address->kind, 0x180)) {
                Tuple *temp = Tuple::MakeTmpVar(address->type);
                Tuple::MakeUnary(0x510, address->type, temp, Tuple::Copy(address, POOL_0), Tuple::InsertBefore, t);
                address = temp;
            }
            InsertWriteCheck(fn, t, Tuple::MakeIndir(0x4fe, type, 0, 0, Tuple::Copy(address, POOL_0), 0, 1, 0xff));
        }
    }
}
