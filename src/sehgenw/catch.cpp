// The active try, catch and finally clauses share a stack and a free list.
#include "context.h"
struct tagEXCEPTINFO;
struct _eh_try_info;
struct _finally_info;
enum ClauseKind { TryClause, CatchClause, FinallyClause };
struct tagSEHINFO {
    union {
        _eh_try_info *tryInfo;
        tagEXCEPTINFO *catchInfo;
        _finally_info *finallyInfo;
    };
    ClauseKind kind;
    tagSEHINFO *next;         // +8
};
char *getmem(unsigned, unsigned);

// @ 0x10182540 forced 0,2,3,1
void TCFnewNode()
{
    tagSEHINFO *node = tlsContext.freeClauses;
    if (node)
        tlsContext.freeClauses = node->next;
    else
        node = (tagSEHINFO *)getmem(8, sizeof(tagSEHINFO));
    node->next = tlsContext.clauses;
    tlsContext.clauses = node;
}

// @ 0x10182510 exact
void TCFpushTry(_eh_try_info *info)
{
    TCFnewNode();
    tlsContext.clauses->kind = TryClause;
    tlsContext.clauses->tryInfo = info;
}

// @ 0x10182640 exact
void TCFpushCatch(tagEXCEPTINFO *info)
{
    TCFnewNode();
    tlsContext.clauses->kind = CatchClause;
    tlsContext.clauses->catchInfo = info;
}

// @ 0x10183e50 exact
void TCFpushFinally(_finally_info *info)
{
    TCFnewNode();
    tlsContext.clauses->kind = FinallyClause;
    tlsContext.clauses->finallyInfo = info;
}

// @ 0x10182cb0 exact
int TCFinClause()
{
    return tlsContext.clauses != 0;
}

// @ 0x10183a70 exact
_eh_try_info *TCFinTry()
{
    if (tlsContext.clauses && tlsContext.clauses->kind == TryClause)
        return tlsContext.clauses->tryInfo;
    return 0;
}

// @ 0x10183aa0 forced 0,1,3,4,2
tagEXCEPTINFO *TCFinCatch()
{
    return tlsContext.clauses && tlsContext.clauses->kind == CatchClause ? tlsContext.clauses->catchInfo : 0;
}

// @ 0x10183ad0 forced 0,1,3,4,2
_finally_info *TCFinFinally()
{
    return tlsContext.clauses && tlsContext.clauses->kind == FinallyClause ? tlsContext.clauses->finallyInfo : 0;
}

// @ 0x101f9780 exact
tagEXCEPTINFO *__fastcall TCFgetCatch(void)
{
    tagSEHINFO *p;
    for (p = tlsContext.clauses; p; p = p->next)
        if (p->kind == CatchClause)
            break;
    if (!p)
        return 0;
    return p->catchInfo;
}
