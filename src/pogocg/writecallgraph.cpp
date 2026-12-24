extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Writes the POGO call graph, virtual call targets, and inline savings to the PGD database.
struct tagMOD {
    char pad_00[0x04];
    void *field_04;            // 0x04
    char pad_08[0x2e8];
    unsigned long id_2f0;      // 0x2f0
};

#pragma pack(push, 1)
struct tagFOLDEDCMP {
    char pad_00[0x07];
    unsigned long id_07;       // 0x07
    unsigned long val_0b;      // 0x0b
};

struct tagSYMBOL {
    char pad_00[0x04];
    const char *name_04;       // 0x04
    tagMOD *mod_08;            // 0x08
    char pad_0c[0x14];
    unsigned int flags_20;     // 0x20
    char pad_24[0x04];
    unsigned int field_28;     // 0x28
    char pad_2c[0x0f];
    unsigned int pad_3b : 5;   // 0x3b
    unsigned int kind_3b : 4;
    unsigned int rest_3b : 23;
    char pad_3f[0x1d];
    unsigned int flags_5c;     // 0x5c
    char pad_60[0x2e];
    unsigned int field_8e;     // 0x8e
    char pad_92[0x1c];
    unsigned int flags_ae;     // 0xae
};

struct tagINLSAVINGS {
    unsigned long base_00;     // 0x00
    unsigned long numCmp_04;   // 0x04
    char pad_08[0x08];
    unsigned long s10;         // 0x10
    unsigned long s14;         // 0x14
    unsigned long s18;         // 0x18
    unsigned long s1c;         // 0x1c
    unsigned long s20;         // 0x20
    tagFOLDEDCMP *cmps_24[1];  // 0x24
};

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next; // 0x00
    tagINLSAVINGS *savings_04;  // 0x04
    int id_08;                  // 0x08
    unsigned short line_0c;     // 0x0c
};

struct tagCALLGRAPHNODE;

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;         // 0x00
    char pad_04[0x08];
    tagCALLGRAPHNODE *target_0c;    // 0x0c
    tagCALLGRAPHCALLSITE *sites_10; // 0x10
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;    // 0x00
    tagSYMBOL *sym_04;         // 0x04
    tagSYMBOL *alias_08;       // 0x08
    tagCALLGRAPHEDGE *edges_0c;// 0x0c
    char pad_10[0xb7];
    unsigned int field_c7;     // 0xc7
    unsigned int field_cb;     // 0xcb
    char pad_cf[0x04];
    unsigned int field_d3;     // 0xd3
    unsigned int field_d7;     // 0xd7
    char pad_db[0x08];
    unsigned int id_e3;        // 0xe3
    char pad_e7[0x15];
    unsigned int flags_fc;     // 0xfc
};
#pragma pack(pop)

struct initil {
    char pad_00[0x04];
    initil *next_04;           // 0x04
    char pad_08[0x08];
    unsigned int field_10;     // 0x10
};

enum INIT_TYPE {
    INIT_TYPE_0 = 0,
    INIT_TYPE_2 = 2
};

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

extern "C" {
__declspec(dllimport) void __stdcall PogoDbSetLogicalModule(unsigned long id);
__declspec(dllimport) void __stdcall PogoDbWriteCallGraphStart(unsigned int count);
__declspec(dllimport) unsigned long __stdcall PogoDbLookupFunctionRef(const char *name, unsigned int a2, unsigned int flags);
__declspec(dllimport) void __stdcall PogoDbWriteVCallTarget(unsigned long ref);
__declspec(dllimport) void __stdcall PogoDbWriteCallGraphNode(unsigned long ref, unsigned int flags, unsigned int c7, unsigned int cb, int numCallees, unsigned int d3, unsigned int d7);
__declspec(dllimport) void __stdcall PogoDbWriteCallGraphCallee(unsigned int targetId, unsigned int line, int id, unsigned int zero);
__declspec(dllimport) void __stdcall PogoDbWriteCallGraphCalleeInlineSavings(unsigned long base, unsigned long numCmp);
__declspec(dllimport) void __stdcall PogoDbWriteCallGraphCalleeFoldedCmp(unsigned long id, unsigned long val);
__declspec(dllimport) void __stdcall PogoDbWriteExtraInlSavingsStart(unsigned int nodeId);
__declspec(dllimport) void __stdcall PogoDbWriteExtraInlSavings(unsigned int targetId, unsigned short s10, unsigned short s14, unsigned short s18, unsigned short s1c, unsigned short s20);
__declspec(dllimport) void __stdcall PogoDbWriteExtraInlSavingsEnd();
__declspec(dllimport) void __stdcall PogoDbWriteCallGraphEnd();
}

tagSYMBOL *__fastcall ModFindL2GlobDefSymByName(char *name);
initil *__fastcall new_init(INIT_TYPE type);
initil **__fastcall InitCreateSymbolicSubrec(initil **pp, tagSYMBOL *sym, long off, char size, INIT_TYPE type);
int __fastcall PogoAlwaysInline(tagSYMBOL *sym);
initil *__fastcall put_init(initil *init, tagSYMBOL *sym);
int __fastcall to_be_emitted(tagSYMBOL *sym);

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) void *tls_854;
extern __declspec(thread) int tls_eaf0;
extern __declspec(thread) int tls_eb44;
extern __declspec(thread) int tls_eb48;
extern __declspec(thread) int tls_eb4c;
extern __declspec(thread) int tls_eb60;

static __forceinline bool IsInline(tagSYMBOL *sym, unsigned kind)
{
    unsigned symFlags = sym->flags_ae;
    __assume(sym != 0);
    return (symFlags & 0x60) == kind;
}
static __forceinline unsigned int KindOf(tagSYMBOL *sym)
{
    unsigned int kind = sym->kind_3b;
    __assume(sym != 0);
    return kind;
}

