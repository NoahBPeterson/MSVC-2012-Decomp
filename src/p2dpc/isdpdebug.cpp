// Returns whether DPC debug code generation is active.
int __fastcall IsDPDebugInfoGenerationEnabled();
extern __declspec(thread) int tls_dcf4;

// @ 0x100a3f90 forced 0,3/1,2; speed off
int __fastcall IsDPDebugCodegen()
{
    return !tls_dcf4 && IsDPDebugInfoGenerationEnabled();
}
