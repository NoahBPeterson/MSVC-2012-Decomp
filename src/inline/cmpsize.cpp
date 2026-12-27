// Scaling of relative comparison counts. The array has no bound in the public name.

#pragma pack(push, 1)
struct tagPARAMCMP {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
    tagPARAMCMP (*child2)[];
    tagPARAMCMP (*child1)[];
    char rest[15];
};
#pragma pack(pop)

// @ 0x10084f50 forced 0,12,1,2,3,4,6,7,8,10,11,9,5
void __fastcall InlFixRelativeCmpSize(tagPARAMCMP (*t)[], unsigned long n, unsigned long d)
{
    if (!n)
        return;
    tagPARAMCMP *e = (tagPARAMCMP *)((char *)t + 0xf);
    for (; n; --n, e = (tagPARAMCMP *)((char *)e + 0x1f)) {
        e->f2 = (e->f2 && d) ? (unsigned short)(e->f2 * 0xfffeu / d + 1) : 0;
        e->f0 = (e->f0 && d) ? (unsigned short)(e->f0 * 0xfffeu / d + 1) : 0;
        InlFixRelativeCmpSize(e->child1, e->f6, d);
        InlFixRelativeCmpSize(e->child2, e->f4, d);
    }
}
