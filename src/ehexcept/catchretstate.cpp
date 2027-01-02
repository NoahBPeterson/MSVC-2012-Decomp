enum REGIONKIND { REGION_CATCH = 8 };
class Tuple;
#include "tuple.h"
#pragma pack(push, 1)
struct _eh_info {
    char field_0[0x18];
    int state;
};
struct Handler {
    char field_0[8];
    _eh_info *info;
};
struct CatchInfo {
    char field_0[0x10];
    Handler *handler;
};
struct TryInfo {
    char field_0[0x3c];
    CatchInfo *info;
};
struct RegionInfo {
    char field_0[8];
    TryInfo *info;
};
struct tagREGION {
    char field_0[0x10];
    RegionInfo *info;
};
struct Label {
    char field_0[0x37];
    Tuple *tuple;
};
#pragma pack(pop)
tagREGION *RgnFindContainingKind(tagREGION *region, REGIONKIND kind);
Tuple *EhgUpdateEhState(int from, int to, _eh_info *info, Tuple *where);

// Inserts the change of exception state in front of the return from a catch block.
// @ 0x101a48e0 exact
void EhInsertCatchRetState(Tuple *t)
{
    _eh_info *info = RgnFindContainingKind(t->region, REGION_CATCH)->info->info->info->handler->info;
    EhgUpdateEhState(info->state, -2, info, ((Label *)t->src->field_24_ptr)->tuple);
}
