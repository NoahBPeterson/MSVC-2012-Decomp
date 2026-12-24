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
    unsigned attributes;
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

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    char field_8[0xc];
    tagCGCALL *rawCalls;
    char field_18[0xe4];
    unsigned referenced : 1;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> UserProbe_Flag;
// In the standalone LTCG link this state begins at +0x60.
struct ThreadState {
    char field_60[0x1073c - 0x60];
    int pogoFlag;
};
extern __declspec(thread) ThreadState tls_60;
int CgPropagateReferenced(tagCALLGRAPHNODE *);
tagSYMBOL *symlook(unsigned long, tagMOD *);
int InlCanInlineDllImport(tagSYMBOL *, int);
char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);

// @ 0x10195f40 open 76% layout: the probe check, import guard and profile diagnostic stay in the main body
void CgRemoveUnreachable()
{
    int changed;
    do {
        changed = 0;
        for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next) {
            tagSYMBOL *e = n->symbol;
            if (UserProbe_Flag.value && (e->probeFlags & 8))
                e->flags |= 0x2000;
            if (e->flags & 0x2000)
                n->referenced = 1;
            if (n->referenced)
                changed |= CgPropagateReferenced(n);
        }
    } while (changed);

    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next) {
        tagSYMBOL *e = n->symbol;
        if (n->referenced)
            continue;

        if (!(e->attributes & 0x400) || InlCanInlineDllImport(e, 0)) {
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
        if (tls_60.pogoFlag) {
            e->profileFlags |= 0x100;
            PogoPrint(0x86, "INF:\t%s not allowed to be inlined (globally unreferenced)\n",
                      und_name_aux(e, 0, 1));
        }
    }
}
