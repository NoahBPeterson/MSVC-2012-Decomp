// build: ltcg /Ob1
// Passes a string parameter through a new local array of its size and gives the indirection that reads it.
#include "tuple.h"
enum TyBaseType { TyBase6 = 6 };
enum TyFEAlign { TyAlignDefault };
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
enum tagMEMPOOL { MP_0 };
struct tagSYMTAB;
struct tagNODE { char field_0[0xc]; unsigned short flags; char field_e[0x22]; unsigned char align; };
struct tagFUNC { char field_0[0x18]; tagSYMTAB *symtab; };
struct AddrSym { int field_0; tagSYMBOL *symbol; char field_8[0x28]; unsigned char align; };
extern TupleType g_103ea4b0;
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
// The real bodies of the two callees whose use of the registers the link knows: TupleType::Init (0x1007da70,
// tupleType/init.cpp) and the three-argument Tuple::InsertListAfter (0x100bd910, tuple/insert_ranges.cpp).
void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
// Invented: a second caller, so that the link does not fold the constant arguments into the two bodies above.
unsigned SetTypeAndInsert(Tuple *where, Tuple *list, Tuple *tail, TyBaseType base, unsigned short size, TyFEAlign align)
{
    Tuple::InsertListAfter(where, list, tail);
    return TupleType(base, size, align).bits;
}
// @ 0x101abf60 forced 0,2,3/1; frame align pad
Tuple *RdrStrParam(tagFUNC *func, Tuple *t, unsigned long size, tagNODE *node)
{
    unsigned char align = node->flags & 0x2000 ? node->align : 0;
    tagSYMBOL *sym = newnametab(func->symtab, 6, size, 1, MP_0, 4, 0, align);
    Tuple *addr = Tuple::MakeUserAddr(sym);
    ((AddrSym *)addr->sym)->symbol->field_3f |= 0x80;
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, addr, Tuple::InsertListAfter, t->prev);
    Tuple::InsertAfterLeaf(t, t->src, Tuple::Copy(tmp->dst, MP_0));
    t->dst->type = g_103ea4b0;
    TupleType type(TyBase6, size < 0x1000 ? size : 0, TyAlignDefault);
    Tuple *indir = Tuple::MakeIndir(0x4fe, type, 0, 0, Tuple::Copy(t->dst, MP_0), 0, 0, ((AddrSym *)addr->sym)->align);
    Tuple::InsertListAfter(t, indir, 0);
    return indir;
}
