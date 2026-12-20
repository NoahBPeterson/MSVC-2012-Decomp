// tuple.obj: free a chain of tuples (linked by next). Every tuple of the kinds in the mask below
// gets the field_18 of the first such tuple.
// Local view of the type: only the members this function touches are named.
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    char field_10[8];
    Tuple *field_18;
    unsigned field_1c;                      // 0x8000: the operand links stay
    char field_20[0x10];
    Tuple *dst;                             // 0x30
    Tuple *src;                             // 0x34

    static void Free(Tuple *t);
    static void FreeList(Tuple *list);
};

// @ 0x1007cdc0 open 80% layout: the profile moves the 0x60 clear into a cold block and the compiler emits and where we get test; the unused stack slot and ebp frame are missing
static __forceinline int KindIn(Tuple *t, unsigned mask)
{
    return (1 << t->kind) & mask;
}

static __forceinline bool IsKeyed(Tuple *t)
{
    return KindIn(t, 0xaffff000) && t->kind != 0x1d;
}

void Tuple::FreeList(Tuple *list)
{
    Tuple *saved = 0;
    int have = 0;
    Tuple *t = list;
    Tuple *cur;
    if (t && IsKeyed(t)) {
        saved = t->field_18;
        have++;
    }
    for (cur = t; t; cur = t) {
        if (have && IsKeyed(t))
            t->field_18 = saved;
        t = t->next;
        if (KindIn(cur, 0xffe)) {
            if (KindIn(cur, 0x60)) {
                if (!(cur->field_1c & 0x8000)) {
                    cur->dst = 0;
                    cur->src = 0;
                }
            }
        }
        Free(cur);
    }
}
