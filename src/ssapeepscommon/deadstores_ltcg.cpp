// Dead-store elimination driver.
// build: ltcg
struct tagFUNC;
struct tagTUPLIST;
tagTUPLIST *__fastcall PpSsaStCollectCandidates(tagFUNC *);
int __fastcall PpSsaStKillDead(tagFUNC *, tagTUPLIST *);

__declspec(thread) struct DeadStoresTls {
    char pad_0[0xdc50];
    unsigned dc50;
    char pad_dc54[0x11cc8 - 0xdc54];
    int flag_11cc8;
} tls_0;

// @ 0x1007cec0 forced 0,1,2,4,3~
void __fastcall PpSsaDeadStores(tagFUNC *func)
{
    if (tls_0.dc50 >= 0x7d0)
        return;
    tls_0.flag_11cc8 = 0;
    tagTUPLIST *list;
    do {
        list = PpSsaStCollectCandidates(func);
        if (!list)
            return;
    } while (PpSsaStKillDead(func, list));
}
