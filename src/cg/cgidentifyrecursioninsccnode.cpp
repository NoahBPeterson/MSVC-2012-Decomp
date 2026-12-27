// Walks the calls of a strongly connected component depth first and marks the edges that close a cycle as recursive.
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
struct CallSite {
    CallSite *next;
    int field_4;
    int count;
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    int field_4;
    int field_8;
    tagCALLGRAPHNODE *callee;
    CallSite *sites;
    unsigned char flags;
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    int field_8;
    tagCALLGRAPHEDGE *callees;
    char field_10[0x80];
    unsigned field_90 : 31;
    unsigned profiled : 1;
    char field_94[0x1e];
    unsigned char recursion;
    char field_b3[0x49];
    unsigned referenced : 1;
    unsigned field_fc_1 : 1;
    unsigned state : 2;
    unsigned field_fc_4 : 28;
};
struct tagCGNLIST {
    tagCALLGRAPHNODE **nodes;
    long top;
    unsigned long capacity;
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
void CgNodeStackPush(tagCGNLIST *, tagCALLGRAPHNODE *);
tagCALLGRAPHNODE **CgNodeStackTop(tagCGNLIST *);
void PogoCgMarkRecursiveCallee(tagCALLGRAPHEDGE *);
char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoWriteLog(const char *, ...);
// @ 0x1013ad00 forced 0,23,1,7,8,22,9,11,12,13,15,16,17,18,14,19,21,24,10/2,3,4,5,6,20; reg t340 eax
void CgIdentifyRecursionInSccNode(tagCALLGRAPHNODE *node, tagCGNLIST *stack)
{
    node->state = 2;
    CgNodeStackPush(stack, node);
    unsigned char profiled = node->profiled;
    for (tagCALLGRAPHEDGE *e = node->callees; e; e = e->next) {
        if (e->flags & 1) {
            if (PogoMasterFlag.value)
                for (CallSite *s = e->sites; s; s = s->next)
                    s->count = -1;
            continue;
        }
        if (profiled && (e->flags & 0x10))
            continue;
        tagCALLGRAPHNODE *callee = e->callee;
        unsigned state = callee->state;
        if (state == 1) {
            CgIdentifyRecursionInSccNode(callee, stack);
        } else if (state) {
            e->flags |= 1;
            if (Ltcg.value) {
                if (callee == node) {
                    node->recursion |= 1;
                } else {
                    callee->recursion |= 2;
                    for (tagCALLGRAPHNODE **p = CgNodeStackTop(stack); p; p--) {
                        if (*p == e->callee)
                            break;
                        (*p)->recursion |= 2;
                        if (stack->nodes == p)
                            break;
                    }
                }
            }
            if (PogoMasterFlag.value) {
                PogoCgMarkRecursiveCallee(e);
                PogoWriteLog("%s -> ", und_name_aux(node->symbol, 0, 1));
                PogoWriteLog("%s is a recursive arc\n", und_name_aux(e->callee->symbol, 0, 1));
            }
        }
    }
    node->state = 0;
    stack->top--;
}
