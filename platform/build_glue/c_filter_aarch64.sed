# c_filter.sed for the AArch64 build (NATIVE_ARCH=aarch64). Build glue; it
# stands in for no GBA hardware.
#
# preproc emits each COMPOUND_STRING as an array in a section named
#   .rodata.compound_string.<hash>,\"aM\",%progbits,<size> @
# (see c_filter.sed). '#' is not an end-of-line comment to the AArch64 GNU
# assembler, '//' is (GNU as manual, "AArch64 Syntax"), so the '@' becomes
# '//' and the section keeps the same flags, as c_filter.sed does for x86.
s/\(\.rodata\.compound_string\.[0-9a-f]*,\\"aM\\",%progbits,[0-9]*\) @"/\1 \/\/"/g
