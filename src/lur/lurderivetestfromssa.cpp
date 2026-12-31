// Gives the loop test that a leaf's static single assignment link leads to, if it is one.
#include "symbol.h"
#include "tuple.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
// Whether the leaf is a register or a local variable nobody else can change.
static __forceinline bool HasSsaLink(Tuple *leaf)
{
    if (NoCodeGenPass.value) {
        if (leaf->kind == 1)
            return true;
        return leaf->kind == 2 && (((unsigned char *)leaf->sym)[0x44] & 4);
    }
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    if (sym->owner->field_10)
        return false;
    if (sym->kind != 3 && sym->kind != 4 && sym->kind != 5 && sym->kind != 6)
        return false;
    return !(sym->flags & 2) || !(sym->field_a & 0x80);
}
// @ 0x10087300 forced 0,5,14,15~,4,17,16/1,2,3,6,7,8,9,10,11,12,13
Tuple *LurDeriveTestFromSsa(Tuple *t)
{
    Tuple *leaf = t->src->next;
    if (HasSsaLink(leaf) && leaf->prev) {
        Tuple *def = leaf->prev->prev;
        if (def->opcode == 0x53d)
            return def;
    }
    return 0;
}

