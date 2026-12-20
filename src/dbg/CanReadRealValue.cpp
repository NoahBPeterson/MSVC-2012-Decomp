// build: /Oi /EHs-c-
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[4];
    unsigned field_28;
};

struct ReadEntry {
    ReadEntry *next;
    tagSYMBOL *symbol;
    unsigned field_8;
    unsigned char : 1;
    unsigned char deterministic : 1;
};

struct ThreadState8 {
    char field_0[0x6e4];
    unsigned field_6e4;
};

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class MTDependencyGraph {
public:
    char field_0[8];
    bool field_8;
};
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern __declspec(thread) int tls_dd00;
extern __declspec(thread) ThreadState8 tls_8;
extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) ReadEntry *tls_858[0x400];

class BottomUpInformation {
    int field_0;
    bool CanReadRealValue();
};

// @ 0x1010ae90 open 76% schedule: original tests the extracted bit (movzx/shr/and then je, shared mov al,1) where ours folds to test byte,2 or setne; its hash-chain loop is also laid out of line (profile)
bool BottomUpInformation::CanReadRealValue()
{
    if (CGnodes.value == 0 || tls_dd00 != 0)
        return false;
    // the owning symbol is stored 0x4c bytes before this object
    tagSYMBOL *sym = *(tagSYMBOL **)((char *)this - 0x4c);
    ThreadState8 *t = &tls_8;
    if (t && t->field_6e4 != 0) {
        if (!g_MTDependencyGraph.value->field_8 || !(tls_dd24->flags & 0x400000)) {
            ReadEntry *e = tls_858[sym->field_28 & 0x3ff];
            while (e && e->symbol != sym)
                e = e->next;
            if (!e)
                return false;
            unsigned deterministic = e->deterministic;
            return deterministic != 0;
        }
    }
    return true;
}
