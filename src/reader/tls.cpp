// The front end's access to a thread-local variable: from its offset in the module's block to its address.
#include "context.h"

struct tagSYMBOL;
struct tagSYM {
    char field_0[9];
    unsigned char flags;                             // +9
};
class TupleType {
public:
    unsigned bits;                                   // bits 0..11: the size in bytes
    int Size() const { return bits & 0xfff; }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[8];
    unsigned operandFlags;                           // +0x1c
    char field_20[4];
    tagSYM *sym;
    char field_28[0xc];
    Tuple *dst;                                      // +0x34

    static void InsertListAfter(Tuple *where, Tuple *list);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned pas, unsigned char);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
};
struct ModuleOptions {
    char field_0[0x398];
    unsigned char field_398;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> GenApplication;
extern TupleType g_103ea4cc;

tagSYMBOL *libname(char *name, unsigned, long, int);
Tuple *MdmGetTlsArrayBase(Tuple **where);
Tuple *RdrAddCvts(Tuple **value, TupleType type, Tuple **where);
Tuple *RdrTopStackDst(tagTUPSTACK *stack, int, TupleType type);

enum { OP_INDIR = 0x4fe, OP_ADD = 0x52c, OP_MUL = 0x52e };

// @ 0x101e2430 exact
void RdrTLSAccess(tagTUPSTACK *stack)
{
    if ((((ModuleOptions *)tlsContext.module)->field_398 & 2) && tlsContext.managed) {
        libname("_tls_index", 2, 4, 1);
        return;
    }
    TupleType type = (const TupleType &)tlsContext.pointerType;
    Tuple *offset = RdrTopStackDst(stack, 0, g_103ea4cc);
    Tuple *where = stack->tail;
    RdrAddCvts(&offset, type, &where);
    Tuple *index = Tuple::MakeUserVar(libname("_tls_index", 2, 4, 1));
    Tuple *slot;
    if (!GenApplication.value) {
        index->operandFlags |= 0x200;
        index->sym->flags |= 4;
        RdrAddCvts(&index, type, &where);
        Tuple *size = Tuple::MakeIntConst(type, type.Size());
        where = Tuple::MakeTmpBinary(OP_MUL, index->type, index, size, Tuple::InsertListAfter, where);
        Tuple *scaled = where->dst;
        Tuple *array = MdmGetTlsArrayBase(&where);
        where = Tuple::MakeTmpBinary(OP_ADD, scaled->type, array, scaled, Tuple::InsertListAfter, where);
        slot = where->dst;
    } else
        slot = MdmGetTlsArrayBase(&where);
    Tuple *block = Tuple::MakeIndir(OP_INDIR, type, 0, 0, slot, 0, 0, 0xff);
    block->operandFlags |= 0x200;
    stack->tail = Tuple::MakeTmpBinary(OP_ADD, block->type, block, offset, Tuple::InsertListAfter, where);
}
