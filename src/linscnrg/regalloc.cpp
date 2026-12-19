// Runs the linear-scan register allocator driver for a function.
struct tagFUNC;

void __fastcall LsraInitialize(tagFUNC *fn);
void __fastcall LsraBuildLocalIntervals(tagFUNC *fn);
void __fastcall LsraBuildGlobalIntervals(tagFUNC *fn);
void __fastcall LsraProcessIntervals(tagFUNC *fn);
void __fastcall LsraAssignRegsAndSpills(tagFUNC *fn);
void __fastcall freemem(unsigned int pool);

extern __declspec(thread) int tls_ed50;

// @ 0x10091160 open 78% other: whole body; original relies on LTCG keeping ecx intact across LsraProcessIntervals and LsraAssignRegsAndSpills, and places LsraBuildGlobalIntervals after the tail jump
void __fastcall LinScanRegAlloc(tagFUNC *fn)
{
    LsraInitialize(fn);
    LsraBuildLocalIntervals(fn);
    if (tls_ed50 > 0)
        LsraBuildGlobalIntervals(fn);
    LsraProcessIntervals(fn);
    LsraAssignRegsAndSpills(fn);
    freemem(8);
}
