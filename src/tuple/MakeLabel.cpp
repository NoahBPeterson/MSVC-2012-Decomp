// Tuple::MakeLabel: a label tuple taken from the thread's free list of 0x40-byte tuples, or allocated.
#include <string.h>

class LabelTuple;
#pragma pack(push, 1)                           // the label pointer sits at the odd offset 0x37
struct tagSYMBOL {
    char field_0[0x37];
    LabelTuple *label;                          // the label tuple that stands for this symbol
};
#pragma pack(pop)
enum { TUPLE_FREE_SIZE = 0x40, KIND_LABEL = 0x1a };

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakeLabel(tagSYMBOL *);
};
char *__fastcall getmem(unsigned pool, unsigned size);
struct ThreadData { char pad[0x7fc]; Tuple *tuple_free_list; };  // free list of 0x40-byte tuples
extern __declspec(thread) ThreadData tls_0;

class TypedTuple : public Tuple {
public:
    unsigned type;
    unsigned field_14;
    Tuple *prev;
    unsigned field_1c;
    unsigned short line, field_22;
    TypedTuple(unsigned char k) : Tuple(k) {}
};
class LabelTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24, field_28;
    tagSYMBOL *symbol;
    LabelTuple() : TypedTuple(KIND_LABEL) {}
    static __forceinline void *operator new(unsigned)
    {
        Tuple *mem = tls_0.tuple_free_list;
        if (!mem) {
            mem = (Tuple *)getmem(0, TUPLE_FREE_SIZE);
        } else {
            tls_0.tuple_free_list = mem->next;
            memset(mem, 0, TUPLE_FREE_SIZE);
        }
        mem->field_e |= 1;
        return mem;
    }
};

// @ 0x10113930 open 85% frame: original keeps a 4-byte stack slot (push ecx/pop ecx) and hoists the TLS load; hit-path block is placed last by the profile
Tuple *Tuple::MakeLabel(tagSYMBOL *sym)
{
    LabelTuple *t = new LabelTuple;
    t->opcode = 0x590;
    t->symbol = sym;
    sym->label = t;
    t->line = 0;
    return t;
}
