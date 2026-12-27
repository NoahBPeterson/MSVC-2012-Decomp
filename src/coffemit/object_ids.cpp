// The numbers by which a reader knows the two object files that do not start with a machine type (ClassID in the public winnt.h).
struct ClassId { unsigned long words[4]; };
extern const ClassId g_100015d4, g_10006858;

// {D1BAA1C7-BAEE-4BA9-AF20-FAF66AA4DCB8}: more than 65,279 sections (/bigobj)
// @ 0x100015d4 data
const ClassId g_100015d4 = { 0xd1baa1c7, 0x4ba9baee, 0xf6fa20af, 0xb8dca46a };

// {0CB3FE38-D9A5-4DAB-AC9B-D6B6222653C2}: intermediate language instead of code (/GL)
// @ 0x10006858 data
const ClassId g_10006858 = { 0x0cb3fe38, 0x4dabd9a5, 0xb6d69bac, 0xc2532622 };
