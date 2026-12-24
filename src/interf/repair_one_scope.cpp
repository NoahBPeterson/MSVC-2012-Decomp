// Works out which scope each local of a function belongs to, after scopes were moved or copied (interf.obj).

class Tuple;

struct tagSYMBOL {
    unsigned char field_0[0x28];
    unsigned long key;              // 0x28
};

struct SymBase {
    unsigned char field_0[4];
    tagSYMBOL *symbol;              // 0x04
    unsigned char field_8[0x38 - 8];
    Tuple *scope;                   // 0x38: the marker that begins the symbol's scope
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 4 a local
    unsigned char field_9[3];
    SymBase *base;                  // 0x0c
};

struct ScopeLocal {
    ScopeLocal *next;               // 0x00
    tagSYMBOL *symbol;              // 0x04
};

struct tagTUPLIST {
    tagTUPLIST *next;               // 0x00
    Tuple *tuple;                   // 0x04
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08: 0x598 a scope begins, 0x599 it ends
    unsigned char kind;             // 0x0c: 2 a symbol, 3 a symbol's address
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[0x24 - 0xe];
    tagSYM *sym;                    // 0x24
    ScopeLocal *locals;             // 0x28: a marker's
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// The map from the front end's symbols to ours.
struct SymMapEntry {
    SymMapEntry *next;              // 0x00
    tagSYMBOL *symbol;              // 0x04
    tagSYM *sym;                    // 0x08
};

char *getmem(unsigned pool, unsigned size);
int ItfBlockHasBeenClosed(Tuple *scope, tagTUPLIST *closed);

extern __declspec(thread) SymMapEntry *tls_858[0x400];
extern __declspec(thread) tagTUPLIST *tls_ece8;     // the scopes that have ended

static __forceinline tagSYM *Lookup(tagSYMBOL *symbol)
{
    SymMapEntry **map = tls_858;
    __assume(map != 0);
    SymMapEntry *entry = map[symbol->key & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry ? entry->sym : 0;
}

static __forceinline void SetScope(tagSYM *sym, Tuple *scope)
{
    SymBase *base = sym->base;
    if (base->symbol && sym->kind == 4 && !base->scope)
        base->scope = scope;
}

// @ 0x1017a100 forced 0,1,2,3,5,6,8,9,10,12,13,15,21,22,23,24,25,47,48,49,50,26,28,29,30,37,38,46,39,40,45,31,36,41,42,43,44,32,33,34,35,51,52,27,4,11,7,16,17,18,20,19,14; frame align on; reg _op$1#1 ecx; reg _prev$1 ecx; reg _scope$1 ebx; cse L6#4 off; cse L6#5 off
Tuple *ItfRepairOneScope(Tuple *scope, Tuple *outer)
{
    ScopeLocal *prev = 0;
    for (ScopeLocal *local = scope->locals; local; local = local->next) {
        tagSYMBOL *symbol = local->symbol;
        if (Lookup(symbol)) {
            SymBase *base = Lookup(symbol)->base;
            Tuple *owner = base->scope;
            if (owner) {
if (ItfBlockHasBeenClosed(owner, tls_ece8)) {
                    base->scope = outer;
                    owner = outer;
                }
                ScopeLocal *moved = (ScopeLocal *)getmem(0, sizeof(ScopeLocal));
                moved->symbol = symbol;
                moved->next = owner->locals;
                owner->locals = moved;
                ScopeLocal *next = local->next;
                if (prev)
                    prev->next = next;
                else
                    scope->locals = next;
            } else {
                base->scope = scope;
                prev = local;
            }
        } else {
            prev = local;
        }
    }
    Tuple *t = scope->next;
    while (t) {
        if (t->opcode == 0x598) {
            t = ItfRepairOneScope(t, outer);
            continue;
        }
        if (t->opcode == 0x599) {
            t->locals = scope->locals;
            t = t->next;
            tagTUPLIST *closed = (tagTUPLIST *)getmem(8, sizeof(tagTUPLIST));
            closed->tuple = scope;
            closed->next = tls_ece8;
            tls_ece8 = closed;
            break;
        }
        if (t->flags & 1) {
            for (Tuple *op = t->dst; op; op = op->next)
                if (op->kind == 2)
                    SetScope(op->sym, scope);
            for (Tuple *op = t->src; op; op = op->next)
                if (op->kind == 2 || op->kind == 3)
                    SetScope(op->sym, scope);
        }
        t = t->next;
    }
    return t;
}
