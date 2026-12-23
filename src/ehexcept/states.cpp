// Per-function exception states and the try and state stacks.
#include "flowblocks.h"

struct _eh_info {
    _eh_info *hashNext;
    int field_4;
    _eh_info *stackNext;
    int field_c;
    unsigned flags;
    int state;
    int previousState;
    char field_1c[0x10];
    unsigned field_2c;
};

struct tagEXCEPTINFO;
struct _eh_try_info {
    _eh_try_info *next;
    _eh_try_info *stackNext;
    _eh_info *info;
    int number;
    int state;
    char field_14[8];
    int field_1c;
    tagEXCEPTINFO *firstCatch;
    tagEXCEPTINFO *lastCatch;
    char field_28[8];
    tagSYMBOL *label;
    char field_34[0x10];
    unsigned flags;
    int field_48;
};

extern __declspec(thread) _eh_try_info *tls_db38;

// @ 0x101a7b50 forced 0,3,4,2,5,1
_eh_try_info *enumerate_trys(_eh_try_info *prev)
{
    _eh_try_info *item = prev ? prev->next : tls_db38;
    while (item && (item->info->flags & 0x400))
        item = item->next;
    return item;
}

struct Clause {
    tagEXCEPTINFO *handler;
    struct Funclet {
        char field_0[0x34];
        tagFUNC *function;
    } *funclet;
    char field_8[8];
    _eh_try_info *tryInfo;
};

struct _finally_info {
    int field_0;
    tagSYMBOL *label;
    char field_8[0x14];
};

struct _eh_list {
    _eh_list *next;
    _eh_list *prev;
    _eh_list *tail;
    _eh_info *info;
};

extern __declspec(thread) _eh_try_info *tls_db24;
extern __declspec(thread) int tls_db2c;
extern __declspec(thread) _eh_info *tls_db40;
extern __declspec(thread) _eh_info *tls_db50[32];
char *getmem(unsigned, unsigned);
tagSYMBOL *EhNewCatchLabel();
void ehstate_push(_eh_info *);
Tuple *EhgUpdateEhState(int, int, _eh_info *, Tuple *);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void EhTopologicalEhState(tagFUNC *);

struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;
};
extern __declspec(thread) int tls_db30;
extern __declspec(thread) _eh_info *tls_db34;
tagSYMBOL *newlabel();
tagSYMBOL *extract_base_text_segm(tagSYMBOL *);
tagSYMBOL *build_ehtext_segm(tagSYMBOL *);
void reinit_ehinfo();

// @ 0x1009b2b0 forced 0,2,1; frame align pad; reg t131 eax; spill t135; reg t134 ecx
void EhInitEhCodegen(tagFUNC *func)
{
    build_ehtext_segm(extract_base_text_segm(func->symbol->segment));
    reinit_ehinfo();
    if (tls_db34)
        ehstate_push(tls_db34);
}

// @ 0x101b2290 forced 0,3,4,6,1,2,5
void EhMarkLiveStates()
{
    for (_eh_info *info = tls_db40; info; info = info->stackNext) {
        if (info->flags & 0x800)
            break;
        info->flags |= 0x800;
    }
    if (tls_db34)
        tls_db34->flags |= 0x800;
}

// @ 0x100c55e0 exact
_eh_try_info *new_ehtry()
{
    _eh_try_info *item = (_eh_try_info *)getmem(0, sizeof(_eh_try_info));
    item->next = 0;
    item->number = tls_db30++;
    item->flags &= ~1u;
    item->field_1c = 0;
    item->firstCatch = 0;
    item->lastCatch = 0;
    item->label = newlabel();
    Tuple::MakeLabel(item->label);
    return item;
}

// @ 0x10099720 exact
void reinit_ehinfo()
{
    tls_db2c = 0;
    tls_db40 = 0;
    for (int i = 0; i < 32; ++i)
        tls_db50[i] = 0;
}

// @ 0x10182ba0 forced 0,1,3,2,4; counts entry=1000 fill; speed off
_eh_info *get_ehinfo(int state)
{
    _eh_info *info = tls_db50[state % 32];
    while (info && info->state != state)
        info = info->hashNext;
    return info;
}

// @ 0x1007cce0 exact
_eh_info *ehstate_pop()
{
    _eh_info *top = tls_db40;
    tls_db40 = top->stackNext;
    return top;
}

// @ 0x100c55c0 exact
_eh_try_info *ehtry_pop()
{
    _eh_try_info *top = tls_db24;
    tls_db24 = top->stackNext;
    return top;
}

// @ 0x100c4c40 exact
_finally_info *new_finally()
{
    _finally_info *info = (_finally_info *)getmem(0, sizeof(_finally_info));
    info->label = EhNewCatchLabel();
    Tuple::MakeLabel(info->label);
    return info;
}

// @ 0x1007ce50 forced 0,1,3,2
_eh_list *ehlist_add(_eh_list *head, _eh_info *info)
{
    _eh_list *item = (_eh_list *)getmem(0, sizeof(_eh_list));
    item->info = info;
    if (!head) {
        item->tail = item;
        return item;
    }
    _eh_list *tail = head->tail;
    tail->next = item;
    item->prev = tail;
    head->tail = item;
    return head;
}

template<class T>
T *MscRevList(T *head)
{
    if (!head)
        return 0;
    T *prev = 0;
    do {
        T *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    } while (head);
    return prev;
}

// @ 0x10099750 exact
Tuple *EhFuncletTuples(Tuple *t)
{
    Clause *clause = (Clause *)t->field_3c;
    return clause->funclet->function->graph->first->marker;
}

// @ 0x101a3c60 exact
int EhFirstCatch(Tuple *t)
{
    Clause *clause = (Clause *)t->field_3c;
    return clause->handler == clause->tryInfo->firstCatch;
}

// @ 0x101a9000 exact
void NumOPEHTRY(Tuple *t, tagFUNC *)
{
    _eh_try_info *region = ((Clause *)t->field_3c)->tryInfo;
    _eh_info *info = region->info;
    ehstate_push(info);
    region->state = info->state;
    EhgUpdateEhState(info->state, info->previousState, 0, t);
}

// @ 0x10098880 forced 0,4,1,2,3
int EhSyncCheckDead(Tuple *t, _eh_info *info)
{
    if (t->opcode == 0x57a && info->field_2c < 2 && (info->flags & 0x800))
        info->flags &= ~0x400u;
    return (info->flags >> 10) & 1;
}

// @ 0x10085310 exact
void EhInitializeBlocks(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        block->ehState = -2;
}

// @ 0x10085070 forced 0,4,1,2,3,5
void EhSetUnknownEhState(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->marker; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            t->field_2c = -2;
}

// @ 0x10085040 exact
void EhSetEhStates(tagFUNC *func)
{
    EhSetUnknownEhState(func);
    if (func->flags & 0xa00000) {
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        EhTopologicalEhState(func);
    }
}
