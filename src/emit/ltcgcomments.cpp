struct comment;
extern void (*g_103e7308)(comment *);
void coff_ltcg_comment(comment *c);
void LtcgWriteMbyte(const char *p, int n);
void obj_comments(int keep);

// Writes the linker comments for an /LTCG object.
// @ 0x101abf20 exact
void obj_ltcg_comments(int keep)
{
    void (*saved)(comment *) = g_103e7308;
    g_103e7308 = coff_ltcg_comment;
    LtcgWriteMbyte("   ", 3);
    obj_comments(keep);
    g_103e7308 = saved;
}
