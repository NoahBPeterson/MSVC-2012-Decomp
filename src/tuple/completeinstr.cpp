// tuple.obj: finishing a new instruction.

class Tuple {
    char field_0[0x20];
    unsigned short line;                           // 0x20: the source line, stamped on at the end
public:
    static void CompleteInstr(Tuple *instr, Tuple *src, void (__fastcall *finish)(Tuple *, Tuple *));
    static void AppendSrcInstrMemRefRegs(Tuple *src);
};

extern __declspec(thread) unsigned short tls_dcbc;     // the source line being compiled

// Gives the source's memory-reference registers to the instruction, lets `finish` do the rest, and stamps the
// instruction with the line.
// @ 0x100bcd50 exact
void Tuple::CompleteInstr(Tuple *instr, Tuple *src, void (__fastcall *finish)(Tuple *, Tuple *))
{
    AppendSrcInstrMemRefRegs(src);
    if (finish)
        finish(instr, src);
    src->line = tls_dcbc;
}
