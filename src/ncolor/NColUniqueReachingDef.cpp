// The one definition of a lifetime that reaches a point, if there is exactly one.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};
struct tagNCOLLIFETIME {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned point;                                 // 0x14, where the load is
    char pad_18[4];
    unsigned flags;                                 // 0x1c
};
struct NTup {
    char pad_0[8];
    void *field_8;                                  // 0x8
    char pad_c[0x24];
    void *field_30;                                 // 0x30
};

extern __declspec(thread) NTup **tls_f654;          // the tuple at a position

int NColPointReachesPoint(unsigned, unsigned);
int NColInterveningDef(unsigned, unsigned, tagNCOLTUPNUMLIST *);
extern unsigned char __fastcall LeafListsAreEquivalent(void *a, void *b);

static __forceinline void AppendDef(unsigned **cursor, unsigned def)
{
    **cursor = def;
    ++*cursor;
    **cursor = 0;
}

// @ 0x100c9ee0 open 95% regalloc: the original keeps the out pointer in esi for the whole loop and the append cursor in the parameter slot; this build puts the cursor in esi and spills the out pointer, and homes result in the parameter slot
unsigned __fastcall NColUniqueReachingDef(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned *out)
{
    unsigned *base = out;
    int several = 0;
    unsigned point = load->point;
    NTup *firstTup = 0;
    unsigned result = 0;

    if (base)
        *base = 0;
    for (tagNCOLTUPNUMLIST *n = life->defs; n; n = n->next) {
        unsigned def = n->num;
        if (def == point && (load->flags & 1)) {
            // a load at the point itself counts
        } else if (!NColPointReachesPoint(def, point) || NColInterveningDef(def, point, life->defs)) {
            continue;
        }
        if (base) {
            NTup *t = tls_f654[def];
            if (!firstTup) {
                firstTup = t;
            } else {
                if (firstTup->field_8 != t->field_8) {
                    *base = 0;
                    return 0;
                }
                if (!LeafListsAreEquivalent(firstTup->field_30, t->field_30)) {
                    *base = 0;
                    return 0;
                }
            }
            AppendDef(&out, def);
        }
        if (result)
            several = 1;
        else
            result = def;
    }
    if (several)
        return 0;
    return result;
}
