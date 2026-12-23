// Writes the byte code of a compute shader function unless the thread is only collecting, then publishes its frame summary.
struct tagFUNC;
class BottomUpInformation {
public:
    void PublishFrame();
};
struct FuncInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x58];
    FuncInfo *info;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
};
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void WriteHLSLByteCode(tagFUNC *);
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_11598;
// @ 0x101d44c0 exact
void EmitDPCInvocation(tagFUNC *func)
{
    if (!tls_11598) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        WriteHLSLByteCode(func);
        tls_dcbc = 0;
    }
    FuncInfo *info = func->sym->info;
    if (info)
        info->bottomUp.PublishFrame();
}
