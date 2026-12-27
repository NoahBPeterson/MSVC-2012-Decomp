// Functions of batch 196: coff.obj, ehexcept.obj and coffemit.obj.
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" unsigned __cdecl strlen(const char *);
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(strlen, memset)
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);

// ---- coff.obj ----

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *field_c;     // 0x0c
    char field_10[0x10];
    unsigned flags;         // 0x20
    char field_24[0x10];
    unsigned char field_34; // 0x34
    char field_35[0xa];
    unsigned char field_3f; // 0x3f
    char field_40[0xc];
    char field_4c;          // 0x4c
};
#pragma pack(pop)

// One entry of the associated-segment list kept on a function.
struct AssocSegNode {
    AssocSegNode *next;     // 0x00
    tagSYMBOL *key;         // 0x04
    tagSYMBOL *value;       // 0x08
};

struct tagFUNC {
    char field_0[0x3c];
    AssocSegNode *assoc;    // 0x3c
};

tagSYMBOL *__fastcall new_assocseg(tagSYMBOL *, tagSYMBOL *, int);
char *getmem(unsigned, unsigned);

// Whether segments of this class are kept in the function's list.
static __forceinline bool IsListedClass(int cls, tagSYMBOL *sym, unsigned char kind)
{
    if (cls == 0x12)
        return true;
    if (cls > 0x12) {
        switch (cls) {
        case 0x1b: case 0x20: case 0x22: case 0x23: case 0x24:
            return true;
        }
        return false;
    }
    switch (cls) {
    case 1: case 3: case 4: case 5: case 0xb:
        return true;
    case 0x11:
        return kind != 9 && (sym->field_3f & 0xe) == 0xe;
    }
    return false;
}

// The associated segment of a symbol: an entry of the function's list, made
// with new_assocseg when the symbol's class asks for one or it is not there yet.
// @ 0x10116ce0 forced 0,1,2,7,12,8,9,10,19,20,21,22,28,29~,27,25,4,5,32,6,15,16,17,18,35,33,34,3,11,13/30,31~,14,23,24,26~; speed off; counts entry=1000 fill L13#1=1/99
tagSYMBOL *__fastcall get_assocseg(tagSYMBOL *owner, tagSYMBOL *sym, tagFUNC *func)
{
    unsigned char kind = sym->field_34;
    tagSYMBOL *target = kind == 9 ? sym : sym->field_c;
    tagSYMBOL *seg = owner->field_c;
    if (owner->field_34 != 4) {
        if (!(owner->flags & 0x20000000))
            return new_assocseg(seg, target, 5);
        return new_assocseg(owner, target, 8);
    }
    int cls = target->field_4c;
    if (kind != 9 && (sym->field_3f & 0xe) == 0xe)
        cls = 0x11;
    if (!IsListedClass(cls, sym, kind))
        return new_assocseg(seg, target, 5);
    AssocSegNode *node = func->assoc;
    while (node) {
        if (node->key == target)
            return node->value;
        node = node->next;
    }
    node = (AssocSegNode *)getmem(0, sizeof(AssocSegNode));
    node->key = target;
    node->value = new_assocseg(seg, target, 5);
    node->next = func->assoc;
    func->assoc = node;
    return node->value;
}

// ---- ehexcept.obj ----

struct _eh_info {
    _eh_info *hashNext;     // 0x00
    int field_4;            // 0x04
    _eh_info *stackNext;    // 0x08
    _eh_info *field_c;      // 0x0c
};

struct _eh_list {
    _eh_list *next;         // 0x00
    _eh_list *prev;         // 0x04
    _eh_list *tail;         // 0x08
    _eh_info *info;         // 0x0c
};

// The compiler state at thread-block offset 8: the active EH state stack.
struct EhTls {
    char field_0[0xdb38];
    _eh_info *ehStack;      // 0xdb38 of the state = 0xdb40 of the block
};
extern __declspec(thread) EhTls tls_8;

// The state an entry stands for.
static __forceinline _eh_info *StateOf(_eh_info *info)
{
    return info->field_c ? info->field_c : info;
}

// Takes an entry out of a list; the first entry holds the list's tail.
static __forceinline void Unlink(_eh_list *&list, _eh_list *item)
{
    if (item->prev) {
        item->prev->next = item->next;
        if (!item->next)
            list->tail = item->prev;
    } else {
        list = item->next;
        if (list)
            list->tail = item->tail;
    }
    if (item->next)
        item->next->prev = item->prev;
}

static __forceinline _eh_info *EhStack()
{
    EhTls *state = &tls_8;
    __assume(state != 0);
    return state->ehStack;
}

