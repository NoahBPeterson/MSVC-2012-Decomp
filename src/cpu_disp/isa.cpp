// Finds out which instruction sets the processor has.

extern "C" {
void __cpuid(int *info, int leaf);
#pragma intrinsic(__cpuid)
int __stdcall IsProcessorFeaturePresent(unsigned feature);

extern int __isa_available;     // 0: no SSE2, 1: SSE2, 2: SSE4.2, 3: AVX
extern int __isa_enabled;       // one bit for each of them
extern int __favor;             // 1: an Atom, 2: fast string instructions

// @ 0x10255d20 exact
int __cdecl __isa_available_init()
{
    int info[4];                // eax, ebx, ecx, edx

    __isa_available = 0;
    __isa_enabled |= 1;
    if (IsProcessorFeaturePresent(10)) {
        __isa_enabled |= 2;
        __isa_available = 1;
        __cpuid(info, 1);
        if (info[2] & 0x100000) {
            __isa_available = 2;
            __isa_enabled |= 4;
        }
        if (info[2] & 0x10000000) {
            __isa_available = 3;
            __isa_enabled |= 8;
        }
        __cpuid(info, 7);
        if (info[1] & 0x200)
            __favor |= 2;
        __cpuid(info, 0);
        if (info[1] == 0x756e6547 && info[3] == 0x49656e69 && info[2] == 0x6c65746e) {      // "GenuineIntel"
            __cpuid(info, 1);
            int model = info[0] & 0xfff3ff0;
            if (model == 0x106c0 || model == 0x20660 || model == 0x20670 || model == 0x30650 || model == 0x30660
                || model == 0x30670)
                __favor |= 1;
        }
    }
    return 0;
}
}
