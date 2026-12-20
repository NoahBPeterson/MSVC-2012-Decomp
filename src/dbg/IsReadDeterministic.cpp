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

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class MTDependencyGraph {
public:
    char field_0[8];
    bool field_8;
};
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern __declspec(thread) ThreadState8 tls_8;
extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) ReadEntry *tls_858[0x400];

class BottomUpInformation {
public:
    static bool IsReadDeterministic(tagSYMBOL *sym);
};

// @ 0x1010bde0 open 60% regalloc: original keeps sym in esi and a shared zero in ecx, ends with test/setne; its hash-chain loop is laid out of line
bool BottomUpInformation::IsReadDeterministic(tagSYMBOL *sym)
{
    ThreadState8 *t = &tls_8;
    if (t && t->field_6e4 != 0) {
        if (!g_MTDependencyGraph.value->field_8 || !(tls_dd24->flags & 0x400000)) {
            ReadEntry *e = tls_858[sym->field_28 & 0x3ff];
            while (e && e->symbol != sym)
                e = e->next;
            if (e) {
                unsigned deterministic = e->deterministic;
                return deterministic != 0;
            }
        }
    }
    return true;
}
