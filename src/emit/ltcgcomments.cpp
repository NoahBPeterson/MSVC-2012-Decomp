struct comment;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void (__fastcall *)(comment *), ValidateNoWorkerWrite> pob_comment;
void coff_ltcg_comment(comment *c);
void LtcgWriteMbyte(const char *p, int n);
void obj_comments(int keep);

// Writes the linker comments for an /LTCG object.
// @ 0x101abf20 exact
void obj_ltcg_comments(int keep)
{
    void (*saved)(comment *) = pob_comment.value;
    pob_comment.value = coff_ltcg_comment;
    LtcgWriteMbyte("   ", 3);
    obj_comments(keep);
    pob_comment.value = saved;
}
