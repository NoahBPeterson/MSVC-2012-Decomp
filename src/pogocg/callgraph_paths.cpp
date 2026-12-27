// build: /Zc:wchar_t-
// Numbers the paths through the call graph, so that a counter can tell in which call context it was reached.
struct tagMOD;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    public: T value;
public:
    __forceinline operator T() const { return value; }
    __forceinline T operator=(T other) { return value = other; }
    __forceinline T *address() { return &value; }
};

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;
    char field_4[4];
    unsigned path;                                      // 0x8  what a call from here adds to the number of the path
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;                           // 0xc
    tagCALLGRAPHCALLSITE *sites;                        // 0x10
    unsigned char flags;                                // 0x14
};
enum { EDGE_BACK = 1 };                                 // tagCALLGRAPHEDGE::flags: closes a cycle
enum { NO_PATH = -1 };                                  // tagCALLGRAPHCALLSITE::path

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                                     // 0x8
    char field_c[0x4c];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0x24];
    tagSYMBOL *next;                                    // 0x80
    char field_84[0x2a];
    unsigned flags;                                     // 0xae
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;                                  // 0x4
    char field_8[4];
    tagCALLGRAPHEDGE *callees;                          // 0xc
    char field_10[0x34];
    tagCALLGRAPHEDGE *fromRoot;                         // 0x44
    char field_48[0x7b];
    unsigned paths;                                     // 0xc3
    char field_c7[0x35];
    union {
        unsigned flags;                                 // 0xfc
        struct {
            unsigned field_fc : 2;
            unsigned state : 2;                         // whether its paths are counted
        };
    };
};
#pragma pack(pop)
enum { NO_CODE = 0x800 };                               // in tagSYMBOL::flags
enum { PATHS_OPEN = 0, PATHS_COUNTED = 1 };             // tagCALLGRAPHNODE::state
enum { NODE_CUT = 0x8000, NODE_SHARED_NAME = 0x10000 }; // in tagCALLGRAPHNODE::flags
enum { MAX_PATHS = 0x3fffffff, PATH_SPACE = 0x1fffffff };
enum { PROFILE_INSTRUMENT = 1 };                        // PogoMasterFlag

struct SymtabRecord {
    unsigned long name;                                 // 0x0  of a bucket: the first name; of a name: the next one
    unsigned long symbol;                               // 0x4  the next symbol of the same name
};
struct tagPGDFUNCRECORD {
    char field_0[0x34];
    unsigned long symbol;                               // 0x34
};

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> g_103fa200;                    // the root of the call graph
extern AccessControlled<tagSYMBOL **, ValidateNoWorkerWrite> g_103fa21c;                          // the functions by the number of their symbol
extern AccessControlled<tagCALLGRAPHCALLSITE *, ValidateNoWorkerWrite> g_103e5f4c;                // the free list
extern __declspec(thread) tagMOD *tls_850;              // the module at work
extern __declspec(thread) tagSYMBOL *tls_dd24;          // the function at work

extern "C" unsigned long __cdecl _lrotl(unsigned long, int);
#pragma intrinsic(_lrotl)
char *getmem(unsigned, unsigned);
char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
__declspec(noreturn) void assert(const unsigned short *, int);
__declspec(noreturn) void __cdecl fatal(int, ...);
void PogoCgInitCallGraphPaths();
tagCALLGRAPHNODE *CgAllocNode();
tagCALLGRAPHEDGE *CgAllocCallee(tagCALLGRAPHNODE *);
template <class T> T *MscListNew(int, T **);
tagPGDFUNCRECORD *PogoLocateFunction(tagSYMBOL *, int, tagMOD *);
extern "C" {
__declspec(dllimport) unsigned long __stdcall PogoDbGetSymbolHashPrime();
__declspec(dllimport) SymtabRecord *__stdcall PogoDbGetSymtabRecord(unsigned long);
__declspec(dllimport) void __stdcall PogoDbCloseFunction();
__declspec(dllimport) void __stdcall PogoDbWriteModuleChecksum(unsigned long);
__declspec(dllimport) unsigned long __stdcall PogoDbReadModuleChecksum();
}

