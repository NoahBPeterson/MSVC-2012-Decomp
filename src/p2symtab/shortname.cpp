// GetShortFunctionName from p2symtab.obj, in a file of its own: symtab.h declares strrchr, strchr and isalnum as
// __stdcall imports, and the original calls the CRT's cdecl ones.
#include <string.h>
#include <ctype.h>
#pragma intrinsic(strlen)

struct tagSYMBOL {
    int field_0;
    char *name;             // 0x04
};
struct tagFUNC {
    char field_0[0x44];
    char *name_short;       // 0x44
};

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, POOL_FUNC = 8 };

char *cxx_undname_aux(char *name, int, int);
char *pstrdup(const char *s, tagMEMPOOL pool);

extern char g_100163b1[];
extern char g_1002a768[];

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// A short readable name of a function for messages: the undecorated name without its template arguments, its
// scope and any leading punctuation, cut to an identifier of at most ten characters. Kept in the function, if any.
// @ 0x101e0630 open 95% frame: with reg t248 edx the one difference is a frame slot the original does not have (push ecx)
char *GetShortFunctionName(tagSYMBOL *sym, tagFUNC *func)
{
    tagMEMPOOL pool = MEMPOOL_DEFAULT;
    int depth = 0;
    if (!sym)
        return g_100163b1;
    if (func && func->name_short)
        return func->name_short;
    char *buf = cxx_undname_aux(sym->name, 0, 1);
    if (!buf)
        buf = pstrdup(g_1002a768, POOL_FUNC);
    if (!strlen(buf))
        buf = pstrdup(g_1002a768, POOL_FUNC);
    // Drop a template argument list at the end of the name.
    char *end = buf + strlen(buf);
    char *p = end;
    do {
        --p;
        if (*p == '>')
            depth++;
        else if (*p == '<')
            depth--;
    } while (depth > 0 && p != buf);
    if (p != end - 1 && depth == 0)
        *p = 0;
    char *colon = strrchr(buf, ':');
    if (colon)
        buf = colon + 1;
    if (strchr(buf, '?')) {
        *buf = 0;
    } else {
        while (*buf == '`' || *buf == ' ' || *buf == '_' || *buf == '.' || *buf == '~')
            buf++;
        char *q = buf;
        while (isalnum((unsigned char)*q) || *q == '_' || *q == '$')
            q++;
        *q = 0;
    }
    buf[MIN(strlen(buf), 10)] = 0;
    if (!func)
        pool = POOL_FUNC;
    char *name = pstrdup(buf, pool);
    if (func)
        func->name_short = name;
    return name;
}
