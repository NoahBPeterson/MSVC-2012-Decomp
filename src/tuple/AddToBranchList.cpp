// Tuple::AddToBranchList: append a branch-list entry (0x1c-byte BranchListTuple, from the thread's free list) to this tuple's list.
#include <string.h>
#pragma intrinsic(memset)

#pragma pack(push, 1)                           // the counter sits at the odd offset 0x3f
struct BranchOwner { char field_0[0x3f]; unsigned count; };
#pragma pack(pop)
char *__fastcall getmem(unsigned pool, unsigned size);

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple *target;
    Tuple *last;                                // 0x14: on the first entry of a list, the last entry
    unsigned field_18, field_1c, field_20, field_24, field_28;
    BranchOwner *owner;                         // 0x2c
    Tuple *list;                                // 0x30: first entry
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *AddToBranchList(Tuple *, Tuple *);
};
struct ThreadData { char pad[0x76c]; Tuple *tuple_free_list; };
extern __declspec(thread) ThreadData tls_0;

class BranchListTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    BranchListTuple() : Tuple(0x1c) {}
    static __forceinline void *operator new(unsigned)
    {
        Tuple *mem = tls_0.tuple_free_list;
        if (!mem) {
            mem = (Tuple *)getmem(0, 0x1c);
        } else {
            tls_0.tuple_free_list = mem->next;
            memset(mem, 0, 0x1c);
        }
        mem->field_e |= 1;
        return mem;
    }
};

// @ 0x10048b60 open 93% layout: profile places the free-list-miss (getmem) and empty-list blocks after the ret; ours keeps them inline, and pop edi is placed later in the original
Tuple *Tuple::AddToBranchList(Tuple *self, Tuple *target)
{
    BranchListTuple *t = new BranchListTuple;
    t->target = target;
    if (!self->list)
        self->list = t;
    else
        self->list->last->next = t;
    self->list->last = t;
    self->owner->count++;
    return t;
}
