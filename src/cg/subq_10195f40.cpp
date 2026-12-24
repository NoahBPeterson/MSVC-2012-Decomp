// build: ltcg /Ob1
// Mark reachable functions to a fixed point, then undo the reference
// counts contributed by raw calls from unreachable functions.
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x14];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes_0 : 10;
    unsigned dllImport : 1;
    unsigned attributes_11 : 21;
    unsigned char probeFlags;
    char field_40[0x1c];
    union {
        unsigned instantiationFlags;
        struct {
            unsigned char field_5c;
            unsigned short references;
        } counts;
    };
    char field_60[0x4e];
    unsigned profileFlags;
};
#pragma pack(pop)

struct tagCGCALL {
    tagCGCALL *next;
    union { unsigned long key; tagSYMBOL *symbol; };
    unsigned short count;
    unsigned char resolved : 1;
};

struct tagCALLGRAPHNODE;
struct CallEdge {
    CallEdge *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    int field_8;
    CallEdge *calls;
    int field_10;
    tagCGCALL *rawCalls;
    char field_18[0xe4];
    unsigned referenced : 1;
};

class ValidateNoWorkerWrite;
// Read through its conversion, so the address of the global is taken and stores through pointers may change it.
template<class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> UserProbe_Flag;
// In the standalone LTCG link this state begins at +0x50.
struct ThreadState {
    char field_50[0x1073c - 0x50];
    int pogoFlag;
};
extern __declspec(thread) ThreadState tls_50;
tagSYMBOL *symlook(unsigned long, tagMOD *);
int InlCanInlineDllImport(tagSYMBOL *, int);
char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);

// As in propagatereferenced.cpp: the link sees that it leaves edx alone.
__declspec(noinline) int CgPropagateReferenced(tagCALLGRAPHNODE *node)
{
    int changed = 0;
    for (CallEdge *e = node->calls; e; e = e->next) {
        tagCALLGRAPHNODE *callee = e->callee;
        if (!callee->referenced) {
            changed = 1;
            callee->referenced = 1;
            CgPropagateReferenced(callee);
        }
    }
    return changed;
}

// Accessors with the assertion after the read, which keeps the read and the test apart.
static __forceinline unsigned IsDllImport(tagSYMBOL *sym)
{
    unsigned import = sym->dllImport;
    __assume(sym != 0);
    return import;
}

static __forceinline unsigned ProbeFlags(tagSYMBOL *sym)
{
    unsigned flags = sym->probeFlags;
    __assume(flags < 256);
    return flags;
}

// @ 0x10195f40 forced 0,1,2,5,7,8,9,10,11,26,12,25,6,13,15,22,16,18,19,21,23,20,17,27/3,4,14,24; frame align pad
void CgRemoveUnreachable()
{
    int changed;
    do {
        changed = 0;
        for (tagCALLGRAPHNODE *n = CGnodes; n; n = n->next) {
            tagSYMBOL *e = n->symbol;
            if (UserProbe_Flag && (ProbeFlags(e) & 8))
                e->flags |= 0x2000;
            if (e->flags & 0x2000)
                n->referenced = 1;
            if (n->referenced)
                changed |= CgPropagateReferenced(n);
        }
    } while (changed);

    for (tagCALLGRAPHNODE *n = CGnodes; n; n = n->next) {
        tagSYMBOL *e = n->symbol;
        if (n->referenced)
            continue;

        if (!IsDllImport(e) || InlCanInlineDllImport(e, 0)) {
            for (tagCGCALL *c = n->rawCalls; c; c = c->next) {
                if (!c->resolved) {
                    c->symbol = symlook(c->key, e->module);
                    c->resolved = 1;
                }
                tagSYMBOL *callee = c->symbol;
                if (callee && callee->kind == 1)
                    callee->counts.references -= c->count;
            }
        }
        e->instantiationFlags &= ~0x20u;
        if (tls_50.pogoFlag) {
            e->profileFlags |= 0x100;
            PogoPrint(0x86, "INF:\t%s not allowed to be inlined (globally unreferenced)\n",
                      und_name_aux(e, 0, 1));
        }
    }
}
