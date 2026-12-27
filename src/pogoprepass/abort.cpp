// Aborting a prepass function: unlink its last node and mark it invalid.
class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    int value;
};

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa260;

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    int *pgd;
};
#pragma pack(pop)

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;
};

struct tagFUNC {
    tagSYMBOL *sym;
};

void __fastcall PogoPrepDeleteLayoutArcs(tagCALLGRAPHNODE *node);

// @ 0x10217520 exact
void __fastcall PogoPrepAbort(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->sym->node;
    if (node->pgd[0x68 / 4] != 0) {
        unsigned count = --PogoPrepNodeCount.value;
        ((unsigned long *)((void *)g_103fa260.value))[count] = 0;
    }
    // The node is marked invalid whether or not it was still linked.
    node->pgd[0x68 / 4] = -1;
    PogoPrepDeleteLayoutArcs(node);
}
