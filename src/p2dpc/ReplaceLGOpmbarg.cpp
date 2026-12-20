// PointsToAnalysis::ReplaceLGOpmbarg: rewrites an operand-bound load/store group call into a plain assignment.
#include "tuple.h"

extern const char g_1001b140[];
__declspec(noreturn) void __fastcall assert(const char *file, int line);
int __fastcall sub_10234380(Tuple *t, Tuple *src, Tuple **outDef);
void __fastcall Remove(Tuple *t);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *sym, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeUnary(unsigned long op, Tuple *dst, TupleType type, Tuple *src);

struct tagSYM {
    char pad_00[0x0c];
    struct SymInfo *info;       // 0x0c
    char pad_10[0x08];
    Tuple *sydef;               // 0x18
    char pad_1c[0x08];
    int value;                  // 0x24
};
struct SymInfo {
    char pad_00[0x10];
    int field_10;
};

static inline void UpdateSyDef(Tuple *d, Tuple *r)
{
    tagSYM *sym = d->sym;
    if (((1 << d->kind) & 6) && sym->sydef) {
        if (sym->info->field_10 == 0)
            sym->sydef = r;
        else
            SymSetSyDef(sym, r);
    }
}

class PointsToAnalysis {
    static void __fastcall ReplaceLGOpmbarg(Tuple *t);
};

// @ 0x102367c0 open 93% regalloc: FindDefSym args use lea eax/edx not ecx; the original reloads d->sym for each use and tests the kind with and eax,6, ours keeps sym in esi and uses test dl,6
void __fastcall PointsToAnalysis::ReplaceLGOpmbarg(Tuple *t)
{
    Tuple *outDef;
    Tuple *def = Tuple::FindDefSym(t, t->src->sym, &outDef);
    if (def->opcode == 0x50d) {
        Tuple *arg = def->src;
        if (arg->kind == 3) {
            tagSYM *sym = arg->sym;
            Remove(def);
            outDef = 0;
            int val = sub_10234380(t, t->src->next, &outDef);
            if (outDef)
                Remove(outDef);
            if (sym->value == 0)
                sym->value = val;
            Tuple *dst = t->dst;
            Tuple *addr = MakeDataAddr(0x4fc, sym, Tuple::InsertBefore, t);
            Tuple *r = MakeUnary(0x510, dst, dst->type, addr);
            UpdateSyDef(r->dst, r);
            Remove(t);
        } else {
            assert(g_1001b140, 0x73a);
        }
    } else {
        assert(g_1001b140, 0x739);
    }
}
