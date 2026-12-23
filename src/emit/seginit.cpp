// Sets up a new segment and, for code, makes the unwind data sections that belong to it.
struct tagMOD;
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
struct tagSYMBOL;
struct tagMOD {
    char field_0[0x2e4];
    tagSYMBOL *text;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x43];
    int alignment;
    char field_47[4];
    unsigned char segmentKind;
    unsigned char sectionType;
    char field_4d[9];
    tagSYMBOL *xdata;
    tagSYMBOL *pdata;
    tagSYMBOL *base;
    unsigned char association;
};
#pragma pack(pop)
tagSYMBOL *new_assocseg(tagSYMBOL *, tagSYMBOL *, int);
tagSYMBOL *build_PData_seg(tagSYMBOL *, unsigned long, int);
tagSYMBOL *build_XData_seg(tagSYMBOL *, unsigned long);
unsigned long newkey();
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline bool IsSet(unsigned char kind) { return kind != 0; }
static __forceinline tagMOD *Module()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->module;
}
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline unsigned char SegmentKind(tagSYMBOL *seg)
{
    unsigned char kind = ((volatile tagSYMBOL *)seg)->segmentKind;
    _ReadWriteBarrier();
    return kind;
}
static __forceinline unsigned char Association(tagSYMBOL *seg)
{
    unsigned char kind = ((volatile tagSYMBOL *)seg)->association;
    _ReadWriteBarrier();
    return kind;
}
// @ 0x10122f80 forced 0,4,5,6,7,8,10,16,1,2,3,15,11,12,14,13,9; frame align on; reg _key$2 edx
tagSYMBOL *seginit(tagSYMBOL *seg)
{
    unsigned char type = seg->sectionType;
    int code = type == 0 || type == 0x1b || type == 0x20 || type == 0x1f;
    if (code && SegmentKind(seg) == 7 && Association(seg)) {
        tagSYMBOL *text;
        if (type == 0x1b || type == 0x20)
            text = seg->base;
        else
            text = Module()->text;
        seg->pdata = new_assocseg(seg, text->pdata, 5);
        seg->xdata = new_assocseg(seg, text->xdata, 5);
    } else {
        if (code) {
            unsigned long key;
            if (seg == Module()->text) {
                seg->pdata = build_PData_seg(seg, 0xd, 1);
                key = 0xf;
            } else {
                key = newkey();
                seg->pdata = build_PData_seg(seg, key, 1);
                key = newkey();
            }
            seg->xdata = build_XData_seg(seg, key);
        }
        seg->alignment = 1;
        seg->segmentKind = 0;
    }
    return seg;
}
