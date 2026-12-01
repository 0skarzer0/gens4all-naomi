/* gens4all-naomi: float arguments for TapamN's assembly routines.
 *
 * These routines take their float arguments in fr4, fr5, fr6... in order, as GCC passes them with -m4-single-only
 * (the KallistiOS of 2021). KallistiOS 2.2 builds with -m4-single, where GCC (little endian) passes each pair the other
 * way round: the 1st float in fr5, the 2nd in fr4, the 3rd in fr7, the 4th in fr6... Swapping each pair back on entry
 * gives the routine what it expects; with -m4-single-only nothing is done. fr0 is free on entry (not an argument).
 * The rest of the program keeps KallistiOS's own ABI, the one the games already ran with on the board (an
 * -m4-single-only build showed the backgrounds but the games went black on the board).
 */
#if defined(__SH4_SINGLE__) && !defined(__SH4_SINGLE_ONLY__)
#define FLOAT_ARGS_IN_ORDER \
		fmov	fr4, fr0; fmov	fr5, fr4; fmov	fr0, fr5; \
		fmov	fr6, fr0; fmov	fr7, fr6; fmov	fr0, fr7; \
		fmov	fr8, fr0; fmov	fr9, fr8; fmov	fr0, fr9; \
		fmov	fr10, fr0; fmov	fr11, fr10; fmov	fr0, fr11
#elif defined(__SH4_SINGLE_ONLY__)
#define FLOAT_ARGS_IN_ORDER
#else
#error "float_args.S.h: build with -m4-single or -m4-single-only"
#endif
