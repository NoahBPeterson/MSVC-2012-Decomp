// SectEH_EHClause (imeta.obj): one exception clause of a method, widened if the section holds the small form.
// @ 0x101f2160 exact
struct EHClause { unsigned a, b, c, d, e, f; };
struct COR_ILMETHOD_SECT_EH { unsigned char kind, pad[3]; };
EHClause *__fastcall sub_101f2160(COR_ILMETHOD_SECT_EH *p, int idx, EHClause *out)
{
    if (p->kind & 0x40) return (EHClause *)((char *)p + 4) + idx;
    int off = idx * 12;
    out->a = *(unsigned short *)((char *)p + off + 4);
    out->f = *(unsigned *)((char *)p + off + 12);
    out->b = *(unsigned short *)((char *)p + off + 6);
    out->c = *(unsigned char *)((char *)p + off + 8);
    out->e = *(unsigned char *)((char *)p + off + 11);
    out->d = (*(unsigned *)((char *)p + off + 8) >> 8) & 0xffff;
    return out;
}

