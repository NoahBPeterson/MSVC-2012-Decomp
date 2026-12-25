// Calls an exception filter; after a stack overflow it gives the filter a new stack.
struct _EXCEPTION_RECORD {
    unsigned long ExceptionCode;
};
struct _EXCEPTION_POINTERS {
    _EXCEPTION_RECORD *ExceptionRecord;
    void *ContextRecord;
};
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *, unsigned, unsigned, unsigned);

enum {
    STACK_OVERFLOW = 0xc00000fd,                // EXCEPTION_STACK_OVERFLOW
    NEW_STACK_SIZE = 0x80000,
    COMMIT_AND_RESERVE = 0x3000,                // MEM_COMMIT | MEM_RESERVE
    READ_WRITE = 4                              // PAGE_READWRITE
};

// Why this is assembly, when a match has to be C++ everywhere else: after a stack overflow there is no room left for the
// filter, so the function points esp at memory it has just allocated, calls the filter there, and goes back.
//  * `lea esp, [eax - 16]` and `mov esp, [edx - 4]`: no C++ sets esp to an address of one's choice. `_alloca` only moves it
//    down from where it is, needs ebp, and touches every page on the way. c2 knows an intrinsic that sets a register
//    (IV_SETREG), but the front ends for x86 have no name for it, so no source can ask for it.
//  * `jmp ecx` at the end: c2 makes a call and a return of `return filter(ep)` when the arguments are on the stack.
//  * It reads its arguments from esp, with no frame; ErrorReportingFilter next to it, which takes one too, sets up ebp.
// Six forms in C++ were tried, with and without a frame pointer; the closest had 65% of the original's instructions. This
// one was byte-exact at once, so the original was most likely written in assembly too. The rule and its one exception:
// docs/acceptance.md, "One function in assembly".
//
// In C++ it would be:
//     if (ep->ExceptionRecord->ExceptionCode == STACK_OVERFLOW)
//         if (char *stack = (char *)VirtualAlloc(0, NEW_STACK_SIZE, COMMIT_AND_RESERVE, READ_WRITE))
//             return filter(ep);               // on the new stack, which is never freed
//     return filter(ep);
// @ 0x10224120 exact
__declspec(naked) long __cdecl StackExtendingFilter(_EXCEPTION_POINTERS *ep, long (__cdecl *filter)(_EXCEPTION_POINTERS *))
{
    __asm {
        mov     eax, [esp + 4]                              // ep
        mov     ecx, [eax]_EXCEPTION_POINTERS.ExceptionRecord
        cmp     [ecx]_EXCEPTION_RECORD.ExceptionCode, STACK_OVERFLOW
        jne     on_this_stack
        push    READ_WRITE
        push    COMMIT_AND_RESERVE
        push    NEW_STACK_SIZE
        push    0
        call    dword ptr [VirtualAlloc]
        test    eax, eax
        je      on_this_stack

        lea     eax, [eax + NEW_STACK_SIZE]                 // stacks grow down: start at the end of the new memory
        mov     edx, [esp + 4]                              // ep and filter, while esp still points at them
        mov     ecx, [esp + 8]
        mov     [eax - 4], esp                              // the old stack and the caller's esi are kept up there
        mov     [eax - 8], esi
        mov     esi, eax                                    // the filter leaves esi alone
        lea     esp, [eax - 16]                             // from here on the new stack
        push    edx
        call    ecx                                         // filter(ep); its result stays in eax

        mov     edx, esi
        mov     esi, [edx - 8]
        mov     esp, [edx - 4]                              // back on the old stack
        ret

    on_this_stack:
        mov     ecx, [esp + 8]                              // filter(ep), with our arguments and our return address
        jmp     ecx
    }
}
