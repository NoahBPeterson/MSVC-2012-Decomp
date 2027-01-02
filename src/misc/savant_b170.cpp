// build: ltcg /Ob1 /EHs-c- /Zc:wchar_t-
// misc.obj: the float constant interning.
#include "fesymbol.h"
#include <string.h>
#include "real_constant.h"
#include "tuple.h"
#include "symbol.h"

static __forceinline unsigned short TupleSize(const Tuple *t)
{
    return (unsigned short)(t->type.bits & 0xfff);
}

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

#pragma pack(push, 1)

// A symbolic initializer record: the value of a constant starts at 0xe.
struct initil {
    int kind;                // 0x00
    initil *subrecord;       // 0x04
    int field_8;             // 0x08
    union {
        struct {
            int field_c;     // 0x0c: the outer record's key
            unsigned long value; // 0x10
        };
        struct {
            unsigned short size; // 0x0c
            s_realt real;    // 0x0e
            int count;       // 0x1a
        };
    };
};
#pragma pack(pop)

tagSYM *__fastcall MscFindFloatConst(s_realt *value, int size);
unsigned short __fastcall InterlockedSaturatedAdd16(volatile unsigned short *counter, unsigned short increment);
struct tagSYMTAB;
enum tagMEMPOOL { MPOOL_4 = 4 };
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *buf, unsigned int size, const char *fmt, ...);
tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, unsigned kind, long size,
                                        unsigned short type, tagMEMPOOL pool, int storage,
                                        unsigned long flags, unsigned char alignment, int insert, int);
void MscAddFloatConstSsr(s_realt *value, tagSYMBOL *symbol, int size, long);
enum INIT_TYPE { INIT_KEY = 0, INIT_REAL = 1 };
initil *__fastcall new_init(INIT_TYPE type);
initil *__fastcall put_init(initil *init, tagSYMBOL *sym);
enum PutSymFlags { PUTSYM_1 = 1 };
tagSYMBOL *__fastcall putsym(tagSYMTAB *tab, tagSYMBOL *sym, PutSymFlags flags);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
void __cdecl warning(unsigned level, int code, ...);
void __fastcall assert(const unsigned short *expr, int line);
void MscRoundFloatToSize(Tuple *t);
// The conversion of fmath.obj: the link lets it take its arguments in registers.
extern "C" int __cdecl _FMcheck(double *, short, int);
extern "C" __declspec(noinline) int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
extern tagSYMTAB Symtab0;

// The bits of a constant as they are stored; the size of a long double's slot.
union FloatBits {
    double d;
    float f;
    unsigned words[4];
};

// @ 0x100f4f70 forced 0,1,12,2,3,11,4,5,6,10/7,8,9; frame align pad; conv ?MscAddFloatConstSsr@@YIXPAUs_realt@@PAUtagSYMBOL@@HJ@Z dead=3
tagSYM *__fastcall MscFloatConst(Tuple *t, bool b)
{
    FloatBits value;
    MscRoundFloatToSize(t);
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    tagSYM *sym = MscFindFloatConst((s_realt *)&t->real, TupleSize(t));
    if (sym) {
        InterlockedSaturatedAdd16(&sym->base->symbol->priority, 1);
    } else {
        unsigned len = TupleSize(t) * 2 + 9;
        char *buf = getmem(5, len);
        int size = TupleSize(t);
        if (size == 8) {
            value.d = ((s_realt *)&t->real)->value;
            sprintf_s(buf, len, "__real@%.8x%.8x", value.words[1], value.words[0]);
        } else {
            if (size == 4) {
                if (_FMrt_r4((s_realt *)&t->real, &value.f) && b)
                    warning(2, 0x2f4);
            } else {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1ba6);
                if (b)
                    warning(2, 0x2f4);
            }
            sprintf_s(buf, len, "__real@%.8x", value.words[0]);
        }
        tagSYMBOL *symbol = newnametabwithname(buf, &Symtab0, 5, TupleSize(t), 4, MPOOL_4, 1, 0x1a0, 0, 0, 1);
        symbol->flags &= ~0x2000;
        MscAddFloatConstSsr((s_realt *)&t->real, symbol, TupleSize(t), (long)buf);
        initil *init = new_init(INIT_KEY);
        unsigned long key = symbol->field_28_int;
        init->field_c = 0;
        init->value = key;
        init->subrecord = new_init(INIT_REAL);
        init->subrecord->count = 1;
        init->subrecord->field_8 = 5;
        init->subrecord->size = (unsigned short)TupleSize(t);
        memcpy(&init->subrecord->real, &value, TupleSize(t));
        put_init(init, symbol);
        sym = SymMakeUserVar(putsym(&Symtab0, symbol, PUTSYM_1));
    }
    lock->Release();
    return SymMakeEquiv(sym, t->type, TupleSize(t), 0);
}
