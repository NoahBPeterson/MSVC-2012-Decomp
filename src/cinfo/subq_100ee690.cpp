// @ 0x100ee690 forced 0,1,2,5,6,7,8,9,10,11,3,4; frame align pad+callee
// CiCreateUnmanagedEntryDataSymbol from cinfo.obj: the "__unep@"/"__m2mep@"/"__mep@<name>"
// data symbol and its initializer record. 
#include "pool.h"
#include <string.h>

#pragma pack(push, 1)
struct tagSYMBOL {
    void *vtable;                  // 0x00
    char *name;                    // 0x04
    void *field_8;                 // 0x08
    tagSYMBOL *seg;                // 0x0c
    char field_10[0xc];            // 0x10
    int field_1c;                  // 0x1c
    unsigned flags_20;             // 0x20
    int field_24;                  // 0x24
    unsigned long key;             // 0x28
    char field_2c[9];              // 0x2c
    unsigned char b35;             // 0x35
    char field_36[5];              // 0x36
    unsigned flags_3b;             // 0x3b
    unsigned char b3f;             // 0x3f
    char field_40[0x1d];           // 0x40..0x5c
    unsigned short word5d;         // 0x5d
};
#pragma pack(pop)

struct initil {
    int field_0;                   // 0x00
    initil *field_4;               // 0x04
    int field_8;                   // 0x08
    int field_c;                   // 0x0c
    union { int field_10; unsigned char kind; };  // 0x10
};

enum INIT_TYPE { INIT_TYPE_0 = 0 };
enum tagSSR_TYPE { SSR_TYPE_1 = 1 };
enum tagMEMPOOL { MEMPOOL_4 = 4 };

initil *new_init(INIT_TYPE type);
initil *put_init(initil *list, tagSYMBOL *sym);
tagSYMBOL *newsym(tagSSR_TYPE type, tagMEMPOOL pool);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *sym, unsigned long key);
tagSYMBOL *symadd(tagSYMBOL *sym, int);
void SsrSegmap(tagSYMBOL *sym, int seg);

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Const;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data;
extern "C" const char g_10016388[];
extern "C" const char g_10016390[];
extern "C" const char g_1001639c[];

#pragma intrinsic(strlen)

tagSYMBOL *CiCreateUnmanagedEntryDataSymbol(tagSYMBOL *s, INIT_TYPE init)
{
    const char *prefix;
    int isConst;
    int size;
    switch (init) {
    case 2:
        prefix = g_1001639c;
        isConst = 1;
        size = 8;
        break;
    case 0x14:
        prefix = g_10016390;
        isConst = 0;
        size = 4;
        break;
    default:
        prefix = g_10016388;
        isConst = 0;
        size = 4;
        break;
    }
    unsigned length = strlen(prefix) + strlen(s->name) + 1;
    char *name = (char *)getmem(4, length);
    strcpy_s(name, length, prefix);
    strcat_s(name, length, s->name);
    tagSYMBOL *p = newsym(SSR_TYPE_1, MEMPOOL_4);
    SSSetKey(p, newkey());
    p->flags_3b = (p->flags_3b & 0xffffffe3) | 3;
    p->b3f = (p->b3f & 0xf5) | 4;
    p->name = name;
    p->flags_20 = 0x1a0;
    p->word5d = 1;
    p->field_1c = 8;
    p->b35 = 0x26;
    {
        unsigned base = (s->flags_3b & 0x1e0) == 0xa0 ? 1 : 4;
        p->flags_3b ^= (p->flags_3b ^ (base << 5)) & 0x1e0;
    }
    p->seg = (isConst ? Const : Data).value;
    SsrSegmap(p, 0);
    initil *i1 = new_init(INIT_TYPE_0);
    i1->field_10 = p->key;
    i1->field_c = 0;
    initil *i2 = new_init(init);
    i2->field_8 = s->key;
    i2->field_c = 0;
    i2->kind = (unsigned char)size;
    i1->field_4 = i2;
    put_init(i1, p);
    return symadd(p, 0);
}