// Drops the entries of a destructor list that are not on the active EH state
// stack, then moves the entries the stack still has into a list of their own.
// @ 0x10098750 forced 0,1,2,3,4,5,7,23,24,26,27,28,29,31,32,34,35,38,41,43,45,46,48,49,6,47,39,40,42,44,33~,30,25/8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,36,37
_eh_list *__fastcall analyze_dtorlist(_eh_list *list, int count)
{
    _eh_info *pos = 0;
    _eh_list *item = list;
    do {
        if (!pos)
            pos = EhStack();
        while (pos) {
            if (item->info == StateOf(pos))
                break;
            pos = pos->stackNext;
        }
        if (!pos) {
            pos = EhStack();
            while (pos) {
                if (item->info == StateOf(pos))
                    break;
                pos = pos->stackNext;
            }
            if (!pos) {
                Unlink(list, item);
                --count;
            }
        }
        item = item->next;
    } while (item);
    if (!list)
        return 0;
    _eh_list *head = 0;
    _eh_list *tail;
    for (_eh_info *info = EhStack(); info; info = info->stackNext) {
        _eh_list *matched = list;
        while (matched) {
            if (matched->info == StateOf(info))
                break;
            matched = matched->next;
        }
        if (!matched)
            continue;
        Unlink(list, matched);
        if (head) {
            tail->next = matched;
            matched->prev = tail;
        } else {
            head = matched;
        }
        tail = matched;
        head->tail = matched;
        if (--count == 0)
            break;
    }
    tail->next = 0;
    head->prev = 0;
    return head;
}

// ---- coffemit.obj ----

struct tagCOFF_PHYSSECT {
    char field_0[0x24];
    int index;              // 0x24: the COFF section number
};

struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;
};

struct tagCOFF_SYM {
    int kind;               // 0x00
    int section;            // 0x04
    tagSYMBOL *symbol;      // 0x08
    union {
        struct SymbolRecord *record;
        void *aux;
    };                      // 0x0c
};

#pragma pack(push, 1)
struct SymbolRecord {
    union {
        char name[8];
        struct { unsigned zero, index; } longName;
    };                          // 0x00
    unsigned long value;        // 0x08
    short sectionNumber;        // 0x0c
    unsigned short type;        // 0x0e
    unsigned char storageClass; // 0x10
    unsigned char auxCount;     // 0x11
};
#pragma pack(pop)

struct tagSTRINGTABLEITEM {
    char *text;
    unsigned short size;
    unsigned char emitted : 1;
};

class rwlock {
    void *lock;
    long count;
    unsigned long owner;
public:
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread)
            --count;
        else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
    void Release();
};

extern rwlock *global_symtab_lock;

template<int Pool, class T> class BTree {
    void *root;
    unsigned count;
    int field_8;
    unsigned height;
    unsigned leafSize, nodeSize;
    unsigned leafBits, nodeBits;
    void Add(unsigned index, T *item);
public:
    unsigned limit;
    char field_24[12];
    __forceinline T **FindCore(unsigned index)
    {
        struct Node {
            unsigned base;
            union {
                Node *children[1];
                T *items[1];
            };
        };
        unsigned shift = field_8;
        Node *node = (Node *)root;
        unsigned level = height;
        for (;;) {
            if (level <= 1)
                return &node->items[index - node->base];
            node = node->children[(index - node->base) >> shift];
            --level;
            shift -= level > 1 ? leafBits : nodeBits;
        }
    }
    __forceinline T *FindLocked(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        T *item = *slot;
        return item;
    }
    __forceinline unsigned Append(T *item)
    {
        unsigned index = count++;
        Add(index, item);
        return index;
    }
};



template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
class ValidateNoWorkerWrite;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;
tagSTRINGTABLEITEM *CoffAllocSTI(unsigned long *index);
void RemoveOrPatchReloc(tagSYMBOL *sym, unsigned long index, int, int);

// Writes one COFF symbol: its record, its section number (looked up in the
// section tree), its name (in the string table when long), and registers both
// in the symbol tree. Returns the symbol index.
// @ 0x101201f0 forced 0,2,4,7,8,9,10,12,13,14,15,16,17,18,19,21,22,23,11,20,1,3/5,6; frame align pad+callee; prio _node$1 last
unsigned long CoffEmitSymbol(char *name, long section, unsigned char storage,
                             unsigned long value, unsigned short type, tagSYMBOL *sym)
{
    tagCOFF_SYM *entry = (tagCOFF_SYM *)g_103e6fb4.value(sizeof(tagCOFF_SYM));
    SymbolRecord *record = (SymbolRecord *)g_103e6fb4.value(sizeof(SymbolRecord));
    record->value = value;
    record->storageClass = storage;
    if (section == 0)
        entry->section = 0;
    else if (section == -1)
        entry->section = -1;
    else
        entry->section = g_103e6fdc.value->FindLocked(section)->physical->index;
    record->auxCount = 0;
    record->type = type;
    int len = strlen(name);
    if (len >= 9) {
        unsigned long index;
        tagSTRINGTABLEITEM *item = CoffAllocSTI(&index);
        item->text = name;
        item->size = (unsigned short)(len + 1);
        record->longName.zero = 0;
        record->longName.index = index;
    } else {
        memcpy(record->name, name, len);
        memset(record->name + len, 0, 8 - len);
    }
    entry->record = record;
    entry->kind = 3;
    entry->symbol = sym;
    unsigned long index = g_103e6fe4.value->Append(entry);
    if (sym)
        RemoveOrPatchReloc(sym, index, 1, 0);
    return index;
}
