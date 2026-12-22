// build: ltcg
// Drops the exception marks of regions that need none, then removes the instructions and labels of dead regions.
struct tagSYM {
    char field_0[0x2c];
    int field_2c;
};
struct tagREGION {
    int field_0;
    int kind;
    char field_8[0x1c];
    tagSYM *field_24;
    char field_28[0x34];
    unsigned flags;
};
struct tagREGIONLIST {
    tagREGION *region;
    tagREGIONLIST *next;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    char field_10[8];
    Tuple *prev;
    tagREGION *region;
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveLabel(Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct tagBLOCKS {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;
    char field_c[0x24];
    tagREGIONLIST *regions;
};
struct RgnTls {
    char field_0[0x10734];
    int mode;
};
struct ThreadState {
    int field_0[2];
    RgnTls rgn;
};
__declspec(thread) ThreadState tls_0;
int RgnMdIsExcept1(tagREGION *);
// Remove ignores its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}
// @ 0x10187900 forced 0,1,2,6,7,8,9,11,12,16,17,10~/3,4,5,13,15,14; frame align pad
void RgnMdOptimize(tagFUNC *func)
{
    RgnTls *state = &tls_0.rgn;
    __assume(state != 0);
    if (state->mode == 1)
        return;
    for (tagREGIONLIST *l = func->regions; l; l = l->next) {
        tagREGION *region = l->region;
        if (region->kind == 6) {
            unsigned flags = region->flags;
            if ((flags & 1) && RgnMdIsExcept1(region)) {
                region->flags = flags & ~1;
                region->field_24->field_2c = 0;
            }
        }
    }
    Tuple *end = func->blocks->last->last;
    Tuple *t = func->blocks->first->first->next;
    while (t != end) {
        Tuple *next = t->next;
        if (((t->flags & 1) || t->kind == 0x1a) && t->region && !(t->region->flags & 1)) {
            if (t->kind != 0x1a)
                Tuple::Remove(t, 0);
            else
                Tuple::RemoveLabel(t);
        }
        t = next;
    }
}
