struct comment {
    comment *next;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<comment *, ValidateNoWorkerWrite> Comment_list;
extern AccessControlled<void (__fastcall *)(comment *), ValidateNoWorkerWrite> pob_comment;

// Writes the linker comments. The list is kept until the last call.
// @ 0x101005d0 exact
void obj_comments(int last)
{
    for (comment *c = Comment_list.value; c; c = c->next)
        pob_comment.value(c);
    Comment_list.value = last ? 0 : Comment_list.value;
}
