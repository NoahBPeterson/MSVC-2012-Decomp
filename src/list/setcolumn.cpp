int LiPrint(const char *fmt, ...);
extern __declspec(thread) int tls_98a0;
// @ 0x101d0570 open 70% other: whole body; original uses push 8/pop ecx/cdq/idiv for signed % 8 where stock /O1 emits mask-and-sign-fix
void __fastcall LiSetColumn(int col)
{
    int cur = tls_98a0;
    if (col <= cur) {
        tls_98a0 += LiPrint(" ");
        return;
    }
    int diff = col - cur;
    int toTab = 8 - (cur % 8);
    if (toTab <= diff && toTab != 0) {
        LiPrint("\t");
        tls_98a0 += toTab;
        diff -= toTab;
    }
    while (diff >= 8) {
        LiPrint("\t");
        tls_98a0 += 8;
        diff -= 8;
    }
    while (diff > 0) {
        tls_98a0 += LiPrint(" ");
        diff--;
    }
}
