// globals.obj: the AccessControlled<volatile long, NoValidation> constructor thunk.
class NoValidation {};

template <class T, class V> class AccessControlled {
public:
    long value;
    AccessControlled(long);
};

// @ 0x10256c40 exact
void __fastcall sub_10256c40(AccessControlled<volatile long, NoValidation> *self)
{
    self->AccessControlled<volatile long, NoValidation>::AccessControlled((long)self);
}
