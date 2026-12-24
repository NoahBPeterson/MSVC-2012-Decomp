// p2symtab.obj: ProcessSegmentInits - write the segment initializers of the current module
// and retire their records. The 2005 compiler has the same function (p2symtab.c); the 2012
// code is rewritten, so the structure here follows the disassembly. Module is TLS+0x850.
#include "pool.h"

struct tagSYMBOL;

struct initil {
    int kind;                     // 0x00
    union {
        initil *child;            // 0x04: the records of a segment
        struct SegmentData *data; // 0x04: what such a record holds
    };
    union {
        initil *next;             // 0x08
        unsigned long key;        // 0x08: the symbol of a record in the child list
    };
    int field_c;                  // 0x0c
    unsigned long value;          // 0x10
    tagSYMBOL *sym;               // 0x14
    int flags;                    // 0x18
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    initil *field_37;             // 0x37
};
#pragma pack(pop)

#pragma pack(push, 1)
struct SegmentData {
    char field_0[0xc];
    unsigned short length;        // 0x0c
    char *bytes;                  // 0x0e
};
#pragma pack(pop)

extern __declspec(thread) struct tagMOD *tls_850;   // Module
#define Module tls_850

struct tagMOD {
    char field_0[0x10];
    initil *initlist;             // 0x10
    void *field_14;               // 0x14
    char field_18[0x10];
    initil *field_28;             // 0x28
};

class ValidateNoWorkerWrite;
template <class T, class Validate> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;

void __fastcall free_init(initil *);
tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);
initil *__fastcall find_initil(unsigned long key, tagMOD *mod);
void __fastcall CoffWriteSegmentInit(tagSYMBOL *segment, long length, char *buffer);

static __forceinline tagMOD *Mod() { tagMOD *m = Module; __assume(m != 0); return m; }
static __forceinline initil *Segs(tagMOD *m) { __assume(m != 0); return m->field_28; }

// The same thread-local pointer, addressed from the start of the thread's block: the original loads it once more for
// the second argument, and the compiler merges two reads of one name.
extern __declspec(thread) char tls_0[];
static __forceinline tagMOD *ModNow() { return *(tagMOD **)(tls_0 + 0x850); }

// @ 0x100fbdf0 forced 0,1,10,11,12/2,4,5,13,6,7,8,3,9; frame align pad; counts entry=1000 bi@9.0=0:0:0 bi@45.0=0:0:0 fill; speed off; cse L5#1 off; reg t412 ecx
void __fastcall ProcessSegmentInits()
{
    initil *it;
    while (Segs(Mod()) != 0) {
        initil *next = Segs(Mod())->next;
        tagSYMBOL *seg = symlook(Module->field_28->value, ModNow());
        for (initil *c = Segs(Mod())->child; c != 0; c = c->child) {
            tagSYMBOL *sym = symlook(c->key, Mod());
            if (sym)
                it = sym->field_37;
            else
                it = find_initil(c->key, Mod());
            SegmentData *data = it->data;
            if (Obj_name != 0)
                CoffWriteSegmentInit(seg, data->length, data->bytes);
        }
        free_init(Module->field_28);
        tagSYMBOL *sym = symlook(it->value, Mod());
        it->flags |= 1;
        it->sym = sym;
        Mod()->field_28 = next;
    }

    for (initil *n = Mod()->initlist; n != 0; ) {
        initil *next = n->next;
        free_init(n);
        n = next;
    }
    Mod()->initlist = 0;
    Mod()->field_14 = 0;
}
