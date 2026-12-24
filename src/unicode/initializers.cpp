// The four global initialisers from unicode.obj: the cached answers of IsStdoutConsole and IsStderrConsole. Neither the
// functions nor their globals have public names, so both carry their addresses. The globals are volatile: /O1 would
// store a plain zero with a shorter "and", the original has a mov.
extern volatile int g_103f3890;     // set once stderr has been checked
extern volatile int g_103f3898;     // whether stderr is a console
extern volatile int g_103f3894;     // set once stdout has been checked
extern volatile int g_103f389c;     // whether stdout is a console

// @ 0x10295020 exact
void sub_10295020()
{
    g_103f3890 = 0;
}

// @ 0x10295030 exact
void sub_10295030()
{
    g_103f3898 = 0;
}

// @ 0x10295040 exact
void sub_10295040()
{
    g_103f3894 = 0;
}

// @ 0x10295050 exact
void sub_10295050()
{
    g_103f389c = 0;
}
