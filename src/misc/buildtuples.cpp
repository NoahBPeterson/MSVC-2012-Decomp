// Making tuples: the one that holds a vector constant, and a copy of a tuple's source.
#include "tuple.h"

// The symbol as this code reads it. The offsets are those of src/include/internal.h, which has no members for the
// flag bytes; they are the bytes 1 to 3 of field_8.
struct tagSYM {
    int field_0;
    int field_4;
    union {
        int field_8;
        struct {
            unsigned char byte_8;
            unsigned char flags;          // 9: bit 2 is set on the symbol of a vector constant
            unsigned char field_a;
            unsigned char field_b;
        };
    };
    tagSYM *field_c;
    tagSYM *field_10;
    tagSYM *field_14;
    Tuple *field_18;                      // heads a list of tuples
};

struct tagSYMBOL;

tagSYMBOL *MscMakeVectorFeSym(unsigned char *bytes, TupleType type);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
Tuple *SduReplicateDeftree(Tuple *def, Tuple *src, Tuple **first, Tuple **last);

// Make the tuple of the vector constant whose bytes are given, with its type: the front-end symbol comes
// first, then the compiler's symbol for it, with bit 2 of its flags set.
// @ 0x10150900 open 90% frame: the original reserves a 4-byte stack slot it never uses (push ecx after the prologue, pop ecx before the end); a named copy of the type does not make the build reserve one
Tuple *MscMakeVectorConstTuple(TupleType type, unsigned char *bytes)
{
    tagSYM *sym = SymMakeUserVar(MscMakeVectorFeSym(bytes, type));
    sym->flags |= 4;
    return Tuple::MakeSym(0x4fd, type, sym);
}

extern __declspec(thread) unsigned char tls_f5d5;     // what sets it is not known
bool VECT_IsAddressInstruction(Tuple *t);

// 1 for the kinds 0x16 and 0x19; 0 for an operand; and for an instruction, 1 while tls_f5d5 is set and
// it is an address instruction.
// @ 0x1004e6c0 forced 0,1,2,4,3,6,7,5
bool MscQuestionSkipDuringWalk(Tuple *t)
{
    if (t->kind == 0x19 || t->kind == 0x16)
        return 1;
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    if (tls_f5d5 && VECT_IsAddressInstruction(t))
        return 1;
    return 0;
}

// Replicate the definition tree of t's symbol (the C++ case of a source used more than once): the copy comes
// before the destination tuple of the symbol's list, and what the replication puts out first is linked in
// behind where's own list. Returns the root of the copy.
// @ 0x101adef0 exact
Tuple *MscCxxReplicateSrc(Tuple *t, Tuple *where)
{
    Tuple *first, *last;
    Tuple *src = t->sym->field_18;
    Tuple *def = src->dst;
    Tuple *copy = SduReplicateDeftree(def, src, &first, &last);
    Tuple::InsertListAfter(where->ud_link, first, 0);
    return copy;
}
