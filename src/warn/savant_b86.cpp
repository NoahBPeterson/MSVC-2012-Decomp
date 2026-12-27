// Functions of warn.obj, except.obj and encode.obj, gathered in one file for batch 86.
#include "context.h"

struct tagSYM;
struct Tuple;

// A bit vector: its words first.
struct tagBV {
    unsigned __int64 *words;                        // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;                                // 0x00
    char field_04[0x18];
    Tuple *marker;                                 // 0x1c
    Tuple *last;                                   // 0x20
    char field_24[0x78];
    tagBV *field_9c;                               // 0x9c
    char field_a0[8];
    tagBV *field_a8;                               // 0xa8
    int field_ac;                                  // 0xac
    int field_b0;                                  // 0xb0
    int field_b4;                                  // 0xb4
    unsigned int id;                               // 0xb8
};

struct tagBLOCKLIST {
    tagBLOCK *head;
};

struct tagFUNC {
    char field_00[8];
    tagBLOCKLIST *blocks;                          // 0x08
};

class Tuple {
public:
    void *vtable;                                  // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    unsigned char flags;                           // 0x0d
    char field_0e[0x17];
    unsigned char field_25;                         // 0x25
};

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 g_100013b4[];        // the high half of each BIT_masks entry

static __forceinline tagSYM **&SymTab()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->syms;
}

int WrnQuestionIsC4701(tagBLOCK *, tagSYM *);
int WrnHasDefOfAutoSym(Tuple *, tagSYM *);

// @ 0x100f9ed0 forced 0,12,14,15,16,1,2,3,4,5,10,11,6,9,7,8,17,18,19,13~
int False4700(tagFUNC *func, tagBLOCK *block, unsigned long k)
{
    tagSYM *sym = SymTab()[k];
    for (tagBLOCK *b = func->blocks->head; b; b = b->next) {
        if (b->id == -1)
            continue;
        if (!(block->field_a8->words[b->id >> 6] & BIT_masks[b->id & 0x3f]))
            continue;
        if (b != block) {
            if (b->field_9c->words[block->id >> 6] & BIT_masks[block->id & 0x3f])
                continue;
            for (Tuple *t = b->marker->next; t != b->last; t = t->next) {
                if (!(t->flags & 1))
                    continue;
                if (t->field_25 == 0)
                    continue;
                if (WrnHasDefOfAutoSym(t, sym))
                    return 1;
            }
        } else if (b->field_b0 && WrnQuestionIsC4701(b, sym)) {
            return 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// except.obj
// ---------------------------------------------------------------------------

struct tagSEHINFO {
    tagSEHINFO *next;                              // 0x00
    int handler;                                   // 0x04
    int opcode;                                    // 0x08
    int level;                                     // 0x0c
    int field_10;                                  // 0x10
    int field_14;                                  // 0x14
    int field_18;                                  // 0x18
    char rest[0x8c];
};

char *getmem(unsigned pool, unsigned size);
tagSEHINFO *nearest_enclosing_try();
tagSEHINFO *enclosing_try_or_handler();
void except_push(tagSEHINFO *info);
