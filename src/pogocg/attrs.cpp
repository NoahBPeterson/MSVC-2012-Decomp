// Attribute determination (pogocg.obj).
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
struct PathInfo {
    char field_0[8];
    unsigned start;
};
struct AttributeEdge {
    AttributeEdge *next;
    char field_4[8];
    tagCALLGRAPHNODE *node;
    PathInfo *path;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *sym;
    int field_8;
    AttributeEdge *callees;
    char field_10[0x34];
    unsigned field_44;
    char field_48[0x7f];
    unsigned optStart, instStart, instructions;
    char field_d3[0x14];
    unsigned short flavor;
    char field_e9[0x13];
    unsigned flags;
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct _iobuf;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> g_103fa200;
extern const char *const PogoProbeFlavorNames[];
char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10208210 exact
void __fastcall PogoCgDetermineAttributes()
{
    for (AttributeEdge *edge = g_103fa200.value->callees; edge; edge = edge->next) {
        tagCALLGRAPHNODE *node = edge->node;
        unsigned start = edge->path->start;
        node->optStart = start;
        _ReadWriteBarrier(); // Store the path value before testing the profile mode.
        if (PogoMasterFlag.value == 1) {
            unsigned f = node->flags >> 12 & 1;
            if (!f)
                node->instStart = start;
            node->flavor = (f != 0);
        }
        edge->node->field_44 = 0;
    }
    if (PogoLogFile.value == 0) return;
    tagCALLGRAPHNODE *n = CGnodes.value;
    if (!n) return;
    for (; n; n = n->next) {
        char *name = (char *)und_name_aux(n->sym, 0, 1);
        PogoPrint(0x86, "%s (%d instrs)", name, n->instructions);
        if (n->optStart)
            PogoPrint(0x86, "; Start path val (opt) %u; Start path val (inst) %u", n->optStart, n->instStart);
        if (PogoMasterFlag.value == 1)
            PogoPrint(0x86, "; %s probes", PogoProbeFlavorNames[n->flavor]);
        PogoPrint(0x86, "\n");
    }
}
