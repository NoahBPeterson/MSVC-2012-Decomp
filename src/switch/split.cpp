// Splitting a switch's case list into smaller pieces.
#include "pool.h"
#include "context.h"

class Tuple;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    __int64 value;          // +8
    int f10;                // +10 low instruction index
    int f14;                // +14 high instruction index
    Tuple *t;               // +18
    int rest[11];           // +1c .. +47
};

struct tagPROBEINFO;

// The original rechecks the switch mode for each parameter lookup.
extern const unsigned Switch_Parameters[][4];

long __fastcall SwSplit(casenode_st *, long, long, unsigned __int64);
long __fastcall SwJumpTableSplit(casenode_st *, long, long, unsigned __int64);
casenode_st *__fastcall SwCaseIndex(casenode_st *, long);

// @ 0x10167470 forced conv ?SwSplit@@YIJPAUcasenode_st@@JJ_K@Z dead=2,3; reg node edi; reg indexOut esi
void __fastcall SwSplitList(casenode_st *node, long a2, long a3, unsigned __int64 a4,
                            casenode_st **out, long *indexOut)
{
    long r = SwSplit(node, a3, a2, a4);
    long k = r - 1;
    *indexOut = k;
    if (k == a3)
        *indexOut = a3 / 2;
    *out = SwCaseIndex(node, *indexOut);
}

long __fastcall SwSplit(casenode_st *node, long a2, long a3, unsigned __int64 a4);
