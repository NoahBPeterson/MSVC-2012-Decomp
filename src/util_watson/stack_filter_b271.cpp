// Calls an exception filter; after a stack overflow it gives the filter a new stack.
struct _EXCEPTION_RECORD {
    unsigned long ExceptionCode;
};
struct _EXCEPTION_POINTERS {
    _EXCEPTION_RECORD *ExceptionRecord;
    void *ContextRecord;
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *, unsigned, unsigned, unsigned);

const unsigned STACK_OVERFLOW = 0xc00000fd, NEW_STACK_SIZE = 0x80000;

// The original saves esp and esi at the top of the new stack and sets esp to it for the call, which no C++ gives: that
// step is missing here, so the filter still runs on the old stack.
// @ 0x10224120 open 53% other: the original has no frame and switches esp to the new stack for the call, as hand-written code does
long __cdecl StackExtendingFilter(_EXCEPTION_POINTERS *ep, long (__cdecl *filter)(_EXCEPTION_POINTERS *))
{
    if (ep->ExceptionRecord->ExceptionCode == STACK_OVERFLOW) {
        char *stack = (char *)VirtualAlloc(0, NEW_STACK_SIZE, 0x3000, 4);
        if (stack) {
            void **top = (void **)(stack + NEW_STACK_SIZE);
            top[-1] = &ep;                  // stands for esp
            long result = filter(ep);
            _ReadWriteBarrier();            // keeps the two calls apart
            return result;
        }
    }
    return filter(ep);
}
