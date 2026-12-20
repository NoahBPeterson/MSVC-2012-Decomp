// Tuple::operator new: a tuple of `size` bytes from the thread's free list for that size, or from getmem.
#include <string.h>

enum tagMEMPOOL { MP_HEAP = 0, MP_OP = 27 };

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags;
    unsigned char in_heap : 1;      // set when the tuple came from the heap pool
    unsigned char field_e_rest : 7;
    unsigned char condition;
private:
    static void *__fastcall operator new(unsigned size, tagMEMPOOL pool);
    void *Finish(unsigned in_heap, tagMEMPOOL pool);
};

char *__fastcall getmem(unsigned pool, unsigned size);
struct ThreadData { char pad[0x6fc]; Tuple *tuple_free_list[1]; };  // free lists of tuples, by size
extern __declspec(thread) ThreadData tls_0;


// @ 0x100db760 open 74% other: original stores the in_heap bit as a non-folded 1 / 0 held in ecx (xor/and/xor merge, no jump on the value); ours folds or tests it again
void *__fastcall Tuple::operator new(unsigned size, tagMEMPOOL pool)
{
    Tuple *mem = tls_0.tuple_free_list[size];
    int v = 0;
    if (mem) {
        tls_0.tuple_free_list[size] = mem->next;
        memset(mem, 0, size);
        v = (pool == MP_HEAP);
        if (v) { mem->in_heap = v; return mem; }
    } else {
        mem = (Tuple *)getmem(pool, size);
    }
    if (pool == MP_OP)
        mem->condition |= 0x80;
    mem->in_heap = v;
    return mem;
}