// @ 0x10209c70 forced frame align pad; reg _node$1 edi; reg _flags$1 ebx; reg _nodeFlags$1 ebx; reg _e$1#1 esi; reg _e$1#2 ebx; reg _csym$1#1 edi; reg t797 ebx; prio _cs$1 last; prio _i$1 last; order 8 3 < 2
void __fastcall PogoCgWriteCallGraph()
{
    int extraOpen = 0;
    tagSYMBOL *vcallSym = ModFindL2GlobDefSymByName("__PogoVCallTable");
    if (!vcallSym)
        return;

    initil *init = new_init(INIT_TYPE_0);
    init->field_10 = vcallSym->field_28;
    initil **pp = &init->next_04;

    unsigned int count = 0;
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next) {
        tagSYMBOL *sym = n->sym_04;
        if ((sym->flags_5c & 2) && !(sym->flags_ae & 0x80)) {
            n->id_e3 = count++;
        }
    }

    PogoDbWriteCallGraphStart(count);

    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        tagSYMBOL *sym = node->sym_04;
        unsigned int flags = 0;
        if (!(sym->flags_5c & 2))
            continue;
        if ((sym->flags_ae & 0x80) && (sym->flags_ae & 0x60) != 0x20)
            continue;

        if (Ltcg.value) {
            tagMOD *mod = sym->mod_08;
            tls_850 = mod;
            tls_854 = mod->field_04;
            _ReadWriteBarrier();                    // the original reads the thread's module again here
            PogoDbSetLogicalModule(tls_850->id_2f0);
        }

        if (node->alias_08)
            sym = node->alias_08;

        if (node->flags_fc & 0x800) {
            flags = 0x40000000;
        } else if (KindOf(sym) == 3) {
            flags = 0x80000000;
        }

        unsigned long ref = PogoDbLookupFunctionRef(sym->name_04, 1, flags);
        if (sym->flags_20 & 0x2000) {
            PogoDbWriteVCallTarget(ref);
            pp = InitCreateSymbolicSubrec(pp, sym, 0, 8, INIT_TYPE_2);
        }

        if (node->sym_04->flags_ae & 0x80)
            continue;

        unsigned int nodeFlags = 0;
        if (node->flags_fc & 0x1000)
            nodeFlags |= 1;
        if (IsInline(sym, 0x40))
            nodeFlags |= 2;
        else if (IsInline(sym, 0x20))
            nodeFlags |= 4;

        int numCallees = 0;
        for (tagCALLGRAPHEDGE *e = node->edges_0c; e; e = e->next) {
            tagSYMBOL *csym = e->target_0c->sym_04;
            for (tagCALLGRAPHCALLSITE *cs = e->sites_10; cs; cs = cs->next) {
                if (cs->id_08 != -1 || ((csym->flags_ae & 0x60) == 0x20 && !PogoAlwaysInline(csym)))
                    numCallees++;
            }
        }

        PogoDbWriteCallGraphNode(ref, nodeFlags, node->field_c7, node->field_cb, numCallees, node->field_d3, node->field_d7);

        for (tagCALLGRAPHEDGE *e = node->edges_0c; e; e = e->next) {
            tagSYMBOL *csym = e->target_0c->sym_04;
            for (tagCALLGRAPHCALLSITE *cs = e->sites_10; cs; cs = cs->next) {
                if (cs->id_08 == -1 && ((csym->flags_ae & 0x60) != 0x20 || PogoAlwaysInline(csym)))
                    continue;
                PogoDbWriteCallGraphCallee(e->target_0c->id_e3, cs->line_0c, cs->id_08, 0);
                tagINLSAVINGS *sav = cs->savings_04;
                if (sav) {
                    if (sav->base_00) {
                        PogoDbWriteCallGraphCalleeInlineSavings(sav->base_00, sav->numCmp_04);
                        for (unsigned long i = 0; i < sav->numCmp_04; i++) {
                            tagFOLDEDCMP *fc = sav->cmps_24[i];
                            PogoDbWriteCallGraphCalleeFoldedCmp(fc->id_07, fc->val_0b);
                        }
                    } else {
                        PogoDbWriteCallGraphCalleeInlineSavings(0, 0);
                    }

                    tagSYMBOL *tsym = e->target_0c->sym_04;
                    if (tsym->field_8e == 1 && !(tsym->flags_20 & 0x2000)) {
                        if ((sav->s10 && tls_eaf0)
                            || (sav->s14 && tls_eb4c)
                            || (sav->s18 && tls_eb48)
                            || (sav->s1c && tls_eb44)
                            || (sav->s20 && tls_eb60)) {
                            if (!extraOpen) {
                                PogoDbWriteExtraInlSavingsStart(node->id_e3);
                                extraOpen = 1;
                            }
                            PogoDbWriteExtraInlSavings(
                                e->target_0c->id_e3,
                                (unsigned short)sav->s10,
                                (unsigned short)sav->s14,
                                (unsigned short)sav->s18,
                                (unsigned short)sav->s1c,
                                (unsigned short)sav->s20);
                        }
                    }
                } else {
                    PogoDbWriteCallGraphCalleeInlineSavings(0, 0);
                }
            }
        }

        if (extraOpen) {
            PogoDbWriteExtraInlSavingsEnd();
            extraOpen = 0;
        }
    }

    tagMOD *saved = tls_850;
    tls_850 = vcallSym->mod_08;
    put_init(init, vcallSym);
    to_be_emitted(vcallSym);
    tls_850 = saved;
    PogoDbWriteCallGraphEnd();
}
