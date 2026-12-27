// build: /Zc:wchar_t-
extern int g_103e78a4;
extern int g_103e78b8;
extern int (*g_103f9968)();
extern unsigned short *g_103e77d4;
int DoStartupInits();
void DllSetSystemAllocGranularityAndILMapThreshold();
int LtcgUnmapAFileOrAnObj();
int context_main(int argc, unsigned short **argv);

// Sets the DLL up for the linker's /LTCG calls.
// @ 0x100f8340 exact
void DllInitLtcg()
{
    DoStartupInits();
    DllSetSystemAllocGranularityAndILMapThreshold();
    g_103e78a4 = 1;
    g_103e78b8 = 1;
    g_103f9968 = LtcgUnmapAFileOrAnObj;
    context_main(0, 0);
    g_103e77d4 = L"__ltcg.obj";
}
