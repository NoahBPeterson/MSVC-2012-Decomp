// Marks the callees of a function as bottom-up safe before it is read.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;      // 0x00
    tagSYMBOL *sym;        // 0x04
};
struct IncomingEdge {
    IncomingEdge *next;    // 0x00
    char field_4[8];
    tagSYMLIST *source;    // 0x0c
};
struct ScheduleInfo {
    char field_0[0xc];
    IncomingEdge *incoming;  // 0x0c
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x28];
    unsigned hash;         // 0x28
    char field_2c[0xf];
    unsigned long flags_3b; // 0x3b
    char field_3f[0x19];
    ScheduleInfo *schedule;  // 0x58
    char field_5c[0x4e];
    tagSYMBOL *thunk;      // 0xaa
    unsigned flags_ae;     // 0xae
    char field_b2[8];
    long indegree;         // 0xba
    tagSYMLIST *deps;      // 0xbe
};
#pragma pack(pop)

char *getmem(unsigned, unsigned);

// The map from a front-end symbol to what the back end knows of it.
struct FESYMMAP {
    struct MapEntry {
        MapEntry *next;        // 0x00
        tagSYMBOL *sym;        // 0x04
        void *beSym;           // 0x08
        union {
            unsigned pasIndex;
            struct {
                unsigned char isExpanding : 1;
                unsigned char isBottomUpSafe : 1;
            };
        };                     // 0x0c
        unsigned char field_10;
        char field_11[3];
        unsigned isVisited : 1;
    };
    MapEntry *buckets[0x400];

    // The body of FESYMMAP::GetEntry in src/p2symtab/map_entry.cpp, inlined into the caller here.
    __forceinline MapEntry *GetEntry(tagSYMBOL *sym, bool insert, bool remove)
    {
        unsigned bucket = sym->hash & 0x3ff;
        MapEntry *entry = buckets[bucket];
        MapEntry *previous = 0;
        if (entry) {
            do {
                if (entry->sym == sym)
                    break;
                previous = entry;
                entry = entry->next;
            } while (entry);
        }
        if (entry) {
            if (remove) {
                MapEntry *next = entry->next;
                if (!previous)
                    buckets[bucket] = next;
                else
                    previous->next = next;
            }
        } else if (insert) {
            entry = (MapEntry *)getmem(0, sizeof(MapEntry));
            entry->sym = sym;
            entry->next = buckets[bucket];
            buckets[bucket] = entry;
        }
        return entry;
    }
};

// The thread's state from offset 8 on.
struct tagTLS8 {
    char field_0[0x850];
    FESYMMAP symbols;
};
extern __declspec(thread) tagTLS8 tls_8;

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
bool CompilingDynamicInitializer();
void SSMarkIsBottomUpSafe(tagSYMBOL *);

class MTDependencyGraph {
public:
    void MarkCalleesBottomupSafe(tagSYMBOL *);
};

// @ 0x1010b320 forced 0,1,2,3,4,8,9,10,11,12,15,16,18,19,20,21,13,14,17/5,6,7; speed on; reg edge ebx; prio callee last
void MTDependencyGraph::MarkCalleesBottomupSafe(tagSYMBOL *sym)
{
    unsigned isImport = (sym->flags_3b >> 10) & 1;
    __assume(isImport <= 1);
    if (isImport)
        return;
    if (CompilingDynamicInitializer())
        return;
    for (IncomingEdge *edge = sym->schedule->incoming; edge; edge = edge->next) {
        tagSYMBOL *callee = edge->source->sym;
        bool viaThunk = false;
        if (PogoMasterFlag.value && callee->thunk && (callee->flags_ae & 8)) {
            callee = callee->thunk;
            viaThunk = true;
        }
        for (tagSYMLIST *dep = callee->deps; dep; dep = dep->next) {
            if (dep->sym != sym)
                continue;
            // SSMarkIsBottomUpSafe(callee), inlined. The __assume keeps the pointer to the state a value of its own.
            tagTLS8 *state = &tls_8;
            __assume(state != 0);
            state->symbols.GetEntry(callee, true, false)->isBottomUpSafe = 1;
            if (viaThunk)
                SSMarkIsBottomUpSafe(callee->thunk);
            break;
        }
    }
}
