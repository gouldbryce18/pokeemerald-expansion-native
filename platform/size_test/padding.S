/*
 * padding.S: Phase 0B size test S1 (CLAUDE.md, "Phase 0B checks").
 *
 * Puts SIZE_TEST_PAD_BYTES of filler into the executable's read-only data,
 * so the game is linked as if it carried that much more content than it does,
 * and the real data after it (maps, text, graphics) lands at higher addresses.
 * Built and linked only when Makefile.native's SIZE_TEST_PAD_MB is above 0;
 * off by default, and then the build is unchanged.
 *
 * Filled with 0xA5 rather than zeros so the bytes are really stored in the
 * file (zeros could be mistaken for, or made into, uninitialised .bss).
 * Nothing reads it: the native link keeps every input section (no
 * --gc-sections), so it stays in the executable all the same.
 */
#ifndef SIZE_TEST_PAD_BYTES
#error "SIZE_TEST_PAD_BYTES must be defined (Makefile.native, SIZE_TEST_PAD_MB)"
#endif

    .section .rodata.size_test_padding, "a"
    .balign 4096
    .globl gSizeTestPadding
gSizeTestPadding:
    .fill SIZE_TEST_PAD_BYTES, 1, 0xA5
    .globl gSizeTestPaddingEnd
gSizeTestPaddingEnd:

/* No executable stack: without this note the linker warns and marks the
 * whole program as needing one. */
    .section .note.GNU-stack, "", %progbits
