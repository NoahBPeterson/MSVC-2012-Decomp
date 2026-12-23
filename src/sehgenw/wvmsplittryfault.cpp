// Splits a try at a fault, re-pointing the tuples between at the new try and repeating for enclosing tries.
struct tagSYM;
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
    unsigned short line;
    short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    struct EhLink *link;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Unlink(Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
};
struct tagFUNC;
struct EhScope { char field_0[0x1c]; Tuple *begin; char field_20[0x14]; tagFUNC *func; Tuple *tryTuple; };
struct EhLink { int field_0; EhScope *scope; int field_8[2]; EhScope *outer; };
Tuple *WvmEhMakeTryForFault(Tuple *);
Tuple *WvmEhMakeFault(tagFUNC *, Tuple *);
int WvmTryEnclosedBy(Tuple *, Tuple *);
// @ 0x10183ea0 forced 0,1,7,2,4,5,6,8,10,3/9
void WvmSplitTryFault(Tuple *at, Tuple *bound, Tuple *fault)
{
    do {
        Tuple *outer = fault->link->outer->tryTuple;
        Tuple *newTry = WvmEhMakeTryForFault((Tuple *)fault->field_2c);
        Tuple *newFault = WvmEhMakeFault(outer->link->scope->func, newTry);
        for (Tuple *p = at->prev; p != fault; p = p->prev) {
            if (p->opcode == 0x58a) {
                p->field_2c = (int)newTry;
                p = p->link->scope->begin;
            }
            if (p->flags & 1)
                p->field_2c = (int)newTry;
        }
        Tuple::InsertBefore(fault, newTry);
        Tuple::Unlink(fault);
        Tuple::InsertBefore(Tuple::FindNextInstr(at), fault);
        Tuple::InsertAfter(Tuple::FindPrevInstr(at), newFault);
        fault = (Tuple *)fault->field_2c;
    } while (fault && !WvmTryEnclosedBy((Tuple *)bound->field_2c, fault));
}
