// Advances the listing output by `count` columns using tabs and spaces.
int LiPrint(const char *fmt, ...);
extern __declspec(thread) int tls_98a0;

// @ 0x101cea50 open 70% other: whole body; original uses push 8/pop ecx/cdq/idiv for signed % 8 where stock /O1 emits mask-and-sign-fix
void __fastcall LiIndent(int count)
{
    if (count <= 0) {
        tls_98a0 += LiPrint(" ");
        return;
    }
    int cur = tls_98a0;
    int tab = 8;
    int toTab = tab - (cur > tab ? cur % tab : cur);
    if (toTab <= count) {
        LiPrint("\t");
        tls_98a0 += toTab;
        count -= toTab;
        while (count >= 8) {
            LiPrint("\t");
            tls_98a0 += 8;
            count -= 8;
        }
    }
    while (count > 0) {
        LiPrint(" ");
        count--;
    }
}
