// Add dummy parameter tuples for a function.
#include "tuple.h"

struct tagSYMBOL;
struct tagFUNC;
extern void *__fastcall newname(unsigned, int, int, int, int, unsigned char);
extern long __fastcall datalloc(tagSYMBOL *);
extern tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
extern void *g_100163b1;
extern int g_103fa808;

struct DummyFunc {
    char gap_90[0x90];
    int count;                                      // +0x90
};
struct DummyNode { char gap_4[4]; Tuple *next; };   // +4
struct DummySym { char gap_1c[0x1c]; int flags; };  // +0x1c
struct DummyTuple { char gap_2c[0x2c]; int field_2c; };
