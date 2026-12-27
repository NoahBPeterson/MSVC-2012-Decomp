// build: /Zc:wchar_t-
// Control dependence edges in the scheduler's dependence graph.
struct tagDAGNODE {
    tagDAGNODE *forward;                 // 0
    tagDAGNODE *backward;                // 4
    char fill_8[0x38];                   // 8 .. 0x3f
    unsigned char flags;                 // 0x40
};

struct tagDAGEDGE;
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);
void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);

// Walk forwards from a node until an instruction marked as a control branch is found.
// @ 0x100e7200 forced 0,1,2,3,4,5,7/6
void __fastcall DagMakeForwardControlDep(tagDAGNODE *node)
{
    for (tagDAGNODE *p = node->forward; p; p = p->forward) {
        if (p->flags & 0x20) {
            DagMakeOrUpdateDep(node, p, 0x80000);
            return;
        }
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dag.c", 0x405);
}

// Walk backwards from a node until an instruction marked as a control branch is found.
// @ 0x100e71d0 forced 0,1,2,3,4,5,7/6
void __fastcall DagMakeBackwardControlDep(tagDAGNODE *node)
{
    for (tagDAGNODE *p = node->backward; p; p = p->backward) {
        if (p->flags & 0x20) {
            DagMakeOrUpdateDep(p, node, 0x80000);
            return;
        }
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dag.c", 0x3f4);
}
