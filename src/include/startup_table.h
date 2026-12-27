#pragma once
// For every file with a variable that a start-up function sets, unless it includes startup.h.
// c2 runs the start-up functions itself, more than once when a program calls it again (DoStartupInits): so their addresses
// stand in a section of their own, and what has to run at the end is registered with c2's own function in place of atexit.
extern "C" int __cdecl OurAtExit(void (__cdecl *function)());
#pragma warning(disable: 4075)          // about the section
#pragma init_seg(".rdata$init", OurAtExit)
