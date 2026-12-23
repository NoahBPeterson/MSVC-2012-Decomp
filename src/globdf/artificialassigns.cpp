// Assignments the program does not have, which tell the global optimiser what a variable holds (globdf.obj): those of
// exception and argument instructions, and the zero or the initialiser of a constant global.
#include "accessors.h"

struct tagBV;
struct tagBLOCK;
struct tagSYM;
class Tuple;

enum TyBaseType { TY_BASE_SIGNED = 1 };
enum TyFEAlign { TY_FE_ALIGN_DEFAULT = 0 };

struct tagSBVNEXTPOS {
    int field_0[3];
};

class TupleType {
public:
    unsigned bits;                  // bits 0 to 11: the size, 12 to 16: what kind of type it is
    TupleType() {}
    unsigned short Size() const { return *(const unsigned short *)&bits & 0xfff; }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 0x19 the start of a block
    unsigned char field_d[0x25 - 0xd];
    unsigned char isArtificial;     // 0x25
    unsigned char field_26[2];
    tagBLOCK *block;                // 0x28

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct SymInfo {
    unsigned char field_0[0x3f];
    unsigned char bits_3f;          // 0x3f: bits 1 to 3 are the storage class, 6 is zero-initialised
};

struct SymBase {
    void *field_0;
    SymInfo *info;                  // 0x04
};

struct tagSYM {
    TupleType type;                 // 0x00
    void *field_4;
    unsigned char kind;             // 0x08
    unsigned char field_9[3];
    SymBase *base;                  // 0x0c
    unsigned char field_10[0x24 - 0x10];
    int size;                       // 0x24
};

struct CodeList {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
};

struct FuncCode {
    CodeList *list;
};

struct tagFUNC {
    unsigned char field_0[8];
    FuncCode *code;                 // 0x08
};

class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    T value;
};

void GdfInsertArtificialAssign(tagFUNC *func, Tuple *t, tagBLOCK *block);
Tuple *GoptFindCopyInitValue(tagFUNC *func, tagSYM *sym, TupleType type, int flag);
tagSYM *HshEnterAssign(Tuple *t, unsigned char flag);
int MscInitializerOptsAreAllowed(tagFUNC *func);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
void WvmInsertMPtrInit(tagFUNC *func, int flag);

extern const unsigned long SymExtractOpcode[];
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) tagBV *tls_de7c;      // the globals with an initialiser that are read

// The __assume keeps the class a value of its own: without it c2 tests the bits in place.
static __forceinline unsigned StorageClass(tagSYM *sym)
{
    unsigned storage = (sym->base->info->bits_3f >> 1) & 7;
    __assume(storage < 8);
    return storage;
}

// @ 0x10060140 forced 0,3,11,4,6,7,8,10,5,9,12,26,13,25~/1,2,14,15,16,17,18,19,20,21,22,23,24; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg block edi; reg func ebx
void GdfInsertArtificialAssigns(tagFUNC *func)
{
    tagBLOCK *block = 0;
    if (tls_123f4 && FWvmSafe.value)
        WvmInsertMPtrInit(func, 1);
    for (Tuple *t = func->code->list->first; t; t = t->next) {
        if (t->kind == 0x19)
            block = t->block;
        switch (t->opcode) {
        case 0x53d:
        case 0x550:
        case 0x58d:
            GdfInsertArtificialAssign(func, t, block);
            break;
        }
    }
    if (!MscInitializerOptsAreAllowed(func))
        return;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(tls_de7c, &pos); key != -1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        TupleType type = sym->type;
        Tuple *value;
        if (StorageClass(sym) == 6) {
            if (!((1 << ((type.bits >> 12) & 0x1f)) & 0x1e)) {
                int size = sym->size;
                if (size <= 0 || (size & (size - 1)) || (unsigned)size > 8)
                    continue;
                type = TupleType(TY_BASE_SIGNED, sym->type.Size(), TY_FE_ALIGN_DEFAULT);
            }
            value = Tuple::MakeIntConst(type, 0);
        } else {
            value = GoptFindCopyInitValue(func, sym, type, 0);
        }
        if (!value)
            continue;
        Tuple *dst = Tuple::MakeSym(SymExtractOpcode[sym->kind], type, sym);
        Tuple *assign = Tuple::MakeUnary(0x510, type, dst, value, Tuple::InsertAfter, func->code->list->first);
        assign->isArtificial = 1;
        HshEnterAssign(assign, 1);
    }
}