// @ 0x10207fd0 forced prio ?g_103fa21c.value@@3PAPAUtagSYMBOL@@A$1 first; order 9 3 < 5
unsigned long PogoCgBuildPogoSymIdToSsrMap()
{
    unsigned long symbols = 0;
    unsigned long buckets = PogoDbGetSymbolHashPrime();
    for (unsigned long bucket = 0; bucket < buckets; bucket++) {
        for (unsigned long name = PogoDbGetSymtabRecord(bucket)->name; name;) {
            SymtabRecord *record = PogoDbGetSymtabRecord(name);
            unsigned long symbol = name;
            do {
                symbols++;
                symbol = PogoDbGetSymtabRecord(symbol)->symbol;
            } while (symbol);
            name = record->name;
        }
    }
    g_103fa21c.value = (tagSYMBOL **)getmem(4, symbols * sizeof(tagSYMBOL *));
    unsigned long found = 0;
    for (tls_dd24 = Eentry_list; tls_dd24; tls_dd24 = tls_dd24->next) {
        tagPGDFUNCRECORD *function = PogoLocateFunction(tls_dd24, 0, tls_dd24->module);
        if (function) {
            unsigned long offset = function->symbol - PogoDbGetSymbolHashPrime();
            tagSYMBOL *other = g_103fa21c.value[offset / sizeof(unsigned long)];
            if (other) {
                other->node->flags |= NODE_SHARED_NAME;
                tls_dd24->node->flags |= NODE_SHARED_NAME;
            }
            g_103fa21c.value[offset / sizeof(unsigned long)] = tls_dd24;
            found++;
        }
        PogoDbCloseFunction();
    }
    return found;
}

// @ 0x102083d0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,39,40,43,38,41,42; conv ??$MscListNew@UtagCALLGRAPHCALLSITE@@@@YIPAUtagCALLGRAPHCALLSITE@@HPAPAU0@@Z dead=0; frame align pad; reg _paths$1 ecx; reg _edge$1 edx; reg _site$1 ebx
void PogoCgEnumCallGraphPaths()
{
    PogoCgInitCallGraphPaths();
    tagCALLGRAPHNODE **end = CGnodes.address();
    unsigned nodes = 0;
    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        end = &node->next;
        nodes++;
    }
    g_103fa200.value = CgAllocNode();
    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        if (node->symbol->flags & NO_CODE) {
            node->state = PATHS_COUNTED;
        } else {
            node->state = PATHS_OPEN;
            tagCALLGRAPHEDGE *edge = CgAllocCallee(node);
            edge->next = g_103fa200.value->callees;
            g_103fa200.value->callees = edge;
            node->fromRoot = edge;
            edge->sites = MscListNew<tagCALLGRAPHCALLSITE>(8, &g_103e5f4c.value);
        }
    }
    *end = g_103fa200.value;
    unsigned share = PATH_SPACE / (nodes + 1);
    unsigned spare = 0;
    PogoPrint(0x86, "%d call graph nodes; %u average path space\n", nodes, share);
    unsigned long checksum = 0;
    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        if (node->state)
            continue;
        unsigned paths = 1;
        for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next) {
            if (edge->flags & EDGE_BACK)
                continue;
            unsigned below = edge->callee->paths;
            for (tagCALLGRAPHCALLSITE *site = edge->sites; site; site = site->next) {
                if (site->path == NO_PATH)
                    continue;
                unsigned sum = below + paths;
                if (sum > share + spare && node != g_103fa200.value) {
                    node->flags |= NODE_CUT;
                    break;
                }
                if (paths >= MAX_PATHS)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\pogocg.c", 0x970);
                site->path = paths;
                paths = sum;
            }
            if (node->flags & NODE_CUT)
                break;
        }
        if (node->flags & NODE_CUT) {
            PogoPrint(0x86, "Warning: Too many paths from %s; cutting call graph\n", und_name_aux(node->symbol, 0, 1));
            for (tagCALLGRAPHEDGE *cut = node->callees; cut; cut = cut->next)
                for (tagCALLGRAPHCALLSITE *call = cut->sites; call; call = call->next)
                    call->path = NO_PATH;
            paths = 1;
        }
        spare += share - paths;
        node->paths = paths;
        node->state = PATHS_COUNTED;
        checksum = _lrotl(checksum, 5) ^ paths;
    }
    PogoPrint(0x86, "%u call graph paths before duplication\n", g_103fa200.value->paths);
    *end = 0;
    if (PogoMasterFlag == PROFILE_INSTRUMENT) {
        PogoDbWriteModuleChecksum(checksum);
    } else if (PogoDbReadModuleChecksum() != checksum) {
        tls_850 = ModListHead;
        fatal(0x133, (unsigned short *)PogoPGDName);
    }
}
