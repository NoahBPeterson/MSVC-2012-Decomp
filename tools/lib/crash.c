/* The entry point of the c2.dll that tools/plain.py links: when it crashes, it prints where, and the addresses of code
   that stand on the stack. plain.py turns them into names. No header is needed: the few functions are looked up. */
typedef unsigned long Dword;
typedef void *Handle;
typedef struct { Dword code, flags; void *next; void *address; Dword count; Dword information[15]; } Exception;
enum { CONTEXT_EBP = 45, CONTEXT_ESP = 49, THREAD_NAME = 0x406d1388, CPP_EXCEPTION = 0xe06d7363, PROCESS_ATTACH = 1 };

__declspec(dllimport) Handle __stdcall GetModuleHandleW(const unsigned short *);
__declspec(dllimport) Handle __stdcall GetProcAddress(Handle, const char *);
int __stdcall RealDllMain(Handle, Dword, Handle);       /* the DllMain of src/ */
extern int __ImageBase;
static int (__cdecl *print)(const char *, ...);
static int (__cdecl *flush)(Handle);
static int crashes;

static long __stdcall Report(void **pointers)
{
    Exception *e = (Exception *)pointers[0];
    Dword *context = (Dword *)pointers[1], *stack = (Dword *)context[CONTEXT_ESP], base = (Dword)&__ImageBase;
    int i, shown = 0;
    if (e->code == THREAD_NAME || e->code == CPP_EXCEPTION || crashes++)
        return 0;
    print("CRASH %08lx at %08lx, address %08lx\n", e->code, (Dword)e->address - base, e->information[1]);
    for (i = 0; i < 1500 && shown < 60; i++)
        if (stack[i] - base < 0x2c0000) {
            print("STACK %08lx\n", stack[i] - base);
            shown++;
        }
    flush(0);
    return 0;                                           /* and the program goes on to its own handler */
}

int __stdcall PlainDllMain(Handle module, Dword why, Handle reserved)
{
    static const unsigned short kernel[] = { 'k', 'e', 'r', 'n', 'e', 'l', '3', '2', 0 };
    static const unsigned short runtime[] = { 'm', 's', 'v', 'c', 'r', '1', '1', '0', '.', 'd', 'l', 'l', 0 };
    if (why == PROCESS_ATTACH) {
        *(Handle *)&print = GetProcAddress(GetModuleHandleW(runtime), "printf");
        *(Handle *)&flush = GetProcAddress(GetModuleHandleW(runtime), "fflush");
        ((Handle (__stdcall *)(Dword, void *))GetProcAddress(GetModuleHandleW(kernel), "AddVectoredExceptionHandler"))(1, Report);
    }
    return RealDllMain(module, why, reserved);
}
