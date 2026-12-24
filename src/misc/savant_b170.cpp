// build: ltcg /Ob1 /EHs-c- /Zc:wchar_t-
// misc.obj: the float constant interning.
#include <string.h>
#include "real_constant.h"

struct tagSYMBOL;
struct tagSYM;

class TupleType {
public:
    unsigned bits;      // bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    void *block;                // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;
    union {
        s_realt real;           // 0x24
        struct {
            tagSYM *sym;        // 0x24
            int field_28;       // 0x28
            int field_2c;       // 0x2c
        };
    };
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;

    unsigned short Size() const { return (unsigned short)(type.bits & 0xfff); }

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *sym);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, unsigned char cond,
                           void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
};

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

#pragma pack(push, 1)
struct tagSYM {
    int field_0;             // 0x00
    tagSYMBOL *field_4;      // 0x04
    char field_8[4];         // 0x08
    tagSYM *field_c;         // 0x0c
};

struct tagSYMBOL {
    char field_0[4];
    tagSYMBOL *field_4;      // 0x04
    int field_8;             // 0x08
    tagSYMBOL *field_c;      // 0x0c
    char field_10[0x10];
    unsigned field_20;       // 0x20
    char field_24[4];
    int field_28;            // 0x28
    char field_2c[0x31];
    volatile unsigned short priority; // 0x5d
};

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
    tagSYM *sym = MscFindFloatConst(&t->real, t->Size());
    if (sym) {
        InterlockedSaturatedAdd16(&((tagSYMBOL *)sym->field_c->field_4)->priority, 1);
    } else {
        unsigned len = t->Size() * 2 + 9;
        char *buf = getmem(5, len);
        int size = t->Size();
        if (size == 8) {
            value.d = t->real.value;
            sprintf_s(buf, len, "__real@%.8x%.8x", value.words[1], value.words[0]);
        } else {
            if (size == 4) {
                if (_FMrt_r4(&t->real, &value.f) && b)
                    warning(2, 0x2f4);
            } else {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1ba6);
                if (b)
                    warning(2, 0x2f4);
            }
            sprintf_s(buf, len, "__real@%.8x", value.words[0]);
        }
        tagSYMBOL *symbol = newnametabwithname(buf, &Symtab0, 5, t->Size(), 4, MPOOL_4, 1, 0x1a0, 0, 0, 1);
        symbol->field_20 &= ~0x2000;
        MscAddFloatConstSsr(&t->real, symbol, t->Size(), (long)buf);
        initil *init = new_init(INIT_KEY);
        unsigned long key = symbol->field_28;
        init->field_c = 0;
        init->value = key;
        init->subrecord = new_init(INIT_REAL);
        init->subrecord->count = 1;
        init->subrecord->field_8 = 5;
        init->subrecord->size = (unsigned short)t->Size();
        memcpy(&init->subrecord->real, &value, t->Size());
        put_init(init, symbol);
        sym = SymMakeUserVar(putsym(&Symtab0, symbol, PUTSYM_1));
    }
    lock->Release();
    return SymMakeEquiv(sym, t->type, t->Size(), 0);
}
