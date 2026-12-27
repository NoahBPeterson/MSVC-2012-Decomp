// Creates the two locals that bracket alloca blocks and initializes them at the function's entry.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeUserVar(tagSYMBOL *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
enum tagMEMPOOL { POOL_0 };
struct tagSYMTAB;
struct tagFUNC { char field_0[0x18]; tagSYMTAB *symtab; };
Tuple *FirstInstruction(tagFUNC *);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char, int);
void InsertSecuritySideEffect(tagFUNC *, Tuple *);
// @ 0x101c70e0 forced conv ?InsertSecuritySideEffect@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; reg t275 esi
void InitializeAllocaSymbols(tagFUNC *fn, Tuple **low, Tuple **high)
{
    Tuple *first = FirstInstruction(fn);
    Tuple *var = Tuple::MakeUserVar(newnametabwithname("__$guard_sumalloca", fn->symtab, 2, 8, 1, POOL_0, 1, 0, 0, 1));
    tagSYMTAB *symtab = fn->symtab;
    *high = var;
    *low = Tuple::MakeUserVar(newnametabwithname("__$guard_lastalloca", symtab, 3, 8, 1, POOL_0, 1, 0, 0, 1));
    InsertSecuritySideEffect(fn, Tuple::MakeUnary(0x510, (*low)->type, *low, Tuple::MakeIntConst((*low)->type, 0), Tuple::InsertBefore, first));
    InsertSecuritySideEffect(fn, Tuple::MakeUnary(0x510, (*high)->type, *high, Tuple::MakeIntConst((*high)->type, -8), Tuple::InsertBefore, first));
}
