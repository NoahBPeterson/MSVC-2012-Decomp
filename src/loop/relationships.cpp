#include "func.h"
struct tagNATURALLOOP {
    tagNATURALLOOP *parent;
    tagNATURALLOOP *children;
};
void LpAddNewChildLoop(tagNATURALLOOP **list, tagNATURALLOOP *loop);

// Puts a loop below its parent, or on the function's list when it has none.
// @ 0x101880c0 forced 0,2,3,1
void LpMaintainLoopRelationships(tagFUNC *func, tagNATURALLOOP *parent, tagNATURALLOOP *loop)
{
    loop->parent = parent;
    LpAddNewChildLoop(parent ? &parent->children : &func->loops_14, loop);
}
