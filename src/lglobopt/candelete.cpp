// Deciding whether a tuple may be deleted after global optimisation.

struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[8];
    unsigned char storage;                  // +8
    unsigned char flags_9;
    unsigned char flags_a;
    char field_b;
    tagSYMBOL *symbol;                      // +0xc
    char field_10[0x10];
    unsigned regNumber;                     // +0x20, an index into RegAttrib
    char field_24[0x20];
    unsigned char flags_44;                 // +0x44
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // +4
    unsigned long opcode;                   // +8
    unsigned char kind;                     // +0xc
    unsigned char flags;
    unsigned char field_e, condition;
    unsigned type;                          // +0x10
    int defNumber;                          // +0x14, two flag bits and an index into the table of values
    Tuple *ud_link;
    unsigned operandFlags;                  // +0x1c
    int field_20;
    tagSYM *sym;                            // +0x24
    tagSYM *reg;                            // +0x28
    int field_2c;
    Tuple *src;                             // +0x30
    Tuple *dst;                             // +0x34
};

struct tagVALTABLEENTRY {
    int field_0;
    int count;                              // +4
    Tuple *tuple;                           // +8
};
struct PhysRegs {
    char field_0[0x78];
    tagSYM *field_78, *field_7c, *field_80, *field_84;
};
struct ThreadState {
    char field_8[0xed04];
    tagVALTABLEENTRY *values;               // +0xed0c
};

extern const unsigned long RegAttrib[];
class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    operator T() const { return value; }
private:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) PhysRegs *tls_dccc;

static __forceinline int RegMaskOf(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemMaskOf(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char StorageOf(tagSYM *s) { return *(unsigned char volatile *)&s->storage; }

// The operands whose values the pass follows: registers and the variables nobody else sees.
static __forceinline bool LocalOnly(tagSYM *sym)
{
    return sym->symbol->field_10 == 0
                && (StorageOf(sym) == 4 || StorageOf(sym) == 3 || StorageOf(sym) == 5 || StorageOf(sym) == 6)
                && (!(sym->flags_9 & 2) || !(sym->flags_a & 0x80));
}
static __forceinline bool IsTracked(Tuple *leaf, unsigned char kind)
{
    if (NoCodeGenPass) {
        if (kind == 1)
            return true;
        if (kind == 2 && (leaf->sym->flags_44 & 4))
            return true;
        return false;
    }
    if (kind == 1)
        return true;
    if (kind == 2 && LocalOnly(leaf->sym))
        return true;
    return false;
}
static __forceinline int CountOf(tagVALTABLEENTRY *values, unsigned index) { 
    int count = values[index].count;
    __assume(values != 0);
    return count;
 }

// @ 0x1007c0f0 forced 0,1,2,7~,6,16,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,35,36,37,8,9,10,14,15,11,12,13,33,34/3,4,5,17; cse L19#5 off; cse L7#2 off; cse L7#1 off; reg _t$1 edx
int __fastcall LgoCanDeleteTup(Tuple *t)
{
    int result = 1;
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        unsigned char kind = dst->kind;
        if (!IsTracked(dst, kind))
            { result = 0; break; }
        if (!RegMaskOf(kind) && !MemMaskOf(kind))
            { result = 0; break; }
        if (kind == 1 && dst->reg && dst->reg->storage == 1 && (RegAttrib[dst->reg->regNumber] & 4))
            { result = 0; break; }
        unsigned index = (unsigned)dst->defNumber >> 2;
        if (!index)
            { result = 0; break; }
        if (dst->operandFlags & 0x2100)
            { result = 0; break; }
        if (kind == 1 && dst->reg && dst->reg->storage == 1) {
            tagSYM *reg = dst->reg;
            if (reg == tls_dccc->field_7c || reg == tls_dccc->field_78 || reg == tls_dccc->field_80
                    || reg == tls_dccc->field_84)
                { result = 0; break; }
        }
        ThreadState *state = &tls_8;
        __assume(state != 0);
        if (CountOf(state->values, index))
            { result = 0; break; }
    }
    return result;
}
