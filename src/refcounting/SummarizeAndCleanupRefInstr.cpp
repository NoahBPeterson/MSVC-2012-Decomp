// build: ltcg /Ob1
// refcounting.obj: RefCounting::SummarizeAndCleanupRefInstr

struct Operand { char field_0[0x24]; struct TypeInfo *type; };
struct TypeInfo { char field_0[0x37]; unsigned char field_37[4]; };  // field_37 holds an unaligned Tuple *

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[0x22];
    Operand *src;
    char field_34[8];
    Tuple *field_3c;

    static void __fastcall Unlink(Tuple *);
    static void __fastcall Free(Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *__fastcall AppendDstSymSet(Tuple *, unsigned);
    static Tuple *__fastcall AppendSrcSymSet(Tuple *, unsigned);
};

int g_sink;
// Stand-in body so the whole-program link knows Unlink leaves ecx alone (the original keeps cur in ecx across it).
__declspec(noinline) void __fastcall Tuple::Unlink(Tuple *t) { g_sink = (int)t; }

class RefCounting {
public:
    static void __fastcall SummarizeAndCleanupRefInstr(Tuple *);
};

// @ 0x10103d70 open 94% layout: same instructions as the original; the profile moves the kind-0x19 unlink block and the MakeBranch block to the end of the function and adds a jmp into the shared Unlink call
void __fastcall RefCounting::SummarizeAndCleanupRefInstr(Tuple *instr)
{
    Tuple *where = instr;
    Tuple *next;
    for (Tuple *cur = instr->field_3c; cur; cur = next) {
        next = cur->next;
        if (cur->kind != 0x19) {
            cur->flags |= 2;
            if (cur->opcode == 0x54e || cur->opcode == 0x54d)
                where = Tuple::MakeBranch(0x54d, 0, *(Tuple **)cur->src->type->field_37, nullptr, nullptr,
                                          Tuple::InsertAfter, where);
        } else {
            if (cur == instr->field_3c)
                instr->field_3c = next;
            Tuple::Unlink(cur);
            Tuple::Free(cur);
        }
    }
    if (instr->opcode == 0x521) {
        Tuple::AppendDstSymSet(instr, 1);
        Tuple::AppendSrcSymSet(instr, 1);
    } else if (instr->opcode == 0x522) {
        Tuple::AppendSrcSymSet(instr, 1);
    }
}
