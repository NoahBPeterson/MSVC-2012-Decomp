// @ 0x100798c0 forced 0,1,3,31,2,4,7,5,8,9,10,11,12,13,14,16,17,21,22,23,24,25,29,30,15,26,18,19,6/20,27,28; reg _where$1 ebx; prio _where$1 first; frame align pad
// WpaGenConstGlobInfoUse(tagFUNC *): at the top of a function, assign the constants the WPA
// pass proved its read globals hold. Shape from the 2005 source (c2/wpautl.c); helper names
// and offsets from the 2012 listing.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagCONSTGLOBINFO;
struct s_realt;



struct tagCALLGRAPHNODE {
    char field_0[0x28];
    void *constParams;                  // 0x28
    tagCONSTGLOBINFO *constGlobals;      // 0x2c
};

struct tagFUNC {
    tagSYMBOL *entry;                   // 0x00
    char field_4[4];                    // 0x04
    tagBLOCK **blocks;                  // 0x08
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
};

struct tagSYM {
    TupleType type;                     // 0x00
    int field_4;                        // 0x04
    char field_8[3];                    // 0x08
    unsigned char fl7;                  // 0x0b
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char cls;                  // 0x34
    char field_35[6];
    unsigned long attr;                 // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;             // 0x58

    __forceinline unsigned Class() const { unsigned c = cls; __assume(c <= 0xff); return c; }
};
#pragma pack(pop)

struct WPACONSTINFO {
    unsigned char kind;                 // 0x00
    char pad_1[7];
    union {                             // 0x08
        __int64 ival;
        unsigned *fval;
        tagSYMBOL *ssr;
    } v;
};

struct tagCONSTGLOBINFO {
    tagSYMBOL *ssr;                     // 0x00
    int field_4;                        // 0x04
    WPACONSTINFO info;                  // 0x08
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; operator T() const { return value; } };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

Tuple *__fastcall WpaGenConstGlobAssume(Tuple *instr, Tuple *value, TupleType type);

void __fastcall WpaGenConstGlobInfoUse(tagFUNC *f)
{
    tagCALLGRAPHNODE *cg = f->entry->entry;
    tagCONSTGLOBINFO *tab = cg ? cg->constGlobals : 0;
    if (tab == 0)
        return;
    Tuple *where;
    Tuple *from = Tuple::FindNext((*f->blocks)->first, 0x17);
    for (;;) {
        where = Tuple::FindNext(from, 0x16);
        if (!where || where->opcode == 0x598)
            break;
        from = where;
    }
    for (unsigned char i = 0; tab[i].ssr != 0; i++) {
        tagSYMBOL *ssr = tab[i].ssr;
        Tuple *dst = Tuple::MakeUserVar(ssr);
        if (NoCodeGenPass != 0 && ssr->Class() == 1) {
            unsigned bt = ssr->attr & 0x1f;
            if (bt == 3 || bt == 4 || bt == 0xc)
                dst->sym->fl7 |= 0x20;
        }
        TupleType ty = dst->sym->type;
        TupleType wanted = ty;          // the one whose address is taken
        Tuple *val;
        switch (tab[i].info.kind) {
        case 0:
            continue;
        case 1:
            val = Tuple::MakeIntConst(ty, tab[i].info.v.ival);
            break;
        case 2:
            val = Tuple::MakeFloatConst(ty, (s_realt *)tab[i].info.v.fval);
            break;
        case 3:
            val = Tuple::MakeUserAddr(tab[i].info.v.ssr);
            break;
        default:
            val = Tuple::MakeUserAddr(tab[i].info.v.ssr);
            break;
        }
        if (val == 0)
            continue;
        if (TupleType::EquivType(wanted, val->type)) {
            if (NoCodeGenPass != 0)
                Tuple::MakeUnary(0x510, ty, dst, val, Tuple::InsertAfter, where);
            else
                Tuple::InsertAfter(where, WpaGenConstGlobAssume(dst, val, ty));
        } else if (NoCodeGenPass != 0) {
            Tuple *cv = Tuple::MakeTmpUnary(0x514, ty, val, Tuple::InsertAfter, where);
            Tuple::MakeUnary(0x510, ty, dst, cv->dst, Tuple::InsertAfter, cv);
        }
    }
}
