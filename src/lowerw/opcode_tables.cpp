// Initialisers of lowerw.obj's opcode tables, which are indexed by TupleType::GetIndex(). The entries left out here
// stay 0. The functions and the tables have no public names, so they carry their addresses.
// build: /O2
// /O2: the original stores every constant directly; /O1 would share repeated ones in a register.
extern unsigned long
    g_103f99c8[42],     // loads a constant
    g_103f9a70[42],     // loads through an address
    g_103f9b18[42],
    g_103f9c68[42],
    g_103f9db8[42],
    g_103f9e60[42];

// @ 0x10295900 exact
void sub_10295900()
{
    g_103f9b18[1] = 0x677;
    g_103f9b18[2] = 0x678;
    g_103f9b18[4] = 0x679;
    g_103f9b18[6] = 0x67a;
    g_103f9b18[7] = 0x67e;
    g_103f9b18[8] = 0x67f;
    g_103f9b18[10] = 0x680;
    g_103f9b18[12] = 0x67a;
    g_103f9b18[13] = 0x67c;
    g_103f9b18[14] = 0x67d;
    g_103f9b18[16] = 0x67b;
    g_103f9b18[17] = 0x67b;
}

// @ 0x10295980 exact
void sub_10295980()
{
    g_103f99c8[1] = 0x5f2;
    g_103f99c8[2] = 0x5f2;
    g_103f99c8[4] = 0x5f2;
    g_103f99c8[6] = 0x5f3;
    g_103f99c8[7] = 0x5f2;
    g_103f99c8[8] = 0x5f2;
    g_103f99c8[10] = 0x5f2;
    g_103f99c8[12] = 0x5f3;
    g_103f99c8[13] = 0x5f4;
    g_103f99c8[14] = 0x5f5;
    g_103f99c8[16] = 0x603;
    g_103f99c8[17] = 0x603;
}

// @ 0x10295a00 exact
void sub_10295a00()
{
    g_103f9a70[1] = 0x5dd;
    g_103f9a70[2] = 0x5de;
    g_103f9a70[4] = 0x5df;
    g_103f9a70[6] = 0x5e0;
    g_103f9a70[7] = 0x5e4;
    g_103f9a70[8] = 0x5e5;
    g_103f9a70[10] = 0x5df;
    g_103f9a70[12] = 0x5e0;
    g_103f9a70[13] = 0x5e2;
    g_103f9a70[14] = 0x5e3;
    g_103f9a70[16] = 0x5e7;
    g_103f9a70[17] = 0x5e7;
}

// @ 0x10295a80 exact
void sub_10295a80()
{
    g_103f9db8[1] = 0x650;
    g_103f9db8[2] = 0x651;
    g_103f9db8[4] = 0x652;
    g_103f9db8[6] = 0x653;
    g_103f9db8[7] = 0x655;
    g_103f9db8[8] = 0x656;
    g_103f9db8[10] = 0x657;
    g_103f9db8[12] = 0x658;
    g_103f9db8[13] = 0x4f6;
    g_103f9db8[14] = 0x4f6;
    g_103f9db8[16] = 0x4f6;
    g_103f9db8[17] = 0x4f6;
}

// @ 0x10295b00 exact
void sub_10295b00()
{
    g_103f9e60[1] = 0x659;
    g_103f9e60[2] = 0x65a;
    g_103f9e60[4] = 0x65b;
    g_103f9e60[6] = 0x65c;
    g_103f9e60[7] = 0x65d;
    g_103f9e60[8] = 0x65e;
    g_103f9e60[10] = 0x65f;
    g_103f9e60[12] = 0x660;
    g_103f9e60[13] = 0x4f6;
    g_103f9e60[14] = 0x4f6;
    g_103f9e60[16] = 0x4f6;
    g_103f9e60[17] = 0x4f6;
}

// @ 0x10295b80 exact
void sub_10295b80()
{
    g_103f9c68[1] = 0x684;
    g_103f9c68[2] = 0x685;
    g_103f9c68[4] = 0x686;
    g_103f9c68[6] = 0x687;
    g_103f9c68[7] = 0x684;
    g_103f9c68[8] = 0x685;
    g_103f9c68[10] = 0x686;
    g_103f9c68[12] = 0x687;
    g_103f9c68[13] = 0x689;
    g_103f9c68[14] = 0x68a;
    g_103f9c68[16] = 0x688;
    g_103f9c68[17] = 0x688;
}
