struct PogoInfo {
    char field_0[0xc];
    int field_c;
    char field_10[8];
    __int64 count;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9a];
    PogoInfo *info;
    char field_9e[0x14];
    unsigned char field_b2_0 : 3;
    unsigned char field_b2_3 : 1;
    unsigned char field_b2_4 : 4;
    char field_b3[0x49];
    unsigned field_fc_0 : 8;
    unsigned field_fc_8 : 1;
    unsigned field_fc_9 : 23;
};
#pragma pack(pop)
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// Takes back the decision to inline part of a function that has no profile or never ran. Not for a build that uses a profile.
// @ 0x1013bda0 forced 0,1,4,5,6,7,8,9,2,3
void PtInlDecision(tagCALLGRAPHNODE *node)
{
    if (PogoMasterFlag.value)
        return;
    if (!node->info->field_c && node->field_b2_3)
        node->field_fc_8 = 0;
    if (node->info->count <= 0)
        node->field_fc_8 = 0;
}
