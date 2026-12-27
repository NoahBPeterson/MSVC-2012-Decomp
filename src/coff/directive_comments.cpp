#include "context.h"
struct tagSYMBOL;
struct tagASSEMBLYLIST;
struct comment {
    comment *next;
    int kind;
    union { char *text; tagSYMBOL *symbol; };
};
struct tagMOD {
    char field_0[0x388];
    unsigned flags;
};
extern const char COMPILER_VERSION[];
void CoffObjComment(char *);
void coff_directive(const char *, const char *, const char *, int);
void LtcgDirective(const char *, char *, const char *, int);
char *namestring2(tagSYMBOL *, unsigned char);
int CoffAddAssembly(char *, tagASSEMBLYLIST **);

// @ 0x10100a00 forced 0,1,2,13,15,16,3,4,5,6,7,9,10,8,11,17,18,12,14
void coff_comment(comment *c)
{
    switch (c->kind) {
    case 1: CoffObjComment((char *)COMPILER_VERSION); break;
    case 3: coff_directive("/COMMENT:", c->text, 0, 1); break;
    case 4: coff_directive("/DEFAULTLIB:", c->text, 0, 1); break;
    case 6: CoffObjComment(c->text); break;
    case 7:
        if (tlsContext.module)
            tlsContext.module->flags |= 0x20;
        break;
    case 9: coff_directive("/NODEFAULTLIB:", c->text, 0, 1); break;
    case 10: coff_directive("", c->text, 0, 0); break;
    }
}

// @ 0x10100610 forced 0,10,11,4,14,9,3,5,2,12,13,1/8,6,7
void coff_ltcg_comment(comment *c)
{
    switch (c->kind) {
    case 1:
    case 6:
        break;
    case 3: LtcgDirective("/COMMENT:", c->text, 0, 1); break;
    case 4: LtcgDirective("/DEFAULTLIB:", c->text, 0, 1); break;
    case 7:
        if (tlsContext.module)
            tlsContext.module->flags |= 0x20;
        break;
    case 9: LtcgDirective("/NODEFAULTLIB:", c->text, 0, 0); break;
    case 10: LtcgDirective("", c->text, 0, 0); break;
    case 11: LtcgDirective("/EXPORT:", namestring2(c->symbol, 0), 0, 0); break;
    case 12: LtcgDirective("/EXPORT:", namestring2(c->symbol, 0), ",DATA", 0); break;
    case 13: CoffAddAssembly(c->text, 0); break;
    default: __assume(0);
    }
}
