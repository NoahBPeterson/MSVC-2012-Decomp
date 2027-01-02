#include "accesscontrolled.h"
extern AccessControlled<unsigned, ValidateNoWorkerWrite> AllocationGranularity, ILMapThreshold;
struct SystemInfo {
    unsigned architecture, pageSize;
    void *minAddress;
    unsigned maxAddress;
    unsigned processorMask, processors, processorType;
    unsigned allocationGranularity;
    unsigned short level, revision;
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo *);

// @ 0x100f7ba0 forced 0,2,3,4,5,6,7,9,1/8
void DllSetSystemAllocGranularityAndILMapThreshold()
{
    SystemInfo info;
    if (!AllocationGranularity.value || !ILMapThreshold.value)
        GetSystemInfo(&info);
    if (!AllocationGranularity.value)
        AllocationGranularity.value = info.allocationGranularity;
    if (!ILMapThreshold.value) {
        if (info.maxAddress > 0xc0000000)
            ILMapThreshold.value = 0x40000000;
        else
            ILMapThreshold.value = info.maxAddress > 0x80000000 ? 0x30000000 : 0x20000000;
    }
}
