// Makes an address-of-data leaf from the recycled node pool.
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);
extern const int Vex_Opcodes[];
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
};
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) unsigned tls_dca0;
extern __declspec(thread) int tls_123f4;
extern unsigned g_103f387c;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[12];
    unsigned short line, field_22;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
};
extern __declspec(thread) Tuple *tls_7ac;
class DataAddrTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;
    unsigned field_28;
    DataAddrTuple() : Tuple(3) {}
};
template<class T> __forceinline T *allocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}
__forceinline unsigned long mappedOpcode(unsigned long op)
{
    if (tls_850->vex && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    return op;
}
// @ 0x10048080 forced 0,2,3,6,7,8,10,11,1/4,5,9
Tuple *Tuple::MakeDataAddr(unsigned long op, tagSYM *sym)
{
    DataAddrTuple *t = allocateTuple<DataAddrTuple>(tls_7ac);
    t->opcode = mappedOpcode(op);
    tagSYMBOL *symbol = sym->symbol;
    if (symbol && symbol->kind == 1 && (symbol->flags & 0x1000) && !tls_123f4)
        t->type.bits = g_103f387c;
    else
        t->type.bits = tls_dca0;
    t->sym = sym;
    return t;
}
