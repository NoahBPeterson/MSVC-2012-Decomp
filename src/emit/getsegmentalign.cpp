// The alignment of a segment: fixed for code and the debug sections, the segment's own otherwise.
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x43];
    int alignment;
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x362];
    bool field_362;
    char field_363[0x31];
    unsigned flags;
};
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<int, ValidateNoWorkerWrite> ForceFuncAlign, PogoMasterFlag;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;
    char field_854[0xdd08 - 0x854];
    int field_dd08;
    char field_dd0c[0x10740 - 0xdd0c];
    int field_10740;
    char field_10744[0x123f4 - 0x10744];
    int field_123f4;
};
__declspec(thread) ThreadState tls_0;
// @ 0x1011cbf0 forced 0,14,15,16,23,25,26,1,6,8,11,13,2,3,4,17,18,20,24,12,9,5/10,7,19,21,22; reg t236 edx
int GetSegmentAlign(int type, tagSYMBOL *seg, int function)
{
    if (type) {
    if (type == 0x12) {
        if (function && tls_0.field_dd08)
            return Seg_align.value;
        return 1;
    }
    if (type == 0xa) {
        return Drectve.value->alignment;
    }
    if (type == 0x1b) {
        return 0x10;
    }
    if (type == 0x20) {
        return 2;
    }
    return seg->alignment;
    }
        if (function && tls_0.field_123f4)
            return 4;
        if (function && (tls_0.field_dd08 || ForceFuncAlign.value || PogoMasterFlag.value == 2 && tls_0.field_10740))
            return Seg_align.value;
        if ((tls_0.module->flags & 0x400000) && !function && tls_0.module->field_362)
            return Seg_align.value;
        return 4;
}
