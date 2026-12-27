// The hash of a type number is the number. The linker keeps one copy of this and of the constructor below: three bytes,
// the first argument arrives in ecx and is returned unchanged.
// @ 0x101e7310 exact
unsigned long RefTIHashTabFunc(unsigned long value) { return value; }

// The type of an argument or a result in a call signature.
struct tagCALLSIGNATURETYPE {
    unsigned type;
    int size;                       // of a structure
    tagCALLSIGNATURETYPE();
};
tagCALLSIGNATURETYPE::tagCALLSIGNATURETYPE() {}
